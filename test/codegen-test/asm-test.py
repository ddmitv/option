import sys
from pathlib import Path
import enum
from collections.abc import Callable, Iterable
from typing import TextIO, TypeVar
import re
from dataclasses import dataclass
import itertools

TARGET_ASM_PREFIX = "//'"

cxx_compiler_id: 'CxxCompilerId | None' = None

T = TypeVar("T")

def main() -> None:
    global cxx_compiler_id, target_arch
    raw_compiler_id, raw_frontend_compiler_id, compiler_version, stdlib_id, raw_stdlib_version, raw_target_arch, build_config, target_os = sys.argv[1].strip().split(';')

    print(f'''Info:
    Build Configuration: {build_config}
    Compiler: {raw_compiler_id}
    Frontend Compiler: {raw_frontend_compiler_id}
    Compiler Version: {compiler_version}
    C++ Standard Library: {stdlib_id}
    C++ Standard Library Version: {raw_stdlib_version}
    Target Arch: {raw_target_arch}
    Target OS: {target_os}''', flush=True)

    if build_config != 'Release':
        print(f'Skipping codegen test in {build_config} configuration...')
        return
    
    try:
        target_arch = TargetArch(raw_target_arch.strip().lower())
    except ValueError:
        assert False, f"Unknown Target Arch: \"{raw_target_arch}\""

    cxx_compiler_id = get_cxx_compiler_id(raw_compiler_id, raw_frontend_compiler_id)
    obj_files: list[str] = sys.argv[2].split(';')
    src_files: list[str] = sys.argv[3].split(';')
    build_dir: Path = Path(sys.argv[4].strip())

    normalized_asm: dict[str, list[str]] = {}
    for obj_file in obj_files:
        asm_file: Path = get_asm_file(obj_file, build_dir)
        with asm_file.open() as f:
            parsed_asm: dict[str, list[str]] = parse_asm(f)
        normalized_asm.update({ func_name: normalize_asm(insts) for func_name, insts in parsed_asm.items() })

    expr_symbols: dict[str, Symbol] = get_expression_symbols(compiler_version, stdlib_id, raw_stdlib_version, target_os)

    has_errors: bool = False
    total_functions: int = 0
    for src_file_str in src_files:
        src_file: Path = Path(src_file_str.strip())
        try:
            with src_file.open() as f:
                parsed_target_asm: dict[str, TargetFunction] = parse_target_asm(f)
        except PreprocessorError as e:
            print(f'At {src_file.name}: {e}', file=sys.stderr)
            has_errors = True
            continue
        
        preprocessed_target_asm: dict[str, PreprocessedAsm] = {}
        has_preprocessor_error = False
        for func_name, function in parsed_target_asm.items():
            try:
                preprocessed_target_asm[func_name] = preprocess_target_asm(function.instructions, expr_symbols)
            except PreprocessorError as e:
                print(f'At {src_file.name}:{function.source_line.number}, "{func_name}":\n  {e}', file=sys.stderr)
                has_errors = True
                has_preprocessor_error = True
        if has_preprocessor_error:
            continue

        for func_name, preprocessed_asm in preprocessed_target_asm.items():
            actual_lines: list[str] | None = normalized_asm.get(func_name)
            if actual_lines is None:
                print(f'Error: function "{func_name}" expected but not found in generated assembly', file=sys.stderr)
                has_errors = True
                continue
            if not compare_disassembly(parsed_target_asm[func_name].source_line, src_file, preprocessed_asm, actual_lines):
                has_errors = True
            total_functions += 1

    sys.stdout.flush()
    if has_errors:
        print(f'Codegen test failed', file=sys.stderr)
        sys.exit(1)
    else:
        print(f'Codegen test successful; {total_functions} functions checked in {len(src_files)} files...')

class CxxCompilerId(enum.Enum):
    MSVC = 1
    CLANG = 2
    GCC = 3
    CLANG_CL = 4

class TargetArch(enum.Enum):
    UNKNOWN = 'unknown'
    X64 = 'x64'
    X86 = 'x86'
    ARM64 = 'arm64'
    ARM64EC = 'arm64ec'
    ARM = 'arm'
    RISCV = 'riscv'
    PPC64 = 'ppc64'

    def is_aarch64(self) -> bool:
        return self is TargetArch.ARM64 or self is TargetArch.ARM64EC
    def is_x86_family(self) -> bool:
        return self is TargetArch.X64 or self is TargetArch.X86

target_arch: TargetArch = TargetArch.UNKNOWN

@dataclass(frozen=True)
class SourceLine:
    number: int
    text: str

@dataclass
class TargetFunction:
    source_line: SourceLine
    instructions: list[SourceLine]

Version = tuple[int, int, int, int]
Symbol = Version | bool | None

@dataclass
class Branch:
    if_line: SourceLine
    lines: list[SourceLine]
    emitted: bool

@dataclass
class PreprocessedAsm:
    emitted_branch: Branch | None
    alternate_branches: list[Branch]

class Lexer:
    def __init__(self, text: str):
        self._tokens: list[str] = []
        pos = 0
        for m in re.finditer(r'([!|&\(\)]|true|false|\$[\w\-]+|\[[^\]]+\])', text):
            gap = text[pos:m.start()].strip()
            if len(gap) > 0: raise EvaluationError(f'Unexpected character(s) {gap!r} in expression: {text!r}')
            self._tokens.append(m.group(0))
            pos = m.end()
        tail = text[pos:].strip()
        if len(tail) > 0: raise EvaluationError(f'Unexpected trailing character(s) {tail!r} in expression: {text!r}')
        self._current: int = 0
    def next(self) -> str | None:
        if self._current >= len(self._tokens):
            return None
        token: str = self._tokens[self._current]
        self._current += 1
        return token
    def peek(self) -> str | None:
        if self._current >= len(self._tokens):
            return None
        return self._tokens[self._current]
    def remaining(self) -> list[str]:
        return self._tokens[self._current:]

def strip_asm_comments(line: str) -> str:
    if cxx_compiler_id == CxxCompilerId.MSVC:
        return line.partition(';')[0].strip()
    elif target_arch.is_aarch64() and cxx_compiler_id in (CxxCompilerId.GCC, CxxCompilerId.CLANG):
        return line.partition('//')[0].strip()
    return line.partition('#')[0].strip()

def get_cxx_compiler_id(raw_id: str, raw_frontend_id: str) -> CxxCompilerId:
    # https://cmake.org/cmake/help/latest/variable/CMAKE_LANG_COMPILER_ID.html
    if raw_id == 'MSVC':
        return CxxCompilerId.MSVC
    elif 'Clang' in raw_id:
        if raw_frontend_id == 'MSVC':
            return CxxCompilerId.CLANG_CL
        return CxxCompilerId.CLANG
    elif raw_id == 'GNU':
        return CxxCompilerId.GCC
    else:
        assert False, f"Unknown C++ compiler ID: {raw_id} (frontend ID: {raw_frontend_id})"

def get_asm_file(obj_file: str, build_dir: Path) -> Path:
    if cxx_compiler_id == CxxCompilerId.MSVC or cxx_compiler_id == CxxCompilerId.CLANG_CL:
        return build_dir / Path(obj_file).with_suffix('').with_suffix('.asm').name
    elif cxx_compiler_id == CxxCompilerId.CLANG:
        return Path(obj_file).with_suffix('').with_suffix('.s')
    elif cxx_compiler_id == CxxCompilerId.GCC:
        return Path(obj_file).with_suffix('.s')
    else:
        assert False, f"Unexpected C++ compiler ID: {cxx_compiler_id}"

def demangle_msvc(line: str) -> str:
    line = line.removeprefix('"')
    if not line.startswith('?'):
        return line # extern "C" symbol
    return line[1:].partition('@')[0]

def demangle_itanium(mangled: str) -> str:
    rest = mangled[2:]
    i = 0
    while i < len(rest) and rest[i].isdigit():
        i += 1
    assert i != 0, "expected length of symbol"
    name_start = i
    name_end = name_start + int(rest[:i])
    assert name_end <= len(rest), "symbol name end is out of range"

    return rest[name_start:name_end]

def parse_asm(file: TextIO) -> dict[str, list[str]]:
    parsed_functions: dict[str, list[str]] = {}
    current_instructions: list[str] | None = None
    for line in file:
        line = strip_asm_comments(line)
        if len(line) == 0:
            continue

        if cxx_compiler_id == CxxCompilerId.MSVC:
            if line.endswith('PROC'): # function beginning (PROC)
                current_instructions = []
                parsed_functions[demangle_msvc(line)] = current_instructions
                continue # do not add the function label
            elif line.endswith('ENDP'):
                current_instructions = None
        elif cxx_compiler_id in (CxxCompilerId.CLANG, CxxCompilerId.CLANG_CL, CxxCompilerId.GCC):
            POSSIBLE_FUNCTION_END_DIRECTIVES = (
                '.section', '.globl', '.def', '.addrsig', '.ident',
                '.cfi_endproc',   # GCC/Clang: emitted right after the final `ret`
                '.size',          # GCC/Clang fallback (present even with -fno-asynchronous-unwind-tables)
            )
            if current_instructions is not None and any(line.lstrip().startswith(d) for d in POSSIBLE_FUNCTION_END_DIRECTIVES):
                current_instructions = None
                continue

            if cxx_compiler_id == CxxCompilerId.CLANG_CL:
                if line.startswith('"?'):
                    current_instructions = []
                    # skip "
                    parsed_functions[demangle_msvc(line)] = current_instructions
                    continue
            elif cxx_compiler_id == CxxCompilerId.CLANG:
                if line.startswith('_Z'):
                    if len(line) >= 3 and line[2].isdigit():
                        current_instructions = []
                        parsed_functions[demangle_itanium(line)] = current_instructions
                    else:
                        current_instructions = None
                    continue
            elif cxx_compiler_id == CxxCompilerId.GCC:
                label = line.rstrip('\n') # gcc may emit function labels quoted
                if label.endswith(':'):
                    label = label[:-1]
                    if label.startswith('"') and label.endswith('"'):
                        label = label[1:-1]
                    
                    if label.startswith('_Z') and len(label) >= 3 and label[2].isdigit():
                        current_instructions = []
                        parsed_functions[demangle_itanium(label)] = current_instructions
                        continue
    
        if current_instructions is None:
            continue
        current_instructions.append(line)
    return parsed_functions

REMOVE_INSTRUCTIONS: set[str] = {
    '.cfi_startproc', '.cfi_endproc', '.size', '.ident', '.section', '.p2align', '.globl', '.type', '.addrsig',
    '.def', '.scl', '.endef', '.ascii', '.seh_proc', '.loc', '.seh_stackalloc', '.seh_endprologue', '.seh_startepilogue',
    '.seh_endepilogue', '.seh_endproc', '.seh_pushreg', '.file', '.asciz', '.short', '.long', '.byte',
    '.linkonce', '.align', '.cfi_def_cfa_offset', '.string', '.zero', '.comm', '.local',
    'endbr64', 'endbr32',
    # AArch64 directives
    '.hword', '.word', '.xword', '.quad', '.syntax', '.variant_pcs', '.inst',
    '.cfi_offset', '.cfi_restore', '.cfi_remember_state', '.cfi_restore_state',
    '.cfi_def_cfa', '.cfi_def_cfa_register', '.cfi_adjust_cfa_offset',
    '.cfi_escape', '.cfi_personality', '.cfi_lsda',
}

def normalize_asm(insts: list[str]) -> list[str]:
    new_insts: list[str] = []
    for inst in insts:
        new_inst = inst.replace('\t', ' ')
        if new_inst.partition(' ')[0] in REMOVE_INSTRUCTIONS:
            continue

        if target_arch.is_aarch64():
            new_inst = new_inst.replace('#', '')
            new_insts.append(new_inst)
            continue

        if cxx_compiler_id == CxxCompilerId.MSVC:
            # jg SHORT .L0 -> jg .L0
            new_inst = re.sub(r'^(j[a-z]{1,2}) (?:SHORT|FAR|NEAR) (.+)', r'\1 \2', new_inst)
            # ret 0 -> ret
            if new_inst == 'ret 0': new_inst = 'ret' 
            if new_inst == 'int 3': new_inst = 'int3'
        if cxx_compiler_id in (CxxCompilerId.MSVC, CxxCompilerId.GCC):
            # [rcx+rax*4+8] -> [rcx + rax*4 + 8]
            new_inst = re.sub(r'\[(.+)\]', lambda m: f'[{m[1].replace("+", " + ").replace("-", " - ")}]', new_inst)
            # mov DWORD PTR [rcx+rax*4+8], 6 -> mov	dword ptr [rcx+rax*4+8], 6
            new_inst = re.sub(r'(BYTE|WORD|DWORD|QWORD|XMMWORD|YMMWORD|ZMMWORD) PTR', lambda m: m[0].lower(), new_inst)
        if cxx_compiler_id == CxxCompilerId.GCC:
            # 8[rdi + rdx*4] -> [rdi + rdx*4 + 8]
            new_inst = re.sub(r'(-)?(\d+)\[(.+)\]', lambda m: f'[{m[3]} {m[1] or "+"} {m[2]}]', new_inst)
        if cxx_compiler_id in (CxxCompilerId.CLANG, CxxCompilerId.CLANG_CL):
            # [rdi + 4*rax + 8] -> [rdi + rax*4 + 8]
            new_inst = re.sub(r'(\d)\*([a-z0-9]+)', r'\2*\1', new_inst)
        if cxx_compiler_id in (CxxCompilerId.GCC, CxxCompilerId.CLANG_CL):
            # call "function" -> call function
            # call "function"@PLT -> call function@PLT
            new_inst = re.sub(r'^((?:call|jmp|j[a-z]{1,4})) "([^"]+)"(.*)$', r'\1 \2\3', new_inst)
        if cxx_compiler_id != CxxCompilerId.MSVC:
            # movabs rax, 12345 -> mov rax, 12345
            new_inst = f'mov {new_inst[len("movabs "):]}' if new_inst.startswith('movabs ') else new_inst
        # movzx eax, byte ptr [rdi] -> movzx eax, [rdi]
        new_inst = re.sub(r'^([a-z]\w* [a-z]\w*), (?:byte|word|dword|qword|xmmword|ymmword|zmmword) ptr (\[.+\])$', r'\1, \2', new_inst, flags=re.IGNORECASE)
        # mov byte ptr [rdi], al -> mov [rdi], al
        new_inst = re.sub(r'^([a-z]\w*) (?:byte|word|dword|qword|xmmword|ymmword|zmmword) ptr (\[.+\]), ([a-z]\w*)$', r'\1 \2, \3', new_inst, flags=re.IGNORECASE)

        new_insts.append(new_inst)

    label_pattern = r'\$L[LN][\w@]+' if cxx_compiler_id == CxxCompilerId.MSVC else r'\.L\w+'

    # remove leading label
    if len(new_insts) > 0 and re.fullmatch(f'{label_pattern}:', new_insts[0]):
        del new_insts[0]
    # remove trailing label
    if len(new_insts) > 0 and re.fullmatch(f'{label_pattern}:', new_insts[-1]):
        del new_insts[-1]

    label_map: dict[str, str] = {}
    label_idx: int = 0
    def label_repl(m: re.Match[str]) -> str:
        nonlocal label_idx

        old_label = m.group(0)
        if old_label not in label_map:
            label_map[old_label] = f'.L{label_idx}'
            label_idx += 1
        return label_map[old_label]

    new_insts = [re.sub(label_pattern, label_repl, inst) for inst in new_insts]
    return new_insts

def parse_target_asm(file: TextIO) -> dict[str, TargetFunction]:
    parsed_functions: dict[str, TargetFunction] = {}
    current_function: TargetFunction | None = None
    for i, line in enumerate(file, start=1):
        if not line.startswith(TARGET_ASM_PREFIX):
            continue
        line = line[len(TARGET_ASM_PREFIX):].strip()

        func_match = re.fullmatch(r'\[(\w+)\]', line)
        if func_match is not None:
            func_name = func_match[1]
            if func_name in parsed_functions:
                first_line = parsed_functions[func_name].source_line.number
                raise PreprocessorError(f'Duplicate function "{func_name}" (first defined at line {first_line}, again at line {i})')
            
            current_function = TargetFunction(source_line=SourceLine(i, func_name), instructions=[])
            parsed_functions[func_name] = current_function
        elif current_function is not None:
            current_function.instructions.append(SourceLine(i, line))

    return parsed_functions

class EvaluationError(Exception):
    pass

def parse_version_str(version_str: str) -> Version:
    if not version_str:
        raise EvaluationError('Empty version in version constraint')
    parts = version_str.split('.')
    if len(parts) > 4:
        raise EvaluationError(f'Too many version components in "{version_str}" (max 4)')
    result: list[int] = []
    for part in parts:
        if not part.isdigit():
            raise EvaluationError(f'Invalid version component "{part}" in "{version_str}"')
        result.append(int(part))
    while len(result) < 4:
        result.append(0)
    return (result[0], result[1], result[2], result[3])

def check_version_constraint(version: Version, constraint_str: str) -> bool:
    constraint_str = constraint_str.strip()
    if not constraint_str:
        raise EvaluationError('Empty version constraint')

    if '..' in constraint_str:
        start_str, _, end_str = constraint_str.partition('..')
        inclusive_end = end_str.startswith('=')
        if inclusive_end:
            end_str = end_str[1:]
        start_str = start_str.strip()
        end_str = end_str.strip()

        if not start_str and not end_str:
            raise EvaluationError(f'Invalid version range: "{constraint_str}"')

        if start_str:
            if version < parse_version_str(start_str):
                return False
        if end_str:
            end = parse_version_str(end_str)
            if inclusive_end:
                if version > end:
                    return False
            else:
                if version >= end:
                    return False
        return True
    
    # legacy
    if constraint_str[:2] in ('==', '>=', '<='):
        operator = constraint_str[:2]
        version_part = constraint_str[2:]
    elif constraint_str[0] in ('<', '>'):
        operator = constraint_str[:1]
        version_part = constraint_str[1:]
    else:
        operator = '=='
        version_part = constraint_str

    for actual, expected_str in itertools.zip_longest(version, version_part.split('.'), fillvalue='0'):
        if expected_str == '*':
            break
        actual = int(actual)
        expected = int(expected_str)
        if operator == '==':
            if actual != expected: return False
        elif operator == '>':
            if actual > expected: return True
            if actual < expected: return False
        elif operator == '>=':
            if actual > expected: return True
            if actual < expected: return False
        elif operator == '<':
            if actual < expected: return True
            if actual > expected: return False
        elif operator == '<=':
            if actual < expected: return True
            if actual > expected: return False
    return operator in ('==', '>=', '<=')

def eval_expr(lexer: Lexer, symbols: dict[str, Symbol], *, min_bp: int = 0) -> bool:
    # uses Pratt parsing
    lhs_token = lexer.next()
    if lhs_token is None:
        raise EvaluationError('Unexpected EOF')

    if lhs_token == '(':
        lhs = eval_expr(lexer, symbols, min_bp=0)
        if lexer.next() != ')':
            raise EvaluationError('Expected closing parenthesis ")"')
    elif (prefix_bp := prefix_binding_power(lhs_token)) is not None:
        rhs = eval_expr(lexer, symbols, min_bp=prefix_bp)
        lhs = eval_prefix_op(lhs_token, rhs)
    elif lhs_token == 'true':
        lhs = True
    elif lhs_token == 'false':
        lhs = False
    elif lhs_token.startswith('$'):
        symbol = symbols[lhs_token]

        constraint_token = lexer.peek()
        has_constraint = constraint_token is not None and constraint_token.startswith('[') and constraint_token.endswith(']')
        if has_constraint:
            lexer.next() # advace past [..]

        if symbol is None:
            lhs = False
        elif isinstance(symbol, bool):
            lhs = symbol
        elif has_constraint:
            lhs = check_version_constraint(symbol, constraint_token[1:-1].strip())
        else:
            lhs = True
    else:
        raise EvaluationError(f'Invalid token: "{lhs_token}"')

    while True:
        op = lexer.peek()
        if op is None: break

        if (binding_power := infix_binding_power(op)) is not None:
            left_bp, right_bp = binding_power
            if left_bp < min_bp:
                break
            lexer.next() # consume operator
            rhs = eval_expr(lexer, symbols, min_bp=right_bp)
            lhs = eval_op(lhs, rhs, op)
            continue
        if op == ')':
            break
        raise EvaluationError(f'Unexpected token {op!r} in expression')
    return lhs

def infix_binding_power(op: str) -> tuple[int, int] | None:
    if op == '&':
        return (3, 4)
    if op == '|':
        return (1, 2)
    return None
def eval_op(lhs: bool, rhs: bool, op: str) -> bool:
    if op == '&':
        return lhs and rhs
    if op == '|':
        return lhs or rhs
    raise EvaluationError(f'Bad operator: "{op}"')
def prefix_binding_power(op: str) -> int | None:
    if op == '!':
        return 5
    return None
def eval_prefix_op(op: str, operand: bool) -> bool:
    if op == '!':
        return not operand
    raise EvaluationError(f'Bad prefix operator: "{op}"')

def partition(pred: Callable[[T], bool], iterable: Iterable[T]) -> tuple[list[T], list[T]]:
    trues: list[T] = []
    falses: list[T] = []
    for item in iterable:
        if pred(item):
            trues.append(item)
        else:
            falses.append(item)
    return trues, falses

class PreprocessorError(Exception):
    pass

def preprocess_target_asm(insts: list[SourceLine], symbols: dict[str, Symbol]) -> PreprocessedAsm:
    emit = True
    eval_errors: list[tuple[int, str]] = []

    branches: list[Branch] = []
    current_branch: Branch = Branch(if_line=SourceLine(-1, ''), lines=[], emitted=True) # the preamble branch

    for line in insts:
        text = line.text

        if text.startswith('@'):
            if text.startswith('@if '):
                if current_branch.if_line.number == -1:
                    if len(current_branch.lines) > 0:
                        raise PreprocessorError(f'Unconditional lines before the first @if are not allowed (lines {current_branch.lines[0].number}-{current_branch.lines[-1].number})')
                else:
                    branches.append(current_branch)

                expr_text = text[len('@if '):]
                try:
                    emit = eval_expr(Lexer(expr_text), symbols)
                except EvaluationError as e:
                    eval_errors.append((line.number, str(e)))
                    emit = False
                current_branch = Branch(if_line=line, lines=[], emitted=emit) # first @if overwrites the preamble branch
            elif text.startswith('@error'):
                if current_branch.emitted:
                    err_msg = text[len('@error '):].strip()
                    if len(err_msg) == 0:
                        raise PreprocessorError(f'Preprocessor error at line {line.number}')
                    else:
                        raise PreprocessorError(f'Preprocessor error (line {line.number}): {err_msg}')
            else:
                raise PreprocessorError(f'Unknown preprocessor directive at line {line.number}: "{text}"')
            continue

        current_branch.lines.append(line)

    branches.append(current_branch)

    if len(eval_errors) > 0:
        desc = '\n'.join(f'    line {ln}: {msg}' for ln, msg in eval_errors)
        raise PreprocessorError(f'@if condition(s) failed to evaluate:\n{desc}')
    
    emitted, not_emitted = partition(lambda b: b.emitted, branches)

    if len(emitted) >= 2:
        # not preamble branch since it will be overwriten
        matched_desc = '\n'.join(f'    line {branch.if_line.number}: {branch.if_line.text}' for branch in emitted)
        raise PreprocessorError(f'Multiple @if conditions are true. Only one @if block may be active. Matched @if conditions:\n{matched_desc}')

    return PreprocessedAsm(emitted_branch=emitted[0] if len(emitted) == 1 else None, alternate_branches=not_emitted)

def parse_stdlib_version(stdlib_id: str, raw: str) -> Version:
    if stdlib_id == 'libc++':
        # _LIBCPP_VERSION = major*10000 + minor*100 + patch
        v = int(raw)
        return (v // 10000, (v // 100) % 100, v % 100, 0)

    if stdlib_id == 'libstdc++':
        # _GLIBCXX_RELEASE = major
        return (int(raw), 0, 0, 0)

    if stdlib_id == 'stl':
        # _MSVC_STL_VERSION = major*10 + minor
        v = int(raw)
        return (v // 10, v % 10, 0, 0)

    assert False, f'Unknown C++ standard library implementation: "{stdlib_id}"'

def get_expression_symbols(compiler_version_str: str, stdlib_id: str, raw_stdlib_version: str, target_os: str) -> dict[str, Symbol]:
    symbols: dict[str, Symbol] = {}

    ver_parts = compiler_version_str.split('.')
    comp_ver = (
        int(ver_parts[0]),
        int(ver_parts[1]) if len(ver_parts) > 1 else 0,
        int(ver_parts[2]) if len(ver_parts) > 2 else 0,
        int(ver_parts[3]) if len(ver_parts) > 3 else 0
    )

    symbols['$clang'] = comp_ver if cxx_compiler_id == CxxCompilerId.CLANG else None
    symbols['$msvc'] = comp_ver if cxx_compiler_id == CxxCompilerId.MSVC else None
    symbols['$clang-cl'] = comp_ver if cxx_compiler_id == CxxCompilerId.CLANG_CL else None
    symbols['$gcc'] = comp_ver if cxx_compiler_id == CxxCompilerId.GCC else None

    stdlib_version = parse_stdlib_version(stdlib_id, raw_stdlib_version)

    symbols['$stl'] = stdlib_version if stdlib_id == 'stl' else None
    symbols['$libstdcxx'] = stdlib_version if stdlib_id == 'libstdc++' else None
    symbols['$libcxx'] = stdlib_version if stdlib_id == 'libc++' else None

    symbols['$windows'] = target_os == 'Windows'
    symbols['$linux'] = target_os == 'Linux'
    symbols['$macos'] = target_os == 'Darwin'
    symbols['$android'] = target_os == 'Android'
    symbols['$ios'] = target_os == 'iOS'

    symbols['$ms-abi'] = target_os == 'Windows'
    symbols['$sysv-abi'] = target_os != 'Windows'

    symbols['$arm64'] = target_arch == TargetArch.ARM64
    symbols['$arm64ec'] = target_arch == TargetArch.ARM64EC
    symbols['$x64'] = target_arch == TargetArch.X64
    symbols['$x86'] = target_arch == TargetArch.X86
    symbols['$arm'] = target_arch == TargetArch.ARM
    symbols['$riscv'] = target_arch == TargetArch.RISCV
    symbols['$ppc64'] = target_arch == TargetArch.PPC64

    return symbols

def compare_disassembly(func_name: SourceLine, src_file: Path, pp_asm: PreprocessedAsm, actual: list[str]) -> bool:
    expected_text = [line.text for line in pp_asm.emitted_branch.lines] if pp_asm.emitted_branch is not None else []
    if expected_text == actual:
        return True
    
    start_line = pp_asm.emitted_branch.if_line.number if pp_asm.emitted_branch is not None else func_name.number

    if pp_asm.emitted_branch is not None:
        print(f'{pp_asm.emitted_branch.if_line.text}')
    print(f'{func_name.text}: ({src_file.name}:{start_line})')
    
    for line in actual:
        print(f'+ {line}')
    print(f'({len(actual)} lines)')

    if len(expected_text) > 0:
        print()
        
    for line in expected_text:
        print(f'- {line}')
    if len(expected_text) > 0:
        print(f'({len(expected_text)} lines)')

    for branch in pp_asm.alternate_branches:
        if [line.text for line in branch.lines] == actual:
            print(f'Hint: the actual assembly matches an alternate branch at {src_file.name}:{branch.if_line.number}: "{branch.if_line.text}"')

    print()

    return False

if __name__ == '__main__':
    main()
