#include <opt/option.hpp>
#include <cstdint>

//'[make_option_bool]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, edi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], sil
//' ret
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux & $gcc
//' ret
//'@if $arm64 & $linux & $clang
//' and w0, w0, 0x1
//' ret
opt::option<bool> make_option_bool(bool x) {
    return x;
}

//'[make_none_option_bool]
//'@if $x64 & $linux & $clang[16..]
//' mov al, 2
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov byte ptr [rdi], 2
//' ret
//'@if $x64 & $windows & $clang
//' mov al, 2
//' ret
//'@if $x64 & $linux & $gcc
//' mov eax, 2
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, 2
//' ret
//'@if $arm64 & $linux
//' mov w0, 2
//' ret
opt::option<bool> make_none_option_bool() {
    return opt::none;
}

//'[make_option_bool_flag]
//'@if $x64 & $linux & $clang[16..]
//' lea eax, [rdi + 256]
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], sil
//' mov byte ptr [rdi + 1], 1
//' ret
//'@if $x64 & $windows & $clang
//' movzx eax, cl
//' or eax, 256
//' ret
//'@if $x64 & $linux & $gcc[12..]
//' movzx eax, dil
//' mov ah, 1
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' xor eax, eax
//' mov al, dil
//' mov ah, 1
//' ret
//'@if $x64 & $windows & $gcc
//' movzx eax, cl
//' mov ah, 1
//' ret
//'@if $arm64 & $linux & $gcc[12..]
//' mov w1, 0
//' mov w2, 1
//' bfi w1, w0, 0, 8
//' bfi w1, w2, 8, 8
//' mov w0, w1
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' mov w1, 0
//' bfi w1, w0, 0, 8
//' mov w0, 1
//' bfi w1, w0, 8, 8
//' mov w0, w1
//' ret
//'@if $arm64 & $linux & $clang
//' mov w8, 256
//' bfxil w8, w0, 0, 1
//' mov w0, w8
//' ret
opt::option<bool, opt::flag> make_option_bool_flag(bool x) {
    return x;
}

//'[make_none_option_bool_flag]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' xor eax, eax
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov word ptr [rdi], 0
//' ret
//'@if $x64 & $windows
//' xor eax, eax
//' ret
//'@if $arm64 & $linux & $gcc
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang
//' mov w0, wzr
//' ret
opt::option<bool, opt::flag> make_none_option_bool_flag() {
    return opt::none;
}

//'[make_option_float]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' movss [rdi], xmm0
//' ret
//'@if $x64 & $windows
//' movd eax, xmm0
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<float> make_option_float(float x) {
    return x;
}

//'[make_none_option_float]
//'@if $x64 & $linux & $clang[16..]
//' movss xmm0, [rip + .L0]
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi], -8331776
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov eax, -8331776
//' vmovd xmm0, eax
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' mov eax, -8331776
//' movd xmm0, eax
//' ret
//'@if $x64 & $windows
//' mov eax, -8331776
//' ret
//'@if $arm64 & $linux & $gcc
//' mov w0, 56832
//' movk w0, 0xff80, lsl 16
//' fmov s0, w0
//' ret
//'@if $arm64 & $linux & $clang
//' mov w8, 56832
//' movk w8, 65408, lsl 16
//' fmov s0, w8
//' ret
opt::option<float> make_none_option_float() {
    return opt::none;
}

//'[make_option_double]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' movsd [rdi], xmm0
//' ret
//'@if $x64 & $windows
//' movq rax, xmm0
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<double> make_option_double(double x) {
    return x;
}

//'[make_none_option_double]
//'@if $x64 & $linux & $clang[16..]
//' movsd xmm0, [rip + .L0]
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov rcx, -4258761611018240
//' mov [rdi], rcx
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov rax, -4258761611018240
//' vmovq xmm0, rax
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' mov rax, -4258761611018240
//' movq xmm0, rax
//' ret
//'@if $x64 & $windows
//' mov rax, -4258761611018240
//' ret
//'@if $arm64 & $linux & $gcc
//' adrp x0, .L0
//' ldr d0, [x0, :lo12:.L0]
//' ret
//'@if $arm64 & $linux & $clang
//' adrp x8, .L0
//' ldr d0, [x8, :lo12:.L0]
//' ret
opt::option<double> make_none_option_double() {
    return opt::none;
}

//'[make_option_pointer]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, rdi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], rsi
//' ret
//'@if $x64 & $windows
//' mov rax, rcx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<int*> make_option_pointer(int* x) {
    return x;
}

//'[make_none_option_pointer]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, -9079256848778918938
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov rcx, -9079256848778918938
//' mov [rdi], rcx
//' ret
//'@if $x64 & $windows
//' mov rax, -9079256848778918938
//' ret
//'@if $arm64 & $linux & $gcc
//' mov x0, 998
//' movk x0, 0x8200, lsl 48
//' ret
//'@if $arm64 & $linux & $clang
//' mov x0, 998
//' movk x0, 33280, lsl 48
//' ret
opt::option<int*> make_none_option_pointer() {
    return opt::none;
}

//'[make_option_function_pointer]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, rdi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], rsi
//' ret
//'@if $x64 & $windows
//' mov rax, rcx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<int(*)(int)> make_option_function_pointer(int (*x)(int)) {
    return x;
}

//'[make_none_option_function_pointer]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, -9079256848778918938
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov rcx, -9079256848778918938
//' mov [rdi], rcx
//' ret
//'@if $x64 & $windows
//' mov rax, -9079256848778918938
//' ret
//'@if $arm64 & $linux & $gcc
//' mov x0, 998
//' movk x0, 0x8200, lsl 48
//' ret
//'@if $arm64 & $linux & $clang
//' mov x0, 998
//' movk x0, 33280, lsl 48
//' ret
opt::option<int(*)(int)> make_none_option_function_pointer() {
    return opt::none;
}

//'[make_option_option_bool]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, edi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], sil
//' ret
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux & $gcc
//' ret
//'@if $arm64 & $linux & $clang
//' and w0, w0, 0x1
//' ret
opt::option<opt::option<bool>> make_option_option_bool(bool x) {
    return x;
}

//'[make_none_option_option_bool]
//'@if $x64 & $linux & $clang[16..]
//' mov al, 3
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov byte ptr [rdi], 3
//' ret
//'@if $x64 & $windows & $clang
//' mov al, 3
//' ret
//'@if $x64 & $linux & $gcc
//' mov eax, 3
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, 3
//' ret
//'@if $arm64 & $linux
//' mov w0, 3
//' ret
opt::option<opt::option<bool>> make_none_option_option_bool() {
    return opt::none;
}

//'[make_option_option_option_bool]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, edi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], sil
//' ret
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux & $gcc
//' ret
//'@if $arm64 & $linux & $clang
//' and w0, w0, 0x1
//' ret
opt::option<opt::option<opt::option<bool>>> make_option_option_option_bool(bool x) {
    return x;
}

//'[make_none_option_option_option_bool]
//'@if $x64 & $linux & $clang[16..]
//' mov al, 4
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov byte ptr [rdi], 4
//' ret
//'@if $x64 & $windows & $clang
//' mov al, 4
//' ret
//'@if $x64 & $linux & $gcc
//' mov eax, 4
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, 4
//' ret
//'@if $arm64 & $linux
//' mov w0, 4
//' ret
opt::option<opt::option<opt::option<bool>>> make_none_option_option_option_bool() {
    return opt::none;
}

//'[make_option_option_int32]
//'@if $x64 & $linux & $clang[16..]
//' mov ecx, edi
//' mov rax, 4294967296
//' or rax, rcx
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], esi
//' mov dword ptr [rdi + 4], 1
//' ret
//'@if $x64 & $windows & $clang
//' mov ecx, ecx
//' mov rax, 4294967296
//' or rax, rcx
//' ret
//'@if $x64 & $linux & $gcc
//' mov eax, edi
//' bts rax, 32
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, ecx
//' bts rax, 32
//' ret
//'@if $arm64 & $linux & $gcc
//' uxtw x0, w0
//' orr x0, x0, 4294967296
//' ret
//'@if $arm64 & $linux & $clang
//' mov w8, w0
//' orr x0, x8, 0x100000000
//' ret
opt::option<opt::option<int32_t>> make_option_option_int32(int32_t x) {
    return x;
}

//'[make_none_option_option_int32]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, 8589934592
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov byte ptr [rdi + 4], 2
//' ret
//'@if $x64 & $windows
//' mov rax, 8589934592
//' ret
//'@if $arm64 & $linux
//' mov x0, 8589934592
//' ret
opt::option<opt::option<int32_t>> make_none_option_option_int32() {
    return opt::none;
}

//'[make_option_int32_min]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, edi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], esi
//' ret
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<int32_t, opt::min> make_option_int32_min(int32_t x) {
    return x;
}

//'[make_none_option_int32_min]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, -2147483648
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi], -2147483648
//' ret
//'@if $x64 & $windows
//' mov eax, -2147483648
//' ret
//'@if $arm64 & $linux
//' mov w0, -2147483648
//' ret
opt::option<int32_t, opt::min> make_none_option_int32_min() {
    return opt::none;
}

//'[make_option_uint8_min]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, edi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], sil
//' ret
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<uint8_t, opt::min> make_option_uint8_min(uint8_t x) {
    return x;
}

//'[make_none_option_uint8_min]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' xor eax, eax
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov byte ptr [rdi], 0
//' ret
//'@if $x64 & $windows
//' xor eax, eax
//' ret
//'@if $arm64 & $linux & $gcc
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang
//' mov w0, wzr
//' ret
opt::option<uint8_t, opt::min> make_none_option_uint8_min() {
    return opt::none;
}

//'[make_option_int32_max]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, edi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], esi
//' ret
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<int32_t, opt::max> make_option_int32_max(int32_t x) {
    return x;
}

//'[make_none_option_int32_max]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, 2147483647
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi], 2147483647
//' ret
//'@if $x64 & $windows
//' mov eax, 2147483647
//' ret
//'@if $arm64 & $linux
//' mov w0, 2147483647
//' ret
opt::option<int32_t, opt::max> make_none_option_int32_max() {
    return opt::none;
}

//'[make_option_uint32_max]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, edi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], esi
//' ret
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<uint32_t, opt::max> make_option_uint32_max(uint32_t x) {
    return x;
}

//'[make_none_option_uint32_max]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, -1
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi], -1
//' ret
//'@if $x64 & $windows
//' mov eax, -1
//' ret
//'@if $arm64 & $linux
//' mov w0, -1
//' ret
opt::option<uint32_t, opt::max> make_none_option_uint32_max() {
    return opt::none;
}

//'[make_option_uint64_max]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, rdi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], rsi
//' ret
//'@if $x64 & $windows
//' mov rax, rcx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<uint64_t, opt::max> make_option_uint64_max(uint64_t x) {
    return x;
}

//'[make_none_option_uint64_max]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, -1
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov qword ptr [rdi], -1
//' ret
//'@if $x64 & $windows
//' mov rax, -1
//' ret
//'@if $arm64 & $linux
//' mov x0, -1
//' ret
opt::option<uint64_t, opt::max> make_none_option_uint64_max() {
    return opt::none;
}

//'[make_option_float_qnan]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' movss [rdi], xmm0
//' ret
//'@if $x64 & $windows
//' movd eax, xmm0
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<float, opt::qnan> make_option_float_qnan(float x) {
    return x;
}

//'[make_none_option_float_qnan]
//'@if $x64 & $linux & $clang[16..]
//' movss xmm0, [rip + .L0]
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi], -4137472
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov eax, -4137472
//' vmovd xmm0, eax
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' mov eax, -4137472
//' movd xmm0, eax
//' ret
//'@if $x64 & $windows
//' mov eax, -4137472
//' ret
//'@if $arm64 & $linux & $gcc
//' mov w0, 56832
//' movk w0, 0xffc0, lsl 16
//' fmov s0, w0
//' ret
//'@if $arm64 & $linux & $clang
//' mov w8, 56832
//' movk w8, 65472, lsl 16
//' fmov s0, w8
//' ret
opt::option<float, opt::qnan> make_none_option_float_qnan() {
    return opt::none;
}

//'[make_option_float_snan]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' movss [rdi], xmm0
//' ret
//'@if $x64 & $windows
//' movd eax, xmm0
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<float, opt::snan> make_option_float_snan(float x) {
    return x;
}

//'[make_none_option_float_snan]
//'@if $x64 & $linux & $clang[16..]
//' movss xmm0, [rip + .L0]
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi], -8331776
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov eax, -8331776
//' vmovd xmm0, eax
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' mov eax, -8331776
//' movd xmm0, eax
//' ret
//'@if $x64 & $windows
//' mov eax, -8331776
//' ret
//'@if $arm64 & $linux & $gcc
//' mov w0, 56832
//' movk w0, 0xff80, lsl 16
//' fmov s0, w0
//' ret
//'@if $arm64 & $linux & $clang
//' mov w8, 56832
//' movk w8, 65408, lsl 16
//' fmov s0, w8
//' ret
opt::option<float, opt::snan> make_none_option_float_snan() {
    return opt::none;
}

//'[make_option_double_qnan]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' movsd [rdi], xmm0
//' ret
//'@if $x64 & $windows
//' movq rax, xmm0
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<double, opt::qnan> make_option_double_qnan(double x) {
    return x;
}

//'[make_none_option_double_qnan]
//'@if $x64 & $linux & $clang[16..]
//' movsd xmm0, [rip + .L0]
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov rcx, -2006961797332992
//' mov [rdi], rcx
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov rax, -2006961797332992
//' vmovq xmm0, rax
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' mov rax, -2006961797332992
//' movq xmm0, rax
//' ret
//'@if $x64 & $windows
//' mov rax, -2006961797332992
//' ret
//'@if $arm64 & $linux & $gcc
//' adrp x0, .L0
//' ldr d0, [x0, :lo12:.L0]
//' ret
//'@if $arm64 & $linux & $clang
//' adrp x8, .L0
//' ldr d0, [x8, :lo12:.L0]
//' ret
opt::option<double, opt::qnan> make_none_option_double_qnan() {
    return opt::none;
}

//'[make_option_double_snan]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' movsd [rdi], xmm0
//' ret
//'@if $x64 & $windows
//' movq rax, xmm0
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<double, opt::snan> make_option_double_snan(double x) {
    return x;
}

//'[make_none_option_double_snan]
//'@if $x64 & $linux & $clang[16..]
//' movsd xmm0, [rip + .L0]
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov rcx, -4258761611018240
//' mov [rdi], rcx
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov rax, -4258761611018240
//' vmovq xmm0, rax
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' mov rax, -4258761611018240
//' movq xmm0, rax
//' ret
//'@if $x64 & $windows
//' mov rax, -4258761611018240
//' ret
//'@if $arm64 & $linux & $gcc
//' adrp x0, .L0
//' ldr d0, [x0, :lo12:.L0]
//' ret
//'@if $arm64 & $linux & $clang
//' adrp x8, .L0
//' ldr d0, [x8, :lo12:.L0]
//' ret
opt::option<double, opt::snan> make_none_option_double_snan() {
    return opt::none;
}

//'[make_option_int32_niche_0]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, edi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], esi
//' ret
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<int32_t, opt::niche<0>> make_option_int32_niche_0(int32_t x) {
    return x;
}

//'[make_none_option_int32_niche_0]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' xor eax, eax
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi], 0
//' ret
//'@if $x64 & $windows
//' xor eax, eax
//' ret
//'@if $arm64 & $linux & $gcc
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang
//' mov w0, wzr
//' ret
opt::option<int32_t, opt::niche<0>> make_none_option_int32_niche_0() {
    return opt::none;
}

//'[make_none_option_uint64_niche_0]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' xor eax, eax
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov qword ptr [rdi], 0
//' ret
//'@if $x64 & $windows
//' xor eax, eax
//' ret
//'@if $arm64 & $linux & $gcc
//' mov x0, 0
//' ret
//'@if $arm64 & $linux & $clang
//' mov x0, xzr
//' ret
opt::option<uint64_t, opt::niche<0>> make_none_option_uint64_niche_0() {
    return opt::none;
}

//'[make_none_option_int32_niche_neg1]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov eax, -1
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi], -1
//' ret
//'@if $x64 & $windows
//' mov eax, -1
//' ret
//'@if $arm64 & $linux
//' mov w0, -1
//' ret
opt::option<int32_t, opt::niche<-1>> make_none_option_int32_niche_neg1() {
    return opt::none;
}

//'[make_none_option_uint8_niche_123]
//'@if $x64 & $linux & $clang[16..]
//' mov al, 123
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov byte ptr [rdi], 123
//' ret
//'@if $x64 & $windows & $clang
//' mov al, 123
//' ret
//'@if $x64 & $linux & $gcc
//' mov eax, 123
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, 123
//' ret
//'@if $arm64 & $linux
//' mov w0, 123
//' ret
opt::option<uint8_t, opt::niche<123>> make_none_option_uint8_niche_123() {
    return opt::none;
}

struct Struct1 {
    int32_t a;
    float b;
};

//'[make_option_struct1]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, rdi
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov [rdi], rsi
//' ret
//'@if $x64 & $windows
//' mov rax, rcx
//' ret
//'@if $arm64 & $linux
//' ret
opt::option<Struct1, opt::member<&Struct1::b>> make_option_struct1(Struct1 x) {
    return x;
}

//'[make_none_option_struct1]
//'@if $x64 & $linux & ($clang[16..] | $gcc)
//' mov rax, -35784705437597696
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, rdi
//' mov dword ptr [rdi + 4], -8331776
//' ret
//'@if $x64 & $windows
//' mov rax, -35784705437597696
//' ret
//'@if $arm64 & $linux & $gcc
//' mov x0, 244091581366272
//' movk x0, 0xff80, lsl 48
//' ret
//'@if $arm64 & $linux & $clang
//' mov x0, 244091581366272
//' movk x0, 65408, lsl 48
//' ret
opt::option<Struct1, opt::member<&Struct1::b>> make_none_option_struct1() {
    return opt::none;
}






//'[emplace_option_bool]
//'@if $x64 & $linux
//' mov [rdi], sil
//' ret
//'@if $x64 & $windows
//' mov [rcx], dl
//' ret
//'@if $arm64 & $linux
//' strb w1, [x0]
//' ret
void emplace_option_bool(opt::option<bool>& x, bool y) {
    x.emplace(y);
}

//'[emplace_option_float]
//'@if $x64 & $linux & ($clang | $gcc[..14])
//' movss [rdi], xmm0
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' vmovss [rdi], xmm0
//' ret
//'@if $x64 & $windows
//' movss [rcx], xmm1
//' ret
//'@if $arm64 & $linux
//' str s0, [x0]
//' ret
void emplace_option_float(opt::option<float>& x, float y) {
    x.emplace(y);
}

//'[emplace_option_double]
//'@if $x64 & $linux & ($clang | $gcc[..14])
//' movsd [rdi], xmm0
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' vmovsd [rdi], xmm0
//' ret
//'@if $x64 & $windows
//' movsd [rcx], xmm1
//' ret
//'@if $arm64 & $linux
//' str d0, [x0]
//' ret
void emplace_option_double(opt::option<double>& x, double y) {
    x.emplace(y);
}

//'[emplace_option_uint64_max]
//'@if $x64 & $linux
//' mov [rdi], rsi
//' ret
//'@if $x64 & $windows
//' mov [rcx], rdx
//' ret
//'@if $arm64 & $linux
//' str x1, [x0]
//' ret
void emplace_option_uint64_max(opt::option<uint64_t, opt::max>& x, uint64_t y) {
    x.emplace(y);
}

//'[emplace_option_struct1_member]
//'@if $x64 & $linux & ($clang | $gcc[..14])
//' mov [rdi], esi
//' movss [rdi + 4], xmm0
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov [rdi], esi
//' vmovss [rdi + 4], xmm0
//' ret
//'@if $x64 & $windows
//' mov [rcx], edx
//' movss [rcx + 4], xmm2
//' ret
//'@if $arm64 & $linux & $gcc
//' str w1, [x0]
//' str s0, [x0, 4]
//' ret
//'@if $arm64 & $linux & $clang[16..]
//' fmov w8, s0
//' mov w9, w1
//' orr x8, x9, x8, lsl 32
//' str x8, [x0]
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' fmov w8, s0
//' mov w9, w1
//' bfi x9, x8, 32, 32
//' str x9, [x0]
//' ret
void emplace_option_struct1_member(opt::option<Struct1, opt::member<&Struct1::b>>& x, int32_t a, float b) {
    x.emplace(Struct1{a, b});
}






//'[has_value_option_bool]
//'@if $x64 & $linux
//' cmp byte ptr [rdi], 2
//' setne al
//' ret
//'@if $x64 & $windows
//' cmp byte ptr [rcx], 2
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldrb w0, [x0]
//' cmp w0, 2
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldrb w8, [x0]
//' cmp w8, 2
//' cset w0, ne
//' ret
bool has_value_option_bool(const opt::option<bool>& x) {
    return x.has_value();
}

//'[has_value_option_float]
//'@if $x64 & $linux
//' cmp dword ptr [rdi], -8331776
//' setne al
//' ret
//'@if $x64 & $windows
//' cmp dword ptr [rcx], -8331776
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr w0, [x0]
//' mov w1, 56832
//' movk w1, 0xff80, lsl 16
//' cmp w0, w1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldr w8, [x0]
//' add w8, w8, 2034, lsl 12
//' cmn w8, 512
//' cset w0, ne
//' ret
bool has_value_option_float(const opt::option<float>& x) {
    return x.has_value();
}

//'[has_value_option_double]
//'@if $x64 & $linux
//' mov rax, -4258761611018240
//' cmp [rdi], rax
//' setne al
//' ret
//'@if $x64 & $windows
//' mov rax, -4258761611018240
//' cmp [rcx], rax
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x0, [x0]
//' mov x1, 3405643776
//' movk x1, 0xdead, lsl 32
//' movk x1, 0xfff0, lsl 48
//' cmp x0, x1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov x9, 3405643776
//' ldr x8, [x0]
//' movk x9, 57005, lsl 32
//' movk x9, 65520, lsl 48
//' cmp x8, x9
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr x8, [x0]
//' mov x9, 3405643776
//' movk x9, 57005, lsl 32
//' movk x9, 65520, lsl 48
//' cmp x8, x9
//' cset w0, ne
//' ret
bool has_value_option_double(const opt::option<double>& x) {
    return x.has_value();
}

//'[has_value_option_pointer]
//'@if $x64 & $linux
//' mov rax, -9079256848778918938
//' cmp [rdi], rax
//' setne al
//' ret
//'@if $x64 & $windows
//' mov rax, -9079256848778918938
//' cmp [rcx], rax
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x0, [x0]
//' mov x1, 998
//' movk x1, 0x8200, lsl 48
//' cmp x0, x1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldr x8, [x0]
//' mov x9, 998
//' movk x9, 33280, lsl 48
//' cmp x8, x9
//' cset w0, ne
//' ret
bool has_value_option_pointer(const opt::option<void*>& x) {
    return x.has_value();
}

//'[has_value_option_int16_min]
//'@if $x64 & $linux & $clang[19..]
//' xor eax, eax
//' cmp ax, [rdi]
//' setno al
//' ret
//'@if $x64 & $linux & $clang[..19]
//' movzx eax, [rdi]
//' cmp eax, 32768
//' setne al
//' ret
//'@if $x64 & $windows & $clang
//' xor eax, eax
//' cmp ax, [rcx]
//' setno al
//' ret
//'@if $x64 & $linux & $gcc
//' cmp word ptr [rdi], -32768
//' setne al
//' ret
//'@if $x64 & $windows & $gcc
//' cmp word ptr [rcx], -32768
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldrsh w0, [x0]
//' cmn w0, 32768
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldrsh w8, [x0]
//' cmn w8, 8, lsl 12
//' cset w0, ne
//' ret
bool has_value_option_int16_min(const opt::option<int16_t, opt::min>& x) {
    return x.has_value();
}

//'[has_value_option_int32_min]
//'@if $x64 & $linux & $clang[19..]
//' xor eax, eax
//' cmp eax, [rdi]
//' setno al
//' ret
//'@if $x64 & $linux & ($clang[..19] | $gcc)
//' cmp dword ptr [rdi], -2147483648
//' setne al
//' ret
//'@if $x64 & $windows & $clang
//' xor eax, eax
//' cmp eax, [rcx]
//' setno al
//' ret
//'@if $x64 & $windows & $gcc
//' cmp dword ptr [rcx], -2147483648
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr w0, [x0]
//' mov w1, -2147483648
//' cmp w0, w1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldr w8, [x0]
//' mov w9, -2147483648
//' cmp w8, w9
//' cset w0, ne
//' ret
bool has_value_option_int32_min(const opt::option<int32_t, opt::min>& x) {
    return x.has_value();
}

//'[has_value_option_int64_min]
//'@if $x64 & $linux & $clang[19..]
//' xor eax, eax
//' cmp rax, [rdi]
//' setno al
//' ret
//'@if $x64 & $linux & ($clang[..19] | $gcc)
//' mov rax, -9223372036854775808
//' cmp [rdi], rax
//' setne al
//' ret
//'@if $x64 & $windows & $clang
//' xor eax, eax
//' cmp rax, [rcx]
//' setno al
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, -9223372036854775808
//' cmp [rcx], rax
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x0, [x0]
//' mov x1, -9223372036854775808
//' cmp x0, x1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldr x8, [x0]
//' mov x9, -9223372036854775808
//' cmp x8, x9
//' cset w0, ne
//' ret
bool has_value_option_int64_min(const opt::option<int64_t, opt::min>& x) {
    return x.has_value();
}

//'[has_value_option_uint16_max]
//'@if $x64 & $linux
//' cmp word ptr [rdi], -1
//' setne al
//' ret
//'@if $x64 & $windows
//' cmp word ptr [rcx], -1
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldrh w0, [x0]
//' mov w1, 65535
//' cmp w0, w1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldrsh w8, [x0]
//' cmn w8, 1
//' cset w0, ne
//' ret
bool has_value_option_uint16_max(const opt::option<uint16_t, opt::max>& x) {
    return x.has_value();
}

//'[has_value_option_uint32_max]
//'@if $x64 & $linux
//' cmp dword ptr [rdi], -1
//' setne al
//' ret
//'@if $x64 & $windows
//' cmp dword ptr [rcx], -1
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr w0, [x0]
//' cmn w0, 1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldr w8, [x0]
//' cmn w8, 1
//' cset w0, ne
//' ret
bool has_value_option_uint32_max(const opt::option<uint32_t, opt::max>& x) {
    return x.has_value();
}

//'[has_value_option_uint64_max]
//'@if $x64 & $linux
//' cmp qword ptr [rdi], -1
//' setne al
//' ret
//'@if $x64 & $windows
//' cmp qword ptr [rcx], -1
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x0, [x0]
//' cmn x0, 1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldr x8, [x0]
//' cmn x8, 1
//' cset w0, ne
//' ret
bool has_value_option_uint64_max(const opt::option<uint64_t, opt::max>& x) {
    return x.has_value();
}

//'[has_value_option_uint16_niche_234]
//'@if $x64 & $linux & ($clang[19..] | $gcc)
//' cmp word ptr [rdi], 234
//' setne al
//' ret
//'@if $x64 & $linux & $clang[..19]
//' movzx eax, [rdi]
//' cmp eax, 234
//' setne al
//' ret
//'@if $x64 & $windows
//' cmp word ptr [rcx], 234
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldrh w0, [x0]
//' cmp w0, 234
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldrh w8, [x0]
//' cmp w8, 234
//' cset w0, ne
//' ret
bool has_value_option_uint16_niche_234(const opt::option<uint16_t, opt::niche<234>>& x) {
    return x.has_value();
}

//'[has_value_option_int32_niche_neg1]
//'@if $x64 & $linux
//' cmp dword ptr [rdi], -1
//' setne al
//' ret
//'@if $x64 & $windows
//' cmp dword ptr [rcx], -1
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr w0, [x0]
//' cmn w0, 1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldr w8, [x0]
//' cmn w8, 1
//' cset w0, ne
//' ret
bool has_value_option_int32_niche_neg1(const opt::option<int32_t, opt::niche<-1>>& x) {
    return x.has_value();
}

//'[has_value_option_struct1_member]
//'@if $x64 & $linux
//' cmp dword ptr [rdi + 4], -8331776
//' setne al
//' ret
//'@if $x64 & $windows
//' cmp dword ptr [rcx + 4], -8331776
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr w0, [x0, 4]
//' mov w1, 56832
//' movk w1, 0xff80, lsl 16
//' cmp w0, w1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang
//' ldr w8, [x0, 4]
//' add w8, w8, 2034, lsl 12
//' cmn w8, 512
//' cset w0, ne
//' ret
bool has_value_option_struct1_member(const opt::option<Struct1, opt::member<&Struct1::b>>& x) {
    return x.has_value();
}

struct Struct2 {
    uint64_t a;
    double b;
};

//'[has_value_option_struct2_member]
//'@if $x64 & $linux
//' mov rax, -4258761611018240
//' cmp [rdi + 8], rax
//' setne al
//' ret
//'@if $x64 & $windows
//' mov rax, -4258761611018240
//' cmp [rcx + 8], rax
//' setne al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x0, [x0, 8]
//' mov x1, 3405643776
//' movk x1, 0xdead, lsl 32
//' movk x1, 0xfff0, lsl 48
//' cmp x0, x1
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov x9, 3405643776
//' ldr x8, [x0, 8]
//' movk x9, 57005, lsl 32
//' movk x9, 65520, lsl 48
//' cmp x8, x9
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr x8, [x0, 8]
//' mov x9, 3405643776
//' movk x9, 57005, lsl 32
//' movk x9, 65520, lsl 48
//' cmp x8, x9
//' cset w0, ne
//' ret
bool has_value_option_struct2_member(const opt::option<Struct2, opt::member<&Struct2::b>>& x) {
    return x.has_value();
}









//'[swap_option_bool]
//'@if $x64 & $linux & $clang
//' movzx eax, [rdi]
//' movzx ecx, [rsi]
//' mov [rdi], cl
//' mov [rsi], al
//' ret
//'@if $x64 & $linux & $gcc
//' movzx eax, [rdi]
//' movzx edx, [rsi]
//' mov [rdi], dl
//' mov [rsi], al
//' ret
//'@if $x64 & $windows
//' movzx eax, [rcx]
//' movzx r8d, [rdx]
//' mov [rcx], r8b
//' mov [rdx], al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldrb w3, [x1]
//' ldrb w2, [x0]
//' strb w3, [x0]
//' strb w2, [x1]
//' ret
//'@if $arm64 & $linux & $clang
//' ldrb w8, [x1]
//' ldrb w9, [x0]
//' strb w8, [x0]
//' strb w9, [x1]
//' ret
void swap_option_bool(opt::option<bool>& x, opt::option<bool>& y) {
    x.swap(y);
}

//'[swap_option_float]
//'@if $x64 & $linux & $clang
//' mov eax, [rdi]
//' mov ecx, [rsi]
//' mov [rdi], ecx
//' mov [rsi], eax
//' ret
//'@if $x64 & $linux & $gcc
//' mov eax, [rdi]
//' mov edx, [rsi]
//' mov [rdi], edx
//' mov [rsi], eax
//' ret
//'@if $x64 & $windows
//' mov eax, [rcx]
//' mov r8d, [rdx]
//' mov [rcx], r8d
//' mov [rdx], eax
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr w3, [x1]
//' ldr w2, [x0]
//' str w3, [x0]
//' str w2, [x1]
//' ret
//'@if $arm64 & $linux & $clang
//' ldr w8, [x1]
//' ldr w9, [x0]
//' str w8, [x0]
//' str w9, [x1]
//' ret
void swap_option_float(opt::option<float>& x, opt::option<float>& y) {
    x.swap(y);
}

//'[swap_option_double]
//'@if $x64 & $linux & $clang
//' mov rax, [rdi]
//' mov rcx, [rsi]
//' mov [rdi], rcx
//' mov [rsi], rax
//' ret
//'@if $x64 & $linux & $gcc
//' mov rax, [rdi]
//' mov rdx, [rsi]
//' mov [rdi], rdx
//' mov [rsi], rax
//' ret
//'@if $x64 & $windows
//' mov rax, [rcx]
//' mov r8, [rdx]
//' mov [rcx], r8
//' mov [rdx], rax
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x3, [x1]
//' ldr x2, [x0]
//' str x3, [x0]
//' str x2, [x1]
//' ret
//'@if $arm64 & $linux & $clang
//' ldr x8, [x1]
//' ldr x9, [x0]
//' str x8, [x0]
//' str x9, [x1]
//' ret
void swap_option_double(opt::option<double>& x, opt::option<double>& y) {
    x.swap(y);
}

//'[swap_option_uint64_max]
//'@if $x64 & $linux & $clang
//' mov rax, [rdi]
//' mov rcx, [rsi]
//' mov [rdi], rcx
//' mov [rsi], rax
//' ret
//'@if $x64 & $linux & $gcc
//' mov rax, [rdi]
//' mov rdx, [rsi]
//' mov [rdi], rdx
//' mov [rsi], rax
//' ret
//'@if $x64 & $windows
//' mov rax, [rcx]
//' mov r8, [rdx]
//' mov [rcx], r8
//' mov [rdx], rax
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x3, [x1]
//' ldr x2, [x0]
//' str x3, [x0]
//' str x2, [x1]
//' ret
//'@if $arm64 & $linux & $clang
//' ldr x8, [x1]
//' ldr x9, [x0]
//' str x8, [x0]
//' str x9, [x1]
//' ret
void swap_option_uint64_max(opt::option<uint64_t, opt::max>& x, opt::option<uint64_t, opt::max>& y) {
    x.swap(y);
}

//'[swap_option_int64_min]
//'@if $x64 & $linux & $clang
//' mov rax, [rdi]
//' mov rcx, [rsi]
//' mov [rdi], rcx
//' mov [rsi], rax
//' ret
//'@if $x64 & $linux & $gcc
//' mov rax, [rdi]
//' mov rdx, [rsi]
//' mov [rdi], rdx
//' mov [rsi], rax
//' ret
//'@if $x64 & $windows
//' mov rax, [rcx]
//' mov r8, [rdx]
//' mov [rcx], r8
//' mov [rdx], rax
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x3, [x1]
//' ldr x2, [x0]
//' str x3, [x0]
//' str x2, [x1]
//' ret
//'@if $arm64 & $linux & $clang
//' ldr x8, [x1]
//' ldr x9, [x0]
//' str x8, [x0]
//' str x9, [x1]
//' ret
void swap_option_int64_min(opt::option<int64_t, opt::min>& x, opt::option<int64_t, opt::min>& y) {
    x.swap(y);
}

















//'[equal_option_bool]
//'@if $x64 & $linux & $clang[18..]
//' movzx eax, [rsi]
//' cmp al, [rdi]
//' sete al
//' ret
//'@if $x64 & $linux & $clang[..18]
//' movzx eax, [rdi]
//' movzx ecx, [rsi]
//' cmp al, 2
//' jne .L0
//' cmp cl, 2
//' sete al
//' ret
//' .L0:
//' cmp cl, 2
//' setne dl
//' cmp al, cl
//' sete al
//' and al, dl
//' ret
//'@if $x64 & $windows & $clang
//' movzx eax, [rdx]
//' cmp al, [rcx]
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[15..]
//' movzx edx, [rsi]
//' cmp byte ptr [rdi], 2
//' je .L0
//' xor eax, eax
//' cmp dl, 2
//' je .L1
//' movzx eax, [rsi]
//' cmp [rdi], al
//' sete al
//' .L1:
//' ret
//' .L0:
//' cmp dl, 2
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[..15]
//' cmp byte ptr [rdi], 2
//' movzx edx, [rsi]
//' je .L0
//' xor eax, eax
//' cmp dl, 2
//' je .L1
//' movzx eax, [rsi]
//' cmp [rdi], al
//' sete al
//' .L1:
//' ret
//' .L0:
//' cmp dl, 2
//' sete al
//' ret
//'@if $x64 & $windows & $gcc
//' movzx r8d, [rdx]
//' cmp r8b, 2
//' sete al
//' cmp byte ptr [rcx], 2
//' je .L0
//' xor eax, eax
//' cmp r8b, 2
//' je .L0
//' movzx eax, [rdx]
//' cmp [rcx], al
//' sete al
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[12..]
//' ldrb w1, [x1]
//' ldrb w2, [x0]
//' cmp w1, 2
//' cset w0, eq
//' cmp w2, 2
//' beq .L0
//' mov w0, 0
//' cmp w1, 2
//' beq .L0
//' cmp w2, w1
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldrb w1, [x1]
//' ldrb w2, [x0]
//' cmp w1, 2
//' cset w0, eq
//' cmp w2, 2
//' beq .L0
//' cmp w1, 2
//' mov w0, 0
//' beq .L0
//' cmp w2, w1
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' ldrb w8, [x0]
//' ldrb w9, [x1]
//' cmp w9, w8
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldrb w8, [x1]
//' ldrb w9, [x0]
//' cmp w8, 2
//' ccmp w9, w8, 0, ne
//' cset w10, eq
//' cmp w8, 2
//' cset w8, eq
//' cmp w9, 2
//' csel w0, w10, w8, ne
//' ret
bool equal_option_bool(const opt::option<bool>& x, const opt::option<bool>& y) {
    return x == y;
}

//'[equal_option_float]
//'@if $x64 & $linux & ($clang[..19] | $clang[22..])
//' mov ecx, [rdi]
//' cmp ecx, -8331776
//' sete dil
//' mov edx, [rsi]
//' cmp edx, -8331776
//' sete al
//' and al, dil
//' cmp ecx, -8331776
//' je .L0
//' cmp edx, -8331776
//' je .L0
//' movd xmm0, ecx
//' movd xmm1, edx
//' cmpeqss xmm1, xmm0
//' movd eax, xmm1
//' and eax, 1
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[19..22]
//' mov ecx, [rdi]
//' cmp ecx, -8331776
//' sete al
//' mov edx, [rsi]
//' cmp edx, -8331776
//' sete sil
//' mov edi, eax
//' or dil, sil
//' je .L0
//' and al, sil
//' ret
//' .L0:
//' movd xmm0, ecx
//' movd xmm1, edx
//' cmpeqss xmm1, xmm0
//' movd eax, xmm1
//' and eax, 1
//' ret
//'@if $x64 & $windows & $clang
//' mov ecx, [rcx]
//' cmp ecx, -8331776
//' sete r8b
//' mov edx, [rdx]
//' cmp edx, -8331776
//' sete al
//' and al, r8b
//' cmp ecx, -8331776
//' je .L0
//' cmp edx, -8331776
//' je .L0
//' movd xmm0, ecx
//' movd xmm1, edx
//' cmpeqss xmm1, xmm0
//' movd eax, xmm1
//' and eax, 1
//' .L0:
//' ret
//'@if $x64 & $linux & $gcc[15..]
//' mov edx, [rdi]
//' mov ecx, [rsi]
//' cmp edx, -8331776
//' je .L0
//' xor eax, eax
//' cmp ecx, -8331776
//' je .L1
//' vmovd xmm0, edx
//' vmovd xmm1, ecx
//' vucomiss xmm0, xmm1
//' setnp dl
//' cmove eax, edx
//' .L1:
//' ret
//' .L0:
//' cmp ecx, -8331776
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[14..15]
//' mov ecx, [rsi]
//' mov eax, [rdi]
//' cmp ecx, -8331776
//' sete dl
//' cmp eax, -8331776
//' je .L0
//' xor edx, edx
//' cmp ecx, -8331776
//' je .L0
//' vmovd xmm0, eax
//' vmovd xmm1, ecx
//' vucomiss xmm0, xmm1
//' setnp al
//' cmove edx, eax
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[12..14]
//' mov ecx, [rsi]
//' mov eax, [rdi]
//' cmp ecx, -8331776
//' sete dl
//' cmp eax, -8331776
//' je .L0
//' xor edx, edx
//' cmp ecx, -8331776
//' je .L0
//' movd xmm0, eax
//' movd xmm1, ecx
//' ucomiss xmm0, xmm1
//' setnp al
//' cmove edx, eax
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov edx, [rsi]
//' mov eax, [rdi]
//' cmp edx, -8331776
//' sete r8b
//' cmp eax, -8331776
//' je .L0
//' xor r8d, r8d
//' cmp edx, -8331776
//' je .L0
//' movd xmm0, eax
//' movd xmm1, edx
//' ucomiss xmm0, xmm1
//' setnp al
//' cmove r8d, eax
//' .L0:
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, rdx
//' mov edx, [rcx]
//' mov ecx, [rax]
//' cmp ecx, -8331776
//' sete al
//' cmp edx, -8331776
//' je .L0
//' xor eax, eax
//' cmp ecx, -8331776
//' je .L0
//' movd xmm0, edx
//' movd xmm1, ecx
//' ucomiss xmm0, xmm1
//' setnp dl
//' cmove eax, edx
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr w2, [x0]
//' mov w3, 56832
//' ldr w1, [x1]
//' movk w3, 0xff80, lsl 16
//' cmp w1, w2
//' cset w0, eq
//' cmp w2, w3
//' beq .L0
//' mov w0, 0
//' cmp w1, w3
//' beq .L0
//' fmov s31, w2
//' fmov s30, w1
//' fcmp s31, s30
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[12..14]
//' ldr w2, [x0]
//' mov w3, 56832
//' ldr w1, [x1]
//' movk w3, 0xff80, lsl 16
//' cmp w1, w2
//' cset w0, eq
//' cmp w2, w3
//' beq .L0
//' mov w0, 0
//' cmp w1, w3
//' beq .L0
//' fmov s0, w2
//' fmov s1, w1
//' fcmp s0, s1
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr w2, [x0]
//' mov w3, 56832
//' movk w3, 0xff80, lsl 16
//' ldr w1, [x1]
//' cmp w2, w3
//' beq .L0
//' cmp w1, w3
//' mov w0, 0
//' beq .L1
//' fmov s0, w2
//' fmov s1, w1
//' fcmp s0, s1
//' cset w0, eq
//' .L1:
//' ret
//' .L0:
//' cmp w1, w2
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov w8, 56832
//' ldr w9, [x0]
//' ldr w10, [x1]
//' movk w8, 65408, lsl 16
//' cmp w9, w8
//' cset w11, eq
//' cmp w10, w8
//' csel w0, wzr, w11, ne
//' cmp w9, w8
//' b.eq .L0
//' fmov s0, w9
//' fmov s1, w10
//' fcmp s0, s1
//' cset w9, eq
//' cmp w10, w8
//' csel w0, w0, w9, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[16..18]
//' ldr w8, [x0]
//' mov w10, 56832
//' ldr w9, [x1]
//' movk w10, 65408, lsl 16
//' cmp w8, w10
//' cset w11, eq
//' cmp w9, w10
//' csel w0, wzr, w11, ne
//' cmp w8, w10
//' b.eq .L0
//' fmov s0, w8
//' fmov s1, w9
//' fcmp s0, s1
//' cset w8, eq
//' cmp w9, w10
//' csel w0, w0, w8, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' ldr w8, [x1]
//' mov w9, 56832
//' ldr w10, [x0]
//' movk w9, 65408, lsl 16
//' cmp w8, w9
//' cset w11, eq
//' cmp w10, w9
//' cset w12, eq
//' and w0, w12, w11
//' b.eq .L0
//' fmov s0, w10
//' fmov s1, w8
//' fcmp s0, s1
//' cset w10, eq
//' cmp w8, w9
//' csel w0, w0, w10, eq
//' .L0:
//' ret
bool equal_option_float(const opt::option<float>& x, const opt::option<float>& y) {
    return x == y;
}

//'[equal_option_double]
//'@if $x64 & $linux & ($clang[..19] | $clang[22..])
//' mov rcx, [rdi]
//' mov rdi, -4258761611018240
//' cmp rcx, rdi
//' sete r8b
//' mov rdx, [rsi]
//' cmp rdx, rdi
//' sete al
//' and al, r8b
//' cmp rcx, rdi
//' je .L0
//' cmp rdx, rdi
//' je .L0
//' movq xmm0, rcx
//' movq xmm1, rdx
//' cmpeqsd xmm1, xmm0
//' movq rax, xmm1
//' and eax, 1
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[19..22]
//' mov rcx, [rdi]
//' mov rdi, -4258761611018240
//' cmp rcx, rdi
//' sete al
//' mov rdx, [rsi]
//' cmp rdx, rdi
//' sete sil
//' mov edi, eax
//' or dil, sil
//' je .L0
//' and al, sil
//' ret
//' .L0:
//' movq xmm0, rcx
//' movq xmm1, rdx
//' cmpeqsd xmm1, xmm0
//' movq rax, xmm1
//' and eax, 1
//' ret
//'@if $x64 & $windows & $clang
//' mov rcx, [rcx]
//' mov r8, -4258761611018240
//' cmp rcx, r8
//' sete r9b
//' mov rdx, [rdx]
//' cmp rdx, r8
//' sete al
//' and al, r9b
//' cmp rcx, r8
//' je .L0
//' cmp rdx, r8
//' je .L0
//' movq xmm0, rcx
//' movq xmm1, rdx
//' cmpeqsd xmm1, xmm0
//' movq rax, xmm1
//' and eax, 1
//' .L0:
//' ret
//'@if $x64 & $linux & $gcc[15..]
//' mov rcx, -4258761611018240
//' mov rdx, [rdi]
//' mov rsi, [rsi]
//' cmp rdx, rcx
//' je .L0
//' xor eax, eax
//' cmp rsi, rcx
//' je .L1
//' vmovq xmm0, rdx
//' vmovq xmm1, rsi
//' vucomisd xmm0, xmm1
//' setnp dl
//' cmove eax, edx
//' .L1:
//' ret
//' .L0:
//' cmp rsi, rdx
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[14..15]
//' mov rcx, -4258761611018240
//' mov rax, [rdi]
//' mov rsi, [rsi]
//' cmp rsi, rax
//' sete dl
//' cmp rax, rcx
//' je .L0
//' xor edx, edx
//' cmp rsi, rcx
//' je .L0
//' vmovq xmm0, rax
//' vmovq xmm1, rsi
//' vucomisd xmm0, xmm1
//' setnp al
//' cmove edx, eax
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[12..14]
//' mov rcx, -4258761611018240
//' mov rax, [rdi]
//' mov rsi, [rsi]
//' cmp rsi, rax
//' sete dl
//' cmp rax, rcx
//' je .L0
//' xor edx, edx
//' cmp rsi, rcx
//' je .L0
//' movq xmm0, rax
//' movq xmm1, rsi
//' ucomisd xmm0, xmm1
//' setnp al
//' cmove edx, eax
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov rdx, -4258761611018240
//' mov rax, [rdi]
//' mov rcx, [rsi]
//' cmp rcx, rax
//' sete r8b
//' cmp rax, rdx
//' je .L0
//' xor r8d, r8d
//' cmp rcx, rdx
//' je .L0
//' movq xmm0, rax
//' movq xmm1, rcx
//' ucomisd xmm0, xmm1
//' setnp al
//' cmove r8d, eax
//' .L0:
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, rdx
//' mov rdx, [rcx]
//' mov rcx, -4258761611018240
//' mov r8, [rax]
//' cmp r8, rdx
//' sete al
//' cmp rdx, rcx
//' je .L0
//' xor eax, eax
//' cmp r8, rcx
//' je .L0
//' movq xmm0, rdx
//' movq xmm1, r8
//' ucomisd xmm0, xmm1
//' setnp dl
//' cmove eax, edx
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr x2, [x0]
//' mov x3, 3405643776
//' ldr x1, [x1]
//' movk x3, 0xdead, lsl 32
//' movk x3, 0xfff0, lsl 48
//' cmp x1, x2
//' cset w0, eq
//' cmp x2, x3
//' beq .L0
//' mov w0, 0
//' cmp x1, x3
//' beq .L0
//' fmov d31, x2
//' fmov d30, x1
//' fcmp d31, d30
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[12..14]
//' ldr x2, [x0]
//' mov x3, 3405643776
//' ldr x1, [x1]
//' movk x3, 0xdead, lsl 32
//' movk x3, 0xfff0, lsl 48
//' cmp x1, x2
//' cset w0, eq
//' cmp x2, x3
//' beq .L0
//' mov w0, 0
//' cmp x1, x3
//' beq .L0
//' fmov d0, x2
//' fmov d1, x1
//' fcmp d0, d1
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr x2, [x0]
//' mov x3, 3405643776
//' movk x3, 0xdead, lsl 32
//' movk x3, 0xfff0, lsl 48
//' cmp x2, x3
//' ldr x1, [x1]
//' beq .L0
//' cmp x1, x3
//' mov w0, 0
//' beq .L1
//' fmov d0, x2
//' fmov d1, x1
//' fcmp d0, d1
//' cset w0, eq
//' .L1:
//' ret
//' .L0:
//' cmp x1, x2
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov x8, 3405643776
//' ldr x9, [x0]
//' ldr x10, [x1]
//' movk x8, 57005, lsl 32
//' movk x8, 65520, lsl 48
//' cmp x9, x8
//' cset w11, eq
//' cmp x10, x8
//' csel w0, wzr, w11, ne
//' cmp x9, x8
//' b.eq .L0
//' fmov d0, x9
//' fmov d1, x10
//' fcmp d0, d1
//' cset w9, eq
//' cmp x10, x8
//' csel w0, w0, w9, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[16..18]
//' ldr x8, [x0]
//' mov x10, 3405643776
//' ldr x9, [x1]
//' movk x10, 57005, lsl 32
//' movk x10, 65520, lsl 48
//' cmp x8, x10
//' cset w11, eq
//' cmp x9, x10
//' csel w0, wzr, w11, ne
//' cmp x8, x10
//' b.eq .L0
//' fmov d0, x8
//' fmov d1, x9
//' fcmp d0, d1
//' cset w8, eq
//' cmp x9, x10
//' csel w0, w0, w8, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' ldr x8, [x1]
//' mov x9, 3405643776
//' ldr x10, [x0]
//' movk x9, 57005, lsl 32
//' movk x9, 65520, lsl 48
//' cmp x8, x9
//' cset w11, eq
//' cmp x10, x9
//' cset w12, eq
//' and w0, w12, w11
//' b.eq .L0
//' fmov d0, x10
//' fmov d1, x8
//' fcmp d0, d1
//' cset w10, eq
//' cmp x8, x9
//' csel w0, w0, w10, eq
//' .L0:
//' ret
bool equal_option_double(const opt::option<double>& x, const opt::option<double>& y) {
    return x == y;
}

//'[equal_option_pointer]
//'@if $x64 & $linux & $clang[20..]
//' mov rax, [rsi]
//' cmp rax, [rdi]
//' sete al
//' ret
//'@if $x64 & $linux & $clang[19..20]
//' mov rcx, [rdi]
//' mov rdi, -9079256848778918938
//' cmp rcx, rdi
//' sete al
//' mov rdx, [rsi]
//' cmp rdx, rdi
//' sete sil
//' mov edi, eax
//' or dil, sil
//' je .L0
//' and al, sil
//' ret
//' .L0:
//' cmp rcx, rdx
//' sete al
//' ret
//'@if $x64 & $linux & $clang[..19]
//' mov rcx, [rdi]
//' mov rdi, -9079256848778918938
//' cmp rcx, rdi
//' sete r8b
//' mov rdx, [rsi]
//' cmp rdx, rdi
//' sete al
//' and al, r8b
//' cmp rcx, rdi
//' je .L0
//' cmp rdx, rdi
//' je .L0
//' cmp rcx, rdx
//' sete al
//' .L0:
//' ret
//'@if $x64 & $windows & $clang
//' mov rax, [rdx]
//' cmp rax, [rcx]
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[12..]
//' mov rdx, -9079256848778918938
//' mov rax, [rdi]
//' mov rsi, [rsi]
//' cmp rsi, rax
//' sete cl
//' cmp rax, rdx
//' je .L0
//' xor ecx, ecx
//' cmp rsi, rdx
//' je .L0
//' cmp rax, rsi
//' sete cl
//' .L0:
//' mov eax, ecx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov rdx, -9079256848778918938
//' mov rax, [rdi]
//' mov rcx, [rsi]
//' cmp rcx, rax
//' sete r8b
//' cmp rax, rdx
//' je .L0
//' xor r8d, r8d
//' cmp rcx, rdx
//' je .L0
//' cmp rax, rcx
//' sete r8b
//' .L0:
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, [rcx]
//' mov r8, [rdx]
//' mov rdx, -9079256848778918938
//' cmp r8, rax
//' sete cl
//' cmp rax, rdx
//' je .L0
//' xor ecx, ecx
//' cmp r8, rdx
//' je .L0
//' cmp rax, r8
//' sete cl
//' .L0:
//' mov eax, ecx
//' ret
//'@if $arm64 & $linux & $gcc[12..]
//' ldr x2, [x0]
//' mov x3, 998
//' ldr x1, [x1]
//' movk x3, 0x8200, lsl 48
//' cmp x1, x2
//' cset w0, eq
//' cmp x2, x3
//' beq .L0
//' mov w0, 0
//' cmp x1, x3
//' beq .L0
//' cmp x2, x1
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr x2, [x0]
//' mov x3, 998
//' movk x3, 0x8200, lsl 48
//' cmp x2, x3
//' ldr x1, [x1]
//' beq .L0
//' cmp x1, x3
//' mov w0, 0
//' beq .L1
//' cmp x2, x1
//' cset w0, eq
//' .L1:
//' ret
//' .L0:
//' cmp x1, x2
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[20..]
//' ldr x8, [x0]
//' ldr x9, [x1]
//' cmp x9, x8
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..20]
//' mov x8, 998
//' ldr x9, [x0]
//' ldr x10, [x1]
//' movk x8, 33280, lsl 48
//' cmp x9, x8
//' cset w11, eq
//' cmp x10, x8
//' csel w0, wzr, w11, ne
//' cmp x9, x8
//' b.eq .L0
//' cmp x9, x10
//' cset w9, eq
//' cmp x10, x8
//' csel w0, w0, w9, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[16..18]
//' ldr x8, [x0]
//' mov x10, 998
//' ldr x9, [x1]
//' movk x10, 33280, lsl 48
//' cmp x8, x10
//' cset w11, eq
//' cmp x9, x10
//' csel w0, wzr, w11, ne
//' cmp x8, x10
//' b.eq .L0
//' cmp x8, x9
//' cset w8, eq
//' cmp x9, x10
//' csel w0, w0, w8, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' ldr x8, [x1]
//' mov x9, 998
//' ldr x10, [x0]
//' movk x9, 33280, lsl 48
//' cmp x8, x9
//' cset w11, eq
//' cmp x10, x9
//' cset w12, eq
//' and w0, w12, w11
//' b.eq .L0
//' cmp x10, x8
//' cset w10, eq
//' cmp x8, x9
//' csel w0, w0, w10, eq
//' .L0:
//' ret
bool equal_option_pointer(const opt::option<void*>& x, const opt::option<void*>& y) {
    return x == y;
}

//'[equal_option_int32_min]
//'@if $x64 & $linux & $clang[20..]
//' cmp esi, [rdi]
//' sete al
//' ret
//'@if $x64 & $linux & $clang[18..20]
//' cmp [rdi], esi
//' sete al
//' ret
//'@if $x64 & $linux & $clang[16..18]
//' mov eax, [rdi]
//' cmp eax, -2147483648
//' jne .L0
//' cmp esi, -2147483648
//' sete al
//' ret
//' .L0:
//' cmp esi, -2147483648
//' setne cl
//' cmp eax, esi
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov eax, [rdi]
//' mov ecx, [rsp + 8]
//' cmp eax, -2147483648
//' jne .L0
//' cmp ecx, -2147483648
//' sete al
//' ret
//' .L0:
//' cmp ecx, -2147483648
//' setne dl
//' cmp eax, ecx
//' sete al
//' and al, dl
//' ret
//'@if $x64 & $windows & $clang
//' cmp edx, [rcx]
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov eax, [rdi]
//' cmp eax, -2147483648
//' je .L0
//' cmp eax, esi
//' sete al
//' cmp esi, -2147483648
//' setne dl
//' and eax, edx
//' ret
//' .L0:
//' cmp esi, -2147483648
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[12..14]
//' mov eax, [rdi]
//' cmp esi, -2147483648
//' sete dl
//' cmp eax, -2147483648
//' je .L0
//' xor edx, edx
//' cmp esi, -2147483648
//' je .L0
//' cmp eax, esi
//' sete dl
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov eax, [rdi]
//' cmp esi, -2147483648
//' sete r8b
//' cmp eax, -2147483648
//' je .L0
//' xor r8d, r8d
//' cmp esi, -2147483648
//' je .L0
//' cmp eax, esi
//' sete r8b
//' .L0:
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, [rcx]
//' cmp eax, -2147483648
//' je .L0
//' cmp eax, edx
//' sete al
//' cmp edx, -2147483648
//' setne dl
//' and eax, edx
//' ret
//' .L0:
//' cmp edx, -2147483648
//' sete al
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr w0, [x0]
//' mov w2, -2147483648
//' cmp w0, w2
//' beq .L0
//' cmp w0, w1
//' ccmp w1, w2, 4, eq
//' cset w0, ne
//' ret
//' .L0:
//' cmp w1, w0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[12..14]
//' ldr w2, [x0]
//' mov w3, -2147483648
//' cmp w1, w2
//' cset w0, eq
//' cmp w2, w3
//' beq .L0
//' mov w0, 0
//' cmp w1, w3
//' beq .L0
//' cmp w2, w1
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr w2, [x0]
//' mov w0, -2147483648
//' cmp w2, w0
//' beq .L0
//' cmp w1, w0
//' mov w0, 0
//' beq .L1
//' cmp w2, w1
//' cset w0, eq
//' .L1:
//' ret
//' .L0:
//' cmp w1, w2
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' ldr w8, [x0]
//' cmp w8, w1
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr w8, [x0]
//' mov w9, -2147483648
//' cmp w1, w9
//' ccmp w8, w1, 0, ne
//' cset w10, eq
//' cmp w1, w9
//' cset w11, eq
//' cmp w8, w9
//' csel w0, w10, w11, ne
//' ret
bool equal_option_int32_min(const opt::option<int32_t, opt::min>& x, const opt::option<int32_t, opt::min> y) {
    return x == y;
}

//'[equal_option_int64_min]
//'@if $x64 & $linux & $clang[20..]
//' cmp rsi, [rdi]
//' sete al
//' ret
//'@if $x64 & $linux & $clang[18..20]
//' cmp [rdi], rsi
//' sete al
//' ret
//'@if $x64 & $linux & $clang[16..18]
//' mov rax, -9223372036854775808
//' mov rcx, [rdi]
//' cmp rcx, rax
//' jne .L0
//' cmp rsi, rax
//' sete al
//' ret
//' .L0:
//' cmp rsi, rax
//' setne dl
//' cmp rcx, rsi
//' sete al
//' and al, dl
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rax, -9223372036854775808
//' mov rcx, [rdi]
//' mov rdx, [rsp + 8]
//' cmp rcx, rax
//' jne .L0
//' cmp rdx, rax
//' sete al
//' ret
//' .L0:
//' cmp rdx, rax
//' setne sil
//' cmp rcx, rdx
//' sete al
//' and al, sil
//' ret
//'@if $x64 & $windows & $clang
//' cmp rdx, [rcx]
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov rdx, -9223372036854775808
//' mov rax, [rdi]
//' cmp rax, rdx
//' je .L0
//' cmp rax, rsi
//' sete al
//' cmp rsi, rdx
//' setne dl
//' and eax, edx
//' ret
//' .L0:
//' cmp rsi, rax
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[12..14]
//' mov rdx, -9223372036854775808
//' mov rax, [rdi]
//' cmp rsi, rax
//' sete cl
//' cmp rax, rdx
//' je .L0
//' xor ecx, ecx
//' cmp rsi, rdx
//' je .L0
//' cmp rax, rsi
//' sete cl
//' .L0:
//' mov eax, ecx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov rdx, -9223372036854775808
//' mov rax, [rdi]
//' cmp rsi, rax
//' sete r8b
//' cmp rax, rdx
//' je .L0
//' xor r8d, r8d
//' cmp rsi, rdx
//' je .L0
//' cmp rax, rsi
//' sete r8b
//' .L0:
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, rcx
//' mov rcx, rdx
//' mov rdx, -9223372036854775808
//' mov rax, [rax]
//' cmp rax, rdx
//' je .L0
//' cmp rax, rcx
//' sete al
//' cmp rcx, rdx
//' setne dl
//' and eax, edx
//' ret
//' .L0:
//' cmp rcx, rax
//' sete al
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr x0, [x0]
//' mov x2, -9223372036854775808
//' cmp x0, x2
//' beq .L0
//' cmp x0, x1
//' ccmp x1, x2, 4, eq
//' cset w0, ne
//' ret
//' .L0:
//' cmp x1, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[12..14]
//' ldr x2, [x0]
//' mov x3, -9223372036854775808
//' cmp x1, x2
//' cset w0, eq
//' cmp x2, x3
//' beq .L0
//' mov w0, 0
//' cmp x1, x3
//' beq .L0
//' cmp x2, x1
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr x2, [x0]
//' mov x0, -9223372036854775808
//' cmp x2, x0
//' beq .L0
//' cmp x1, x0
//' mov w0, 0
//' beq .L1
//' cmp x2, x1
//' cset w0, eq
//' .L1:
//' ret
//' .L0:
//' cmp x1, x2
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[20..]
//' ldr x8, [x0]
//' cmp x1, x8
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..20]
//' ldr x8, [x0]
//' cmp x8, x1
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr x8, [x0]
//' mov x9, -9223372036854775808
//' cmp x1, x9
//' ccmp x8, x1, 0, ne
//' cset w10, eq
//' cmp x1, x9
//' cset w11, eq
//' cmp x8, x9
//' csel w0, w10, w11, ne
//' ret
bool equal_option_int64_min(const opt::option<int64_t, opt::min>& x, const opt::option<int64_t, opt::min> y) {
    return x == y;
}

//'[equal_with_t_option_bool]
//'@if $x64 & $linux & $clang
//' movzx eax, [rdi]
//' cmp al, 2
//' setne cl
//' cmp al, [rsi]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' movzx eax, [rcx]
//' cmp al, 2
//' setne cl
//' cmp al, [rdx]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc
//' xor eax, eax
//' cmp byte ptr [rdi], 2
//' je .L0
//' movzx eax, [rsi]
//' cmp [rdi], al
//' sete al
//' .L0:
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' cmp byte ptr [rcx], 2
//' je .L0
//' movzx eax, [rdx]
//' cmp [rcx], al
//' sete al
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc
//' ldrb w0, [x0]
//' cmp w0, 2
//' beq .L0
//' ldrb w1, [x1]
//' cmp w0, w1
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & ($clang[..19] | $clang[23..])
//' ldrb w8, [x0]
//' ldrb w9, [x1]
//' cmp w8, 2
//' ccmp w8, w9, 0, ne
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[19..23]
//' ldrb w8, [x0]
//' ldrb w9, [x1]
//' and w8, w8, 0xff
//' and w9, w9, 0xff
//' cmp w8, 2
//' ccmp w8, w9, 0, ne
//' cset w0, eq
//' ret
bool equal_with_t_option_bool(const opt::option<bool>& x, const bool& y) {
    return x == y;
}


//'[equal_with_t_option_float]
//'@if $x64 & $linux & $clang[19..]
//' mov eax, [rdi]
//' cmp eax, -8331776
//' setne cl
//' movd xmm0, eax
//' movss xmm1, [rsi]
//' ucomiss xmm1, xmm0
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $linux & $clang[..19]
//' mov eax, [rdi]
//' cmp eax, -8331776
//' setne cl
//' movd xmm0, eax
//' ucomiss xmm0, [rsi]
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov eax, [rcx]
//' cmp eax, -8331776
//' setne cl
//' movd xmm0, eax
//' movss xmm1, [rdx]
//' ucomiss xmm1, xmm0
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc[15..]
//' mov edx, [rdi]
//' xor eax, eax
//' cmp edx, -8331776
//' je .L0
//' vmovd xmm0, edx
//' vucomiss xmm0, [rsi]
//' setnp dl
//' cmove eax, edx
//' .L0:
//' ret
//'@if $x64 & $linux & $gcc[14..15]
//' mov eax, [rdi]
//' xor edx, edx
//' cmp eax, -8331776
//' je .L0
//' vmovd xmm0, eax
//' vucomiss xmm0, [rsi]
//' setnp al
//' cmove edx, eax
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[12..14]
//' mov eax, [rdi]
//' xor edx, edx
//' cmp eax, -8331776
//' je .L0
//' movd xmm0, eax
//' ucomiss xmm0, [rsi]
//' setnp al
//' cmove edx, eax
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov eax, [rdi]
//' xor r8d, r8d
//' cmp eax, -8331776
//' je .L0
//' movd xmm0, eax
//' ucomiss xmm0, [rsi]
//' setnp al
//' cmove r8d, eax
//' .L0:
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' mov r8, rdx
//' mov edx, [rcx]
//' cmp edx, -8331776
//' je .L0
//' movd xmm0, edx
//' ucomiss xmm0, [r8]
//' setnp dl
//' cmove eax, edx
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr w0, [x0]
//' mov w2, 56832
//' movk w2, 0xff80, lsl 16
//' cmp w0, w2
//' beq .L0
//' ldr s31, [x1]
//' fmov s30, w0
//' fcmp s31, s30
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $gcc[..14]
//' ldr w0, [x0]
//' mov w2, 56832
//' movk w2, 0xff80, lsl 16
//' cmp w0, w2
//' beq .L0
//' ldr s0, [x1]
//' fmov s1, w0
//' fcmp s0, s1
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' ldr w8, [x0]
//' ldr s0, [x1]
//' mov w9, 56832
//' movk w9, 65408, lsl 16
//' fmov s1, w8
//' fcmp s0, s1
//' ccmp w8, w9, 4, eq
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr w8, [x0]
//' mov w9, 56832
//' ldr s1, [x1]
//' movk w9, 65408, lsl 16
//' fmov s0, w8
//' fcmp s1, s0
//' ccmp w8, w9, 4, eq
//' cset w0, ne
//' ret
bool equal_with_t_option_float(const opt::option<float>& x, const float& y) {
    return x == y;
}

//'[equal_with_t_option_double]
//'@if $x64 & $linux & $clang[19..]
//' mov rax, [rdi]
//' mov rcx, -4258761611018240
//' cmp rax, rcx
//' setne cl
//' movq xmm0, rax
//' movsd xmm1, [rsi]
//' ucomisd xmm1, xmm0
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $linux & $clang[..19]
//' mov rax, [rdi]
//' mov rcx, -4258761611018240
//' cmp rax, rcx
//' setne cl
//' movq xmm0, rax
//' ucomisd xmm0, [rsi]
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov rax, [rcx]
//' mov rcx, -4258761611018240
//' cmp rax, rcx
//' setne cl
//' movq xmm0, rax
//' movsd xmm1, [rdx]
//' ucomisd xmm1, xmm0
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc[15..]
//' mov rcx, -4258761611018240
//' mov rdx, [rdi]
//' xor eax, eax
//' cmp rdx, rcx
//' je .L0
//' vmovq xmm0, rdx
//' vucomisd xmm0, [rsi]
//' setnp dl
//' cmove eax, edx
//' .L0:
//' ret
//'@if $x64 & $linux & $gcc[14..15]
//' mov rcx, -4258761611018240
//' mov rax, [rdi]
//' xor edx, edx
//' cmp rax, rcx
//' je .L0
//' vmovq xmm0, rax
//' vucomisd xmm0, [rsi]
//' setnp al
//' cmove edx, eax
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[12..14]
//' mov rcx, -4258761611018240
//' mov rax, [rdi]
//' xor edx, edx
//' cmp rax, rcx
//' je .L0
//' movq xmm0, rax
//' ucomisd xmm0, [rsi]
//' setnp al
//' cmove edx, eax
//' .L0:
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov rdx, -4258761611018240
//' mov rax, [rdi]
//' xor r8d, r8d
//' cmp rax, rdx
//' je .L0
//' movq xmm0, rax
//' ucomisd xmm0, [rsi]
//' setnp al
//' cmove r8d, eax
//' .L0:
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' mov r8, rdx
//' mov rdx, [rcx]
//' mov rcx, -4258761611018240
//' cmp rdx, rcx
//' je .L0
//' movq xmm0, rdx
//' ucomisd xmm0, [r8]
//' setnp dl
//' cmove eax, edx
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr x0, [x0]
//' mov x2, 3405643776
//' movk x2, 0xdead, lsl 32
//' movk x2, 0xfff0, lsl 48
//' cmp x0, x2
//' beq .L0
//' ldr d31, [x1]
//' fmov d30, x0
//' fcmp d31, d30
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $gcc[..14]
//' ldr x0, [x0]
//' mov x2, 3405643776
//' movk x2, 0xdead, lsl 32
//' movk x2, 0xfff0, lsl 48
//' cmp x0, x2
//' beq .L0
//' ldr d0, [x1]
//' fmov d1, x0
//' fcmp d0, d1
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' ldr x8, [x0]
//' ldr d0, [x1]
//' mov x9, 3405643776
//' movk x9, 57005, lsl 32
//' fmov d1, x8
//' movk x9, 65520, lsl 48
//' fcmp d0, d1
//' ccmp x8, x9, 4, eq
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr x8, [x0]
//' mov x9, 3405643776
//' ldr d1, [x1]
//' movk x9, 57005, lsl 32
//' movk x9, 65520, lsl 48
//' fmov d0, x8
//' fcmp d1, d0
//' ccmp x8, x9, 4, eq
//' cset w0, ne
//' ret
bool equal_with_t_option_double(const opt::option<double>& x, const double& y) {
    return x == y;
}

//'[equal_with_t_option_int32_min]
//'@if $x64 & $linux & $clang[19..]
//' mov eax, [rdi]
//' mov ecx, eax
//' neg ecx
//' setno cl
//' cmp eax, [rsi]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $clang[..19]
//' mov eax, [rdi]
//' cmp eax, -2147483648
//' setne cl
//' cmp eax, [rsi]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov eax, [rcx]
//' mov ecx, eax
//' neg ecx
//' setno cl
//' cmp eax, [rdx]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc
//' mov edx, [rdi]
//' xor eax, eax
//' cmp edx, -2147483648
//' je .L0
//' cmp [rsi], edx
//' sete al
//' .L0:
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' mov r8, rdx
//' mov edx, [rcx]
//' cmp edx, -2147483648
//' je .L0
//' cmp [r8], edx
//' sete al
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr w0, [x0]
//' mov w2, -2147483648
//' cmp w0, w2
//' beq .L0
//' ldr w1, [x1]
//' cmp w1, w0
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' ldr w9, [x0]
//' mov w8, -2147483648
//' ldr w10, [x1]
//' cmp w9, w8
//' ccmp w9, w10, 0, ne
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr w8, [x0]
//' mov w10, -2147483648
//' ldr w9, [x1]
//' cmp w8, w10
//' ccmp w8, w9, 0, ne
//' cset w0, eq
//' ret
bool equal_with_t_option_int32_min(const opt::option<int32_t, opt::min>& x, const int32_t& y) {
    return x == y;
}

//'[equal_with_t_option_int64_min]
//'@if $x64 & $linux & $clang[19..]
//' mov rax, [rdi]
//' mov rcx, rax
//' neg rcx
//' setno cl
//' cmp rax, [rsi]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $clang[..19]
//' mov rax, [rdi]
//' mov rcx, -9223372036854775808
//' cmp rax, rcx
//' setne cl
//' cmp rax, [rsi]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov rax, [rcx]
//' mov rcx, rax
//' neg rcx
//' setno cl
//' cmp rax, [rdx]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc
//' mov rcx, -9223372036854775808
//' mov rdx, [rdi]
//' xor eax, eax
//' cmp rdx, rcx
//' je .L0
//' cmp [rsi], rdx
//' sete al
//' .L0:
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' mov r8, rdx
//' mov rdx, [rcx]
//' mov rcx, -9223372036854775808
//' cmp rdx, rcx
//' je .L0
//' cmp [r8], rdx
//' sete al
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x0, [x0]
//' mov x2, -9223372036854775808
//' cmp x0, x2
//' beq .L0
//' ldr x1, [x1]
//' cmp x1, x0
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' ldr x9, [x0]
//' mov x8, -9223372036854775808
//' ldr x10, [x1]
//' cmp x9, x8
//' ccmp x9, x10, 0, ne
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr x8, [x0]
//' mov x10, -9223372036854775808
//' ldr x9, [x1]
//' cmp x8, x10
//' ccmp x8, x9, 0, ne
//' cset w0, eq
//' ret
bool equal_with_t_option_int64_min(const opt::option<int64_t, opt::min>& x, const int64_t& y) {
    return x == y;
}

//'[equal_with_t_option_uint32_max]
//'@if $x64 & $linux & $clang
//' mov eax, [rdi]
//' cmp eax, -1
//' setne cl
//' cmp eax, [rsi]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov eax, [rcx]
//' cmp eax, -1
//' setne cl
//' cmp eax, [rdx]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc
//' mov edx, [rdi]
//' xor eax, eax
//' cmp edx, -1
//' je .L0
//' cmp [rsi], edx
//' sete al
//' .L0:
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' mov r8, rdx
//' mov edx, [rcx]
//' cmp edx, -1
//' je .L0
//' cmp [r8], edx
//' sete al
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr w0, [x0]
//' cmn w0, 1
//' beq .L0
//' ldr w1, [x1]
//' cmp w1, w0
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang
//' ldr w8, [x0]
//' ldr w9, [x1]
//' cmn w8, 1
//' ccmp w8, w9, 0, ne
//' cset w0, eq
//' ret
bool equal_with_t_option_uint32_max(const opt::option<uint32_t, opt::max>& x, const uint32_t& y) {
    return x == y;
}

//'[equal_with_t_option_uint64_max]
//'@if $x64 & $linux & $clang
//' mov rax, [rdi]
//' cmp rax, -1
//' setne cl
//' cmp rax, [rsi]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov rax, [rcx]
//' cmp rax, -1
//' setne cl
//' cmp rax, [rdx]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc
//' mov rdx, [rdi]
//' xor eax, eax
//' cmp rdx, -1
//' je .L0
//' cmp [rsi], rdx
//' sete al
//' .L0:
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' mov r8, rdx
//' mov rdx, [rcx]
//' cmp rdx, -1
//' je .L0
//' cmp [r8], rdx
//' sete al
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x0, [x0]
//' cmn x0, 1
//' beq .L0
//' ldr x1, [x1]
//' cmp x1, x0
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 0
//' ret
//'@if $arm64 & $linux & $clang
//' ldr x8, [x0]
//' ldr x9, [x1]
//' cmn x8, 1
//' ccmp x8, x9, 0, ne
//' cset w0, eq
//' ret
bool equal_with_t_option_uint64_max(const opt::option<uint64_t, opt::max>& x, const uint64_t& y) {
    return x == y;
}

//'[equal_option_option_bool_with_option_bool]
//'@if $x64 & $linux & $clang[18..]
//' movzx eax, [rdi]
//' movzx ecx, [rsi]
//' cmp al, 3
//' jne .L0
//' cmp cl, 2
//' sete al
//' ret
//' .L0:
//' cmp cl, 2
//' setne dl
//' cmp al, cl
//' sete al
//' and al, dl
//' ret
//'@if $x64 & $linux & $clang[..18]
//' movzx ecx, [rdi]
//' cmp cl, 3
//' sete dil
//' movzx edx, [rsi]
//' cmp dl, 2
//' sete al
//' and al, dil
//' cmp cl, 3
//' je .L0
//' cmp dl, 2
//' je .L0
//' cmp cl, 2
//' setne sil
//' cmp cl, dl
//' sete al
//' and al, sil
//' .L0:
//' ret
//'@if $x64 & $windows & $clang
//' movzx eax, [rcx]
//' movzx ecx, [rdx]
//' cmp al, 3
//' jne .L0
//' cmp cl, 2
//' sete al
//' ret
//' .L0:
//' cmp cl, 2
//' setne dl
//' cmp al, cl
//' sete al
//' and al, dl
//' ret
//'@if $x64 & $linux & $gcc
//' movzx edx, [rdi]
//' movzx ecx, [rsi]
//' cmp dl, 3
//' je .L0
//' cmp dl, 2
//' setne al
//' cmp cl, 2
//' setne cl
//' and al, cl
//' jne .L1
//' ret
//' .L1:
//' cmp dl, [rsi]
//' sete al
//' ret
//' .L0:
//' cmp cl, 2
//' sete al
//' ret
//'@if $x64 & $windows & $gcc
//' mov r8, rdx
//' movzx edx, [rcx]
//' movzx ecx, [r8]
//' cmp cl, 2
//' sete al
//' cmp dl, 3
//' je .L0
//' cmp dl, 2
//' setne al
//' cmp cl, 2
//' setne cl
//' and al, cl
//' jne .L1
//' .L0:
//' ret
//' .L1:
//' cmp dl, [r8]
//' sete al
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldrb w1, [x1]
//' ldrb w2, [x0]
//' cmp w1, 2
//' cset w0, eq
//' cmp w2, 3
//' beq .L0
//' cmp w2, 2
//' ccmp w1, 2, 4, ne
//' cset w0, ne
//' bne .L1
//' .L0:
//' ret
//' .L1:
//' cmp w2, w1
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[13..14]
//' ldrb w4, [x1]
//' ldrb w2, [x0]
//' cmp w4, 2
//' cset w0, eq
//' cmp w2, 3
//' beq .L0
//' cmp w2, 2
//' cset w3, ne
//' cmp w4, 2
//' cset w1, ne
//' and w0, w3, w1
//' tst w3, w1
//' bne .L1
//' .L0:
//' ret
//' .L1:
//' cmp w2, w4
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[..13]
//' ldrb w3, [x1]
//' ldrb w2, [x0]
//' cmp w3, 2
//' cset w0, eq
//' cmp w2, 3
//' beq .L0
//' cmp w2, 2
//' cset w0, ne
//' cmp w3, 2
//' cset w1, ne
//' ands w0, w0, w1
//' bne .L1
//' .L0:
//' ret
//' .L1:
//' cmp w2, w3
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' ldrb w8, [x1]
//' ldrb w9, [x0]
//' cmp w8, 2
//' ccmp w9, w8, 0, ne
//' cset w10, eq
//' cmp w8, 2
//' cset w8, eq
//' cmp w9, 3
//' csel w0, w10, w8, ne
//' ret
//'@if $arm64 & $linux & $clang[16..18]
//' ldrb w8, [x0]
//' ldrb w9, [x1]
//' cmp w8, 3
//' cset w10, eq
//' cmp w9, 2
//' csel w0, wzr, w10, ne
//' cmp w8, 3
//' b.eq .L0
//' cmp w8, 2
//' ccmp w8, w9, 0, ne
//' cset w8, eq
//' cmp w9, 2
//' csel w0, w0, w8, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' ldrb w8, [x1]
//' ldrb w9, [x0]
//' cmp w8, 2
//' cset w10, eq
//' cmp w9, 3
//' cset w11, eq
//' and w0, w11, w10
//' b.eq .L0
//' cmp w9, 2
//' ccmp w9, w8, 0, ne
//' cset w9, eq
//' cmp w8, 2
//' csel w0, w0, w9, eq
//' .L0:
//' ret
bool equal_option_option_bool_with_option_bool(const opt::option<opt::option<bool>>& x, const opt::option<bool>& y) {
    return x == y;
}

//'[equal_option_option_bool_with_bool]
//'@if $x64 & $linux & $clang
//' movzx eax, [rdi]
//' cmp al, 3
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp al, 2
//' setne cl
//' cmp al, [rsi]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' movzx eax, [rcx]
//' cmp al, 3
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp al, 2
//' setne cl
//' cmp al, [rdx]
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc
//' movzx edx, [rdi]
//' xor eax, eax
//' lea ecx, [rdx - 2]
//' cmp cl, 1
//' ja .L0
//' ret
//' .L0:
//' cmp dl, [rsi]
//' sete al
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' mov r8, rdx
//' movzx edx, [rcx]
//' lea ecx, [rdx - 2]
//' cmp cl, 1
//' ja .L0
//' ret
//' .L0:
//' cmp dl, [r8]
//' sete al
//' ret
//'@if $arm64 & $linux & $gcc
//' ldrb w2, [x0]
//' sub w2, w2, 2
//' and w2, w2, 255
//' cmp w2, 1
//' bhi .L0
//' mov w0, 0
//' ret
//' .L0:
//' ldrb w2, [x0]
//' ldrb w0, [x1]
//' cmp w2, w0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & ($clang[..19] | $clang[23..])
//' ldrb w8, [x0]
//' cmp w8, 3
//' b.ne .L0
//' mov w0, wzr
//' ret
//' .L0:
//' ldrb w9, [x1]
//' cmp w8, 2
//' ccmp w8, w9, 0, ne
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[19..23]
//' ldrb w8, [x0]
//' cmp w8, 3
//' b.ne .L0
//' mov w0, wzr
//' ret
//' .L0:
//' ldrb w9, [x1]
//' cmp w8, 2
//' and w9, w9, 0xff
//' ccmp w8, w9, 0, ne
//' cset w0, eq
//' ret
bool equal_option_option_bool_with_bool(const opt::option<opt::option<bool>>& x, const bool& y) {
    return x == y;
}

//'[equal_option_option_float_with_option_float]
//'@if $x64 & $linux & ($clang[18..19] | $clang[22..])
//' mov ecx, [rdi]
//' cmp ecx, -8331775
//' sete dil
//' mov edx, [rsi]
//' cmp edx, -8331776
//' sete al
//' and al, dil
//' cmp ecx, -8331775
//' je .L0
//' cmp edx, -8331776
//' je .L0
//' movd xmm0, edx
//' movd xmm1, ecx
//' cmpeqss xmm1, xmm0
//' movd eax, xmm1
//' and eax, 1
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[19..22]
//' mov ecx, [rdi]
//' cmp ecx, -8331775
//' sete al
//' mov edx, [rsi]
//' cmp edx, -8331776
//' sete sil
//' mov edi, eax
//' or dil, sil
//' je .L0
//' and al, sil
//' ret
//' .L0:
//' movd xmm0, edx
//' movd xmm1, ecx
//' cmpeqss xmm1, xmm0
//' movd eax, xmm1
//' and eax, 1
//' ret
//'@if $x64 & $linux & $clang[..18]
//' mov ecx, [rdi]
//' cmp ecx, -8331775
//' sete dil
//' mov edx, [rsi]
//' cmp edx, -8331776
//' sete al
//' and al, dil
//' cmp ecx, -8331775
//' je .L0
//' cmp edx, -8331776
//' je .L0
//' movd xmm0, edx
//' cmp ecx, -8331776
//' setne dl
//' movd xmm1, ecx
//' ucomiss xmm0, xmm1
//' setnp cl
//' sete al
//' and al, cl
//' and al, dl
//' .L0:
//' ret
//'@if $x64 & $windows & $clang
//' mov ecx, [rcx]
//' cmp ecx, -8331775
//' sete r8b
//' mov edx, [rdx]
//' cmp edx, -8331776
//' sete al
//' and al, r8b
//' cmp ecx, -8331775
//' je .L0
//' cmp edx, -8331776
//' je .L0
//' movd xmm0, edx
//' movd xmm1, ecx
//' cmpeqss xmm1, xmm0
//' movd eax, xmm1
//' and eax, 1
//' .L0:
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov edx, [rdi]
//' mov esi, [rsi]
//' cmp edx, -8331775
//' je .L0
//' cmp edx, -8331776
//' setne al
//' cmp esi, -8331776
//' setne cl
//' and al, cl
//' jne .L1
//' ret
//' .L1:
//' vmovd xmm0, edx
//' vmovd xmm1, esi
//' mov edx, 0
//' vucomiss xmm0, xmm1
//' setnp al
//' cmovne eax, edx
//' ret
//' .L0:
//' cmp esi, -8331776
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' mov edx, [rdi]
//' mov esi, [rsi]
//' cmp edx, -8331775
//' je .L0
//' cmp edx, -8331776
//' setne al
//' cmp esi, -8331776
//' setne cl
//' and al, cl
//' jne .L1
//' ret
//' .L1:
//' movd xmm0, edx
//' movd xmm1, esi
//' mov edx, 0
//' ucomiss xmm0, xmm1
//' setnp al
//' cmovne eax, edx
//' ret
//' .L0:
//' cmp esi, -8331776
//' sete al
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, rdx
//' mov edx, [rcx]
//' mov r8d, [rax]
//' cmp r8d, -8331776
//' sete al
//' cmp edx, -8331775
//' je .L0
//' cmp edx, -8331776
//' setne al
//' cmp r8d, -8331776
//' setne cl
//' and al, cl
//' jne .L1
//' .L0:
//' ret
//' .L1:
//' movd xmm0, edx
//' movd xmm1, r8d
//' mov edx, 0
//' ucomiss xmm0, xmm1
//' setnp al
//' cmovne eax, edx
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr w3, [x0]
//' mov w2, 56833
//' ldr w1, [x1]
//' movk w2, 0xff80, lsl 16
//' cmp w3, w2
//' beq .L0
//' sub w2, w2, 1
//' cmp w3, w2
//' ccmp w1, w2, 4, ne
//' cset w0, ne
//' bne .L1
//' ret
//' .L1:
//' fmov s31, w3
//' fmov s30, w1
//' fcmp s31, s30
//' cset w0, eq
//' ret
//' .L0:
//' sub w3, w3, 1
//' cmp w1, w3
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[13..14]
//' ldr w3, [x0]
//' mov w2, 56833
//' ldr w5, [x1]
//' movk w2, 0xff80, lsl 16
//' cmp w3, w2
//' beq .L0
//' sub w2, w2, 1
//' cmp w3, w2
//' cset w4, ne
//' cmp w5, w2
//' cset w1, ne
//' and w0, w4, w1
//' tst w4, w1
//' bne .L1
//' ret
//' .L1:
//' fmov s0, w3
//' fmov s1, w5
//' fcmp s0, s1
//' cset w0, eq
//' ret
//' .L0:
//' sub w3, w3, 1
//' cmp w5, w3
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[12..13]
//' ldr w2, [x0]
//' mov w4, 56833
//' ldr w3, [x1]
//' movk w4, 0xff80, lsl 16
//' cmp w2, w4
//' beq .L0
//' mov w1, 56832
//' movk w1, 0xff80, lsl 16
//' cmp w2, w1
//' cset w0, ne
//' cmp w3, w1
//' cset w1, ne
//' ands w0, w0, w1
//' bne .L1
//' ret
//' .L1:
//' fmov s0, w2
//' fmov s1, w3
//' fcmp s0, s1
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 56832
//' movk w0, 0xff80, lsl 16
//' cmp w3, w0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr w2, [x0]
//' mov w4, 56833
//' movk w4, 0xff80, lsl 16
//' ldr w3, [x1]
//' cmp w2, w4
//' beq .L0
//' mov w1, 56832
//' movk w1, 0xff80, lsl 16
//' cmp w2, w1
//' cset w0, ne
//' cmp w3, w1
//' cset w1, ne
//' ands w0, w0, w1
//' bne .L1
//' ret
//' .L1:
//' fmov s0, w2
//' fmov s1, w3
//' fcmp s0, s1
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, 56832
//' movk w0, 0xff80, lsl 16
//' cmp w3, w0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov w8, 56832
//' ldr w9, [x0]
//' ldr w10, [x1]
//' movk w8, 65408, lsl 16
//' orr w11, w8, 0x1
//' cmp w9, w11
//' cset w12, eq
//' cmp w10, w8
//' csel w0, wzr, w12, ne
//' cmp w9, w11
//' b.eq .L0
//' fmov s0, w10
//' fmov s1, w9
//' fcmp s0, s1
//' cset w9, eq
//' cmp w10, w8
//' csel w0, w0, w9, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[16..18]
//' mov w8, 56832
//' ldr w9, [x0]
//' movk w8, 65408, lsl 16
//' ldr w10, [x1]
//' orr w11, w8, 0x1
//' cmp w9, w11
//' cset w12, eq
//' cmp w10, w8
//' csel w0, wzr, w12, ne
//' cmp w9, w11
//' b.eq .L0
//' cmp w10, w8
//' b.eq .L0
//' fmov s0, w10
//' fmov s1, w9
//' fcmp s0, s1
//' ccmp w9, w8, 4, eq
//' cset w0, ne
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' ldr w10, [x1]
//' mov w8, 56832
//' ldr w9, [x0]
//' movk w8, 65408, lsl 16
//' orr w11, w8, 0x1
//' cmp w10, w8
//' cset w12, eq
//' cmp w9, w11
//' cset w11, eq
//' and w0, w11, w12
//' b.eq .L0
//' cmp w10, w8
//' b.eq .L0
//' fmov s0, w10
//' fmov s1, w9
//' fcmp s0, s1
//' ccmp w9, w8, 4, eq
//' cset w0, ne
//' .L0:
//' ret
bool equal_option_option_float_with_option_float(const opt::option<opt::option<float>>& x, const opt::option<float>& y) {
    return x == y;
}

//'[equal_option_option_float_with_float]
//'@if $x64 & $linux & $clang[19..]
//' mov eax, [rdi]
//' cmp eax, -8331775
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp eax, -8331776
//' setne cl
//' movd xmm0, eax
//' movss xmm1, [rsi]
//' ucomiss xmm1, xmm0
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $linux & $clang[..19]
//' mov eax, [rdi]
//' cmp eax, -8331775
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp eax, -8331776
//' setne cl
//' movd xmm0, eax
//' ucomiss xmm0, [rsi]
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov eax, [rcx]
//' cmp eax, -8331775
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp eax, -8331776
//' setne cl
//' movd xmm0, eax
//' movss xmm1, [rdx]
//' ucomiss xmm1, xmm0
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc[15..]
//' mov edx, [rdi]
//' xor eax, eax
//' lea ecx, [rdx + 8331776]
//' cmp ecx, 1
//' ja .L0
//' ret
//' .L0:
//' vmovd xmm0, edx
//' vucomiss xmm0, [rsi]
//' setnp dl
//' cmove eax, edx
//' ret
//'@if $x64 & $linux & $gcc[14..15]
//' mov eax, [rdi]
//' xor edx, edx
//' lea ecx, [rax + 8331776]
//' cmp ecx, 1
//' ja .L0
//' mov eax, edx
//' ret
//' .L0:
//' vmovd xmm0, eax
//' vucomiss xmm0, [rsi]
//' setnp al
//' cmove edx, eax
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[12..14]
//' mov eax, [rdi]
//' xor edx, edx
//' lea ecx, [rax + 8331776]
//' cmp ecx, 1
//' ja .L0
//' mov eax, edx
//' ret
//' .L0:
//' movd xmm0, eax
//' ucomiss xmm0, [rsi]
//' setnp al
//' cmove edx, eax
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov eax, [rdi]
//' xor r8d, r8d
//' lea edx, [rax + 8331776]
//' cmp edx, 1
//' ja .L0
//' mov eax, r8d
//' ret
//' .L0:
//' movd xmm0, eax
//' ucomiss xmm0, [rsi]
//' setnp al
//' cmove r8d, eax
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' xor eax, eax
//' mov r8, rdx
//' mov edx, [rcx]
//' lea ecx, [rdx + 8331776]
//' cmp ecx, 1
//' ja .L0
//' ret
//' .L0:
//' movd xmm0, edx
//' ucomiss xmm0, [r8]
//' setnp dl
//' cmove eax, edx
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr w0, [x0]
//' add w2, w0, 8331264
//' add w2, w2, 512
//' cmp w2, 1
//' bhi .L0
//' mov w0, 0
//' ret
//' .L0:
//' ldr s31, [x1]
//' fmov s30, w0
//' fcmp s31, s30
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[..14]
//' ldr w0, [x0]
//' add w2, w0, 8331264
//' add w2, w2, 512
//' cmp w2, 1
//' bhi .L0
//' mov w0, 0
//' ret
//' .L0:
//' ldr s0, [x1]
//' fmov s1, w0
//' fcmp s0, s1
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov w8, 56832
//' ldr w9, [x0]
//' movk w8, 65408, lsl 16
//' orr w10, w8, 0x1
//' cmp w9, w10
//' b.ne .L0
//' mov w0, wzr
//' ret
//' .L0:
//' fmov s1, w9
//' ldr s0, [x1]
//' fcmp s0, s1
//' ccmp w9, w8, 4, eq
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr w8, [x0]
//' mov w9, 56832
//' movk w9, 65408, lsl 16
//' orr w10, w9, 0x1
//' cmp w8, w10
//' b.ne .L0
//' mov w0, wzr
//' ret
//' .L0:
//' fmov s0, w8
//' ldr s1, [x1]
//' fcmp s1, s0
//' ccmp w8, w9, 4, eq
//' cset w0, ne
//' ret
bool equal_option_option_float_with_float(const opt::option<opt::option<float>>& x, const float& y) {
    return x == y;
}

//'[equal_option_option_double_with_option_double]
//'@if $x64 & $linux & ($clang[18..19] | $clang[22..])
//' mov rcx, [rdi]
//' mov rdi, -4258761611018240
//' lea r8, [rdi + 1]
//' cmp rcx, r8
//' sete r9b
//' mov rdx, [rsi]
//' cmp rdx, rdi
//' sete al
//' and al, r9b
//' cmp rcx, r8
//' je .L0
//' cmp rdx, rdi
//' je .L0
//' movq xmm0, rdx
//' movq xmm1, rcx
//' cmpeqsd xmm1, xmm0
//' movq rax, xmm1
//' and eax, 1
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[19..22]
//' mov rcx, [rdi]
//' mov rdi, -4258761611018240
//' lea rax, [rdi + 1]
//' cmp rcx, rax
//' sete al
//' mov rdx, [rsi]
//' cmp rdx, rdi
//' sete sil
//' mov edi, eax
//' or dil, sil
//' je .L0
//' and al, sil
//' ret
//' .L0:
//' movq xmm0, rdx
//' movq xmm1, rcx
//' cmpeqsd xmm1, xmm0
//' movq rax, xmm1
//' and eax, 1
//' ret
//'@if $x64 & $linux & $clang[16..18]
//' mov rcx, [rdi]
//' mov rdx, -4258761611018240
//' lea rdi, [rdx + 1]
//' cmp rcx, rdi
//' sete r8b
//' mov rsi, [rsi]
//' cmp rsi, rdx
//' sete al
//' and al, r8b
//' cmp rcx, rdi
//' je .L0
//' cmp rsi, rdx
//' je .L0
//' movq xmm0, rsi
//' cmp rcx, rdx
//' setne dl
//' movq xmm1, rcx
//' ucomisd xmm0, xmm1
//' setnp cl
//' sete al
//' and al, cl
//' and al, dl
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rcx, [rdi]
//' mov r8, -4258761611018240
//' lea rdi, [r8 + 1]
//' cmp rcx, rdi
//' sete dl
//' mov rsi, [rsi]
//' cmp rsi, r8
//' sete al
//' and al, dl
//' cmp rcx, rdi
//' je .L0
//' cmp rsi, r8
//' je .L0
//' movq xmm0, rsi
//' cmp rcx, r8
//' setne dl
//' movq xmm1, rcx
//' ucomisd xmm0, xmm1
//' setnp cl
//' sete al
//' and al, cl
//' and al, dl
//' .L0:
//' ret
//'@if $x64 & $windows & $clang
//' mov rcx, [rcx]
//' mov r8, -4258761611018240
//' lea r9, [r8 + 1]
//' cmp rcx, r9
//' sete r10b
//' mov rdx, [rdx]
//' cmp rdx, r8
//' sete al
//' and al, r10b
//' cmp rcx, r9
//' je .L0
//' cmp rdx, r8
//' je .L0
//' movq xmm0, rdx
//' movq xmm1, rcx
//' cmpeqsd xmm1, xmm0
//' movq rax, xmm1
//' and eax, 1
//' .L0:
//' ret
//'@if $x64 & $linux & $gcc[14..]
//' mov rax, -4258761611018239
//' mov rdx, [rdi]
//' mov rsi, [rsi]
//' cmp rdx, rax
//' je .L0
//' mov rcx, -4258761611018240
//' cmp rdx, rcx
//' setne al
//' cmp rsi, rcx
//' setne cl
//' and al, cl
//' jne .L1
//' ret
//' .L1:
//' vmovq xmm0, rdx
//' vmovq xmm1, rsi
//' mov edx, 0
//' vucomisd xmm0, xmm1
//' setnp al
//' cmovne eax, edx
//' ret
//' .L0:
//' sub rax, 1
//' cmp rsi, rax
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' mov rax, -4258761611018239
//' mov rdx, [rdi]
//' mov rsi, [rsi]
//' cmp rdx, rax
//' je .L0
//' mov rcx, -4258761611018240
//' cmp rdx, rcx
//' setne al
//' cmp rsi, rcx
//' setne cl
//' and al, cl
//' jne .L1
//' ret
//' .L1:
//' movq xmm0, rdx
//' movq xmm1, rsi
//' mov edx, 0
//' ucomisd xmm0, xmm1
//' setnp al
//' cmovne eax, edx
//' ret
//' .L0:
//' sub rax, 1
//' cmp rsi, rax
//' sete al
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, rdx
//' mov rdx, [rcx]
//' mov r8, [rax]
//' mov rax, -4258761611018239
//' cmp rdx, rax
//' je .L0
//' mov rcx, -4258761611018240
//' cmp rdx, rcx
//' setne al
//' cmp r8, rcx
//' setne cl
//' and al, cl
//' jne .L1
//' ret
//' .L1:
//' movq xmm0, rdx
//' movq xmm1, r8
//' mov edx, 0
//' ucomisd xmm0, xmm1
//' setnp al
//' cmovne eax, edx
//' ret
//' .L0:
//' sub rax, 1
//' cmp r8, rax
//' sete al
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr x3, [x0]
//' mov x2, -4503599627370495
//' movk x2, 0xcafe, lsl 16
//' ldr x1, [x1]
//' movk x2, 0xdead, lsl 32
//' cmp x3, x2
//' beq .L0
//' sub x2, x2, 1
//' cmp x3, x2
//' ccmp x1, x2, 4, ne
//' cset w0, ne
//' bne .L1
//' ret
//' .L1:
//' fmov d31, x3
//' fmov d30, x1
//' fcmp d31, d30
//' cset w0, eq
//' ret
//' .L0:
//' sub x3, x3, 1
//' cmp x1, x3
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[13..14]
//' ldr x3, [x0]
//' mov x2, -4503599627370495
//' movk x2, 0xcafe, lsl 16
//' ldr x5, [x1]
//' movk x2, 0xdead, lsl 32
//' cmp x3, x2
//' beq .L0
//' sub x2, x2, 1
//' cmp x3, x2
//' cset w4, ne
//' cmp x5, x2
//' cset w1, ne
//' and w0, w4, w1
//' tst w4, w1
//' bne .L1
//' ret
//' .L1:
//' fmov d0, x3
//' fmov d1, x5
//' fcmp d0, d1
//' cset w0, eq
//' ret
//' .L0:
//' sub x3, x3, 1
//' cmp x5, x3
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[12..13]
//' ldr x2, [x0]
//' mov x4, 1
//' movk x4, 0xcafe, lsl 16
//' movk x4, 0xdead, lsl 32
//' ldr x3, [x1]
//' movk x4, 0xfff0, lsl 48
//' cmp x2, x4
//' beq .L0
//' mov x1, 3405643776
//' movk x1, 0xdead, lsl 32
//' movk x1, 0xfff0, lsl 48
//' cmp x2, x1
//' cset w0, ne
//' cmp x3, x1
//' cset w1, ne
//' ands w0, w0, w1
//' bne .L1
//' ret
//' .L1:
//' fmov d0, x2
//' fmov d1, x3
//' fcmp d0, d1
//' cset w0, eq
//' ret
//' .L0:
//' mov x0, 3405643776
//' movk x0, 0xdead, lsl 32
//' movk x0, 0xfff0, lsl 48
//' cmp x3, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr x2, [x0]
//' mov x4, 1
//' movk x4, 0xcafe, lsl 16
//' movk x4, 0xdead, lsl 32
//' movk x4, 0xfff0, lsl 48
//' cmp x2, x4
//' ldr x3, [x1]
//' beq .L0
//' mov x1, 3405643776
//' movk x1, 0xdead, lsl 32
//' movk x1, 0xfff0, lsl 48
//' cmp x2, x1
//' cset w0, ne
//' cmp x3, x1
//' cset w1, ne
//' ands w0, w0, w1
//' bne .L1
//' ret
//' .L1:
//' fmov d0, x2
//' fmov d1, x3
//' fcmp d0, d1
//' cset w0, eq
//' ret
//' .L0:
//' mov x0, 3405643776
//' movk x0, 0xdead, lsl 32
//' movk x0, 0xfff0, lsl 48
//' cmp x3, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov x8, 3405643776
//' ldr x9, [x0]
//' ldr x10, [x1]
//' movk x8, 57005, lsl 32
//' movk x8, 65520, lsl 48
//' orr x11, x8, 0x1
//' cmp x9, x11
//' cset w12, eq
//' cmp x10, x8
//' csel w0, wzr, w12, ne
//' cmp x9, x11
//' b.eq .L0
//' fmov d0, x10
//' fmov d1, x9
//' fcmp d0, d1
//' cset w9, eq
//' cmp x10, x8
//' csel w0, w0, w9, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[16..18]
//' mov x8, 3405643776
//' ldr x9, [x0]
//' movk x8, 57005, lsl 32
//' ldr x10, [x1]
//' movk x8, 65520, lsl 48
//' orr x11, x8, 0x1
//' cmp x9, x11
//' cset w12, eq
//' cmp x10, x8
//' csel w0, wzr, w12, ne
//' cmp x9, x11
//' b.eq .L0
//' cmp x10, x8
//' b.eq .L0
//' fmov d0, x10
//' fmov d1, x9
//' fcmp d0, d1
//' ccmp x9, x8, 4, eq
//' cset w0, ne
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' mov x8, 3405643776
//' ldr x10, [x1]
//' movk x8, 57005, lsl 32
//' ldr x9, [x0]
//' movk x8, 65520, lsl 48
//' orr x11, x8, 0x1
//' cmp x10, x8
//' cset w12, eq
//' cmp x9, x11
//' cset w11, eq
//' and w0, w11, w12
//' b.eq .L0
//' cmp x10, x8
//' b.eq .L0
//' fmov d0, x10
//' fmov d1, x9
//' fcmp d0, d1
//' ccmp x9, x8, 4, eq
//' cset w0, ne
//' .L0:
//' ret
bool equal_option_option_double_with_option_double(const opt::option<opt::option<double>>& x, const opt::option<double>& y) {
    return x == y;
}

//'[equal_option_option_double_with_double]
//'@if $x64 & $linux & $clang[19..]
//' mov rcx, -4258761611018240
//' mov rax, [rdi]
//' lea rdx, [rcx + 1]
//' cmp rax, rdx
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp rax, rcx
//' setne cl
//' movq xmm0, rax
//' movsd xmm1, [rsi]
//' ucomisd xmm1, xmm0
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $linux & $clang[..19]
//' mov rcx, -4258761611018240
//' mov rax, [rdi]
//' lea rdx, [rcx + 1]
//' cmp rax, rdx
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp rax, rcx
//' setne cl
//' movq xmm0, rax
//' ucomisd xmm0, [rsi]
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov r8, -4258761611018240
//' mov rax, [rcx]
//' lea rcx, [r8 + 1]
//' cmp rax, rcx
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp rax, r8
//' setne cl
//' movq xmm0, rax
//' movsd xmm1, [rdx]
//' ucomisd xmm1, xmm0
//' setnp dl
//' sete al
//' and al, dl
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc[15..]
//' mov rax, 4258761611018240
//' mov rcx, [rdi]
//' xor edx, edx
//' add rax, rcx
//' cmp rax, 1
//' ja .L0
//' mov eax, edx
//' ret
//' .L0:
//' vmovq xmm0, rcx
//' vucomisd xmm0, [rsi]
//' setnp al
//' cmove edx, eax
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[14..15]
//' mov rax, 4258761611018240
//' mov rdx, [rdi]
//' xor ecx, ecx
//' add rax, rdx
//' cmp rax, 1
//' ja .L0
//' mov eax, ecx
//' ret
//' .L0:
//' vmovq xmm0, rdx
//' vucomisd xmm0, [rsi]
//' setnp al
//' cmove ecx, eax
//' mov eax, ecx
//' ret
//'@if $x64 & $linux & $gcc[12..14]
//' mov rax, 4258761611018240
//' mov rdx, [rdi]
//' xor ecx, ecx
//' add rax, rdx
//' cmp rax, 1
//' ja .L0
//' mov eax, ecx
//' ret
//' .L0:
//' movq xmm0, rdx
//' ucomisd xmm0, [rsi]
//' setnp al
//' cmove ecx, eax
//' mov eax, ecx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov rax, 4258761611018240
//' mov rdx, [rdi]
//' xor r8d, r8d
//' add rax, rdx
//' cmp rax, 1
//' ja .L0
//' mov eax, r8d
//' ret
//' .L0:
//' movq xmm0, rdx
//' ucomisd xmm0, [rsi]
//' setnp al
//' cmove r8d, eax
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, 4258761611018240
//' mov rcx, [rcx]
//' add rax, rcx
//' mov r8, rdx
//' xor edx, edx
//' cmp rax, 1
//' ja .L0
//' mov eax, edx
//' ret
//' .L0:
//' movq xmm0, rcx
//' ucomisd xmm0, [r8]
//' setnp al
//' cmove edx, eax
//' mov eax, edx
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr d31, [x0]
//' mov x2, 889323520
//' movk x2, 0x2152, lsl 32
//' movk x2, 0xf, lsl 48
//' fmov x0, d31
//' add x2, x0, x2
//' mov w0, 0
//' cmp x2, 1
//' bhi .L0
//' ret
//' .L0:
//' ldr d30, [x1]
//' fcmp d30, d31
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[12..14]
//' ldr d0, [x0]
//' mov x2, 889323520
//' movk x2, 0x2152, lsl 32
//' movk x2, 0xf, lsl 48
//' fmov x0, d0
//' add x2, x0, x2
//' mov w0, 0
//' cmp x2, 1
//' bhi .L0
//' ret
//' .L0:
//' ldr d1, [x1]
//' fcmp d1, d0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr d0, [x0]
//' mov x2, 889323520
//' movk x2, 0x2152, lsl 32
//' movk x2, 0xf, lsl 48
//' fmov x0, d0
//' add x2, x0, x2
//' cmp x2, 1
//' mov w0, 0
//' bhi .L0
//' ret
//' .L0:
//' ldr d1, [x1]
//' fcmp d1, d0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov x8, 3405643776
//' ldr x9, [x0]
//' movk x8, 57005, lsl 32
//' movk x8, 65520, lsl 48
//' orr x10, x8, 0x1
//' cmp x9, x10
//' b.ne .L0
//' mov w0, wzr
//' ret
//' .L0:
//' fmov d1, x9
//' ldr d0, [x1]
//' fcmp d0, d1
//' ccmp x9, x8, 4, eq
//' cset w0, ne
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' mov x9, 3405643776
//' ldr x8, [x0]
//' movk x9, 57005, lsl 32
//' movk x9, 65520, lsl 48
//' orr x10, x9, 0x1
//' cmp x8, x10
//' b.ne .L0
//' mov w0, wzr
//' ret
//' .L0:
//' fmov d0, x8
//' ldr d1, [x1]
//' fcmp d1, d0
//' ccmp x8, x9, 4, eq
//' cset w0, ne
//' ret
bool equal_option_option_double_with_double(const opt::option<opt::option<double>>& x, const double& y) {
    return x == y;
}

//'[equal_option_option_pointer_with_option_pointer]
//'@if $x64 & $linux & $clang[20..]
//' mov rdx, -9079256848778918938
//' mov rcx, [rdi]
//' lea rdi, [rdx + 1]
//' mov rsi, [rsi]
//' cmp rsi, rdx
//' sete al
//' cmp rcx, rdi
//' je .L0
//' cmp rsi, rdx
//' setne dl
//' cmp rsi, rcx
//' sete al
//' and al, dl
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[19..20]
//' mov rdx, -9079256848778918938
//' mov rcx, [rdi]
//' lea rax, [rdx + 1]
//' cmp rcx, rax
//' sete al
//' mov rsi, [rsi]
//' cmp rsi, rdx
//' sete dil
//' mov r8d, eax
//' or r8b, dil
//' je .L0
//' and al, dil
//' ret
//' .L0:
//' cmp rcx, rdx
//' setne dl
//' cmp rsi, rcx
//' sete al
//' and al, dl
//' ret
//'@if $x64 & $linux & $clang[16..19]
//' mov rcx, [rdi]
//' mov rdx, -9079256848778918938
//' lea rdi, [rdx + 1]
//' cmp rcx, rdi
//' sete r8b
//' mov rsi, [rsi]
//' cmp rsi, rdx
//' sete al
//' and al, r8b
//' cmp rcx, rdi
//' je .L0
//' cmp rsi, rdx
//' je .L0
//' cmp rcx, rdx
//' setne dl
//' cmp rsi, rcx
//' sete al
//' and al, dl
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[..16]
//' mov rcx, [rdi]
//' mov r8, -9079256848778918938
//' lea rdi, [r8 + 1]
//' cmp rcx, rdi
//' sete dl
//' mov rsi, [rsi]
//' cmp rsi, r8
//' sete al
//' and al, dl
//' cmp rcx, rdi
//' je .L0
//' cmp rsi, r8
//' je .L0
//' cmp rcx, r8
//' setne dl
//' cmp rsi, rcx
//' sete al
//' and al, dl
//' .L0:
//' ret
//'@if $x64 & $windows & $clang
//' mov r8, -9079256848778918938
//' mov rcx, [rcx]
//' lea r9, [r8 + 1]
//' mov rdx, [rdx]
//' cmp rdx, r8
//' sete al
//' cmp rcx, r9
//' je .L0
//' cmp rdx, r8
//' setne r8b
//' cmp rdx, rcx
//' sete al
//' and al, r8b
//' .L0:
//' ret
//'@if $x64 & $linux & $gcc
//' mov rax, -9079256848778918937
//' mov rdx, [rdi]
//' mov rsi, [rsi]
//' cmp rdx, rax
//' je .L0
//' mov rcx, -9079256848778918938
//' cmp rdx, rcx
//' setne al
//' cmp rsi, rcx
//' setne cl
//' and al, cl
//' jne .L1
//' ret
//' .L1:
//' cmp rdx, rsi
//' sete al
//' ret
//' .L0:
//' sub rax, 1
//' cmp rsi, rax
//' sete al
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, rdx
//' mov rdx, [rcx]
//' mov r8, [rax]
//' mov rax, -9079256848778918937
//' cmp rdx, rax
//' je .L0
//' mov rcx, -9079256848778918938
//' cmp rdx, rcx
//' setne al
//' cmp r8, rcx
//' setne cl
//' and al, cl
//' jne .L1
//' ret
//' .L1:
//' cmp rdx, r8
//' sete al
//' ret
//' .L0:
//' sub rax, 1
//' cmp r8, rax
//' sete al
//' ret
//'@if $arm64 & $linux & $gcc[14..]
//' ldr x3, [x0]
//' mov x2, 999
//' ldr x1, [x1]
//' movk x2, 0x8200, lsl 48
//' cmp x3, x2
//' beq .L0
//' sub x2, x2, 1
//' cmp x3, x2
//' ccmp x1, x2, 4, ne
//' cset w0, ne
//' bne .L1
//' ret
//' .L1:
//' cmp x3, x1
//' cset w0, eq
//' ret
//' .L0:
//' sub x3, x3, 1
//' cmp x1, x3
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[13..14]
//' ldr x3, [x0]
//' mov x2, 999
//' ldr x5, [x1]
//' movk x2, 0x8200, lsl 48
//' cmp x3, x2
//' beq .L0
//' sub x2, x2, 1
//' cmp x3, x2
//' cset w4, ne
//' cmp x5, x2
//' cset w1, ne
//' and w0, w4, w1
//' tst w4, w1
//' bne .L1
//' ret
//' .L1:
//' cmp x3, x5
//' cset w0, eq
//' ret
//' .L0:
//' sub x3, x3, 1
//' cmp x5, x3
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[12..13]
//' ldr x2, [x0]
//' mov x4, 999
//' ldr x3, [x1]
//' movk x4, 0x8200, lsl 48
//' cmp x2, x4
//' beq .L0
//' mov x1, 998
//' movk x1, 0x8200, lsl 48
//' cmp x2, x1
//' cset w0, ne
//' cmp x3, x1
//' cset w1, ne
//' ands w0, w0, w1
//' bne .L1
//' ret
//' .L1:
//' cmp x2, x3
//' cset w0, eq
//' ret
//' .L0:
//' mov x0, 998
//' movk x0, 0x8200, lsl 48
//' cmp x3, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[..12]
//' ldr x2, [x0]
//' mov x4, 999
//' movk x4, 0x8200, lsl 48
//' cmp x2, x4
//' ldr x3, [x1]
//' beq .L0
//' mov x1, 998
//' movk x1, 0x8200, lsl 48
//' cmp x2, x1
//' cset w0, ne
//' cmp x3, x1
//' cset w1, ne
//' ands w0, w0, w1
//' bne .L1
//' ret
//' .L1:
//' cmp x2, x3
//' cset w0, eq
//' ret
//' .L0:
//' mov x0, 998
//' movk x0, 0x8200, lsl 48
//' cmp x3, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[20..]
//' mov x8, 998
//' ldr x9, [x1]
//' ldr x10, [x0]
//' movk x8, 33280, lsl 48
//' cmp x9, x8
//' orr x12, x8, 0x1
//' cset w11, eq
//' cmp x9, x10
//' ccmp x9, x8, 4, eq
//' cset w8, ne
//' cmp x10, x12
//' csel w0, w11, w8, eq
//' ret
//'@if $arm64 & $linux & $clang[18..20]
//' mov x8, 998
//' ldr x9, [x0]
//' ldr x10, [x1]
//' movk x8, 33280, lsl 48
//' orr x11, x8, 0x1
//' cmp x9, x11
//' cset w12, eq
//' cmp x10, x8
//' csel w0, wzr, w12, ne
//' cmp x9, x11
//' b.eq .L0
//' cmp x9, x8
//' ccmp x10, x9, 0, ne
//' cset w9, eq
//' cmp x10, x8
//' csel w0, w0, w9, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[16..18]
//' mov x8, 998
//' ldr x9, [x0]
//' movk x8, 33280, lsl 48
//' ldr x10, [x1]
//' orr x11, x8, 0x1
//' cmp x9, x11
//' cset w12, eq
//' cmp x10, x8
//' csel w0, wzr, w12, ne
//' cmp x9, x11
//' b.eq .L0
//' cmp x9, x8
//' ccmp x10, x9, 0, ne
//' cset w9, eq
//' cmp x10, x8
//' csel w0, w0, w9, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' ldr x9, [x1]
//' mov x8, 998
//' ldr x10, [x0]
//' movk x8, 33280, lsl 48
//' orr x11, x8, 0x1
//' cmp x9, x8
//' cset w12, eq
//' cmp x10, x11
//' cset w11, eq
//' and w0, w11, w12
//' b.eq .L0
//' cmp x10, x8
//' ccmp x9, x10, 0, ne
//' cset w10, eq
//' cmp x9, x8
//' csel w0, w0, w10, eq
//' .L0:
//' ret
bool equal_option_option_pointer_with_option_pointer(const opt::option<opt::option<void*>>& x, const opt::option<void*>& y) {
    return x == y;
}

//'[equal_option_option_pointer_with_pointer]
//'@if $x64 & $linux & $clang
//' mov rcx, -9079256848778918938
//' mov rax, [rdi]
//' lea rdx, [rcx + 1]
//' cmp rax, rdx
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp rax, rcx
//' setne cl
//' cmp [rsi], rax
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $windows & $clang
//' mov r8, -9079256848778918938
//' mov rax, [rcx]
//' lea rcx, [r8 + 1]
//' cmp rax, rcx
//' jne .L0
//' xor eax, eax
//' ret
//' .L0:
//' cmp rax, r8
//' setne cl
//' cmp [rdx], rax
//' sete al
//' and al, cl
//' ret
//'@if $x64 & $linux & $gcc[12..]
//' mov rax, 9079256848778918938
//' mov rcx, [rdi]
//' xor edx, edx
//' add rax, rcx
//' cmp rax, 1
//' ja .L0
//' mov eax, edx
//' ret
//' .L0:
//' cmp [rsi], rcx
//' sete dl
//' mov eax, edx
//' ret
//'@if $x64 & $linux & $gcc[..12]
//' mov rax, 9079256848778918938
//' mov rdx, [rdi]
//' xor r8d, r8d
//' add rax, rdx
//' cmp rax, 1
//' ja .L0
//' mov eax, r8d
//' ret
//' .L0:
//' cmp [rsi], rdx
//' sete r8b
//' mov eax, r8d
//' ret
//'@if $x64 & $windows & $gcc
//' mov rax, 9079256848778918938
//' mov rcx, [rcx]
//' add rax, rcx
//' mov r8, rdx
//' xor edx, edx
//' cmp rax, 1
//' ja .L0
//' mov eax, edx
//' ret
//' .L0:
//' cmp [r8], rcx
//' sete dl
//' mov eax, edx
//' ret
//'@if $arm64 & $linux & $gcc
//' ldr x0, [x0]
//' mov x2, -998
//' movk x2, 0x7dff, lsl 48
//' add x2, x0, x2
//' cmp x2, 1
//' bhi .L0
//' mov w0, 0
//' ret
//' .L0:
//' ldr x1, [x1]
//' cmp x1, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[18..]
//' mov x8, 998
//' ldr x9, [x0]
//' movk x8, 33280, lsl 48
//' orr x10, x8, 0x1
//' cmp x9, x10
//' b.ne .L0
//' mov w0, wzr
//' ret
//' .L0:
//' ldr x10, [x1]
//' cmp x9, x8
//' ccmp x10, x9, 0, ne
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldr x8, [x0]
//' mov x9, 998
//' movk x9, 33280, lsl 48
//' orr x10, x9, 0x1
//' cmp x8, x10
//' b.ne .L0
//' mov w0, wzr
//' ret
//' .L0:
//' ldr x10, [x1]
//' cmp x8, x9
//' ccmp x10, x8, 0, ne
//' cset w0, eq
//' ret
bool equal_option_option_pointer_with_pointer(const opt::option<opt::option<void*>>& x, const void*& y) {
    return x == y;
}

//'[equal_option_option_int64_min_with_option_int64_min]
//'@if $x64 & $linux & $clang[19..]
//' movzx eax, [rdi + 8]
//' mov rcx, [rsi]
//' mov rdx, rcx
//' neg rdx
//' seto dl
//' xor al, 1
//' mov esi, eax
//' or sil, dl
//' je .L0
//' and al, dl
//' ret
//' .L0:
//' cmp [rdi], rcx
//' sete al
//' ret
//'@if $x64 & $linux & $clang[18..19]
//' movzx r8d, [rdi + 8]
//' test r8b, r8b
//' sete r9b
//' mov rcx, [rsi]
//' mov rdx, -9223372036854775808
//' cmp rcx, rdx
//' sete al
//' and al, r9b
//' test r8b, r8b
//' je .L0
//' cmp rcx, rdx
//' je .L0
//' cmp [rdi], rcx
//' sete al
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[16..18]
//' movzx r8d, [rdi + 8]
//' test r8b, r8b
//' sete r9b
//' mov rcx, [rsi]
//' mov rdx, -9223372036854775808
//' cmp rcx, rdx
//' sete al
//' and al, r9b
//' test r8b, r8b
//' je .L0
//' cmp rcx, rdx
//' je .L0
//' mov rax, [rdi]
//' cmp rax, rdx
//' setne dl
//' cmp rax, rcx
//' sete al
//' and al, dl
//' .L0:
//' ret
//'@if $x64 & $linux & $clang[..16]
//' movzx edx, [rdi + 8]
//' test dl, dl
//' sete r8b
//' mov rcx, [rsi]
//' mov rsi, -9223372036854775808
//' cmp rcx, rsi
//' sete al
//' and al, r8b
//' test dl, dl
//' je .L0
//' cmp rcx, rsi
//' je .L0
//' mov rax, [rdi]
//' cmp rax, rsi
//' setne dl
//' cmp rax, rcx
//' sete al
//' and al, dl
//' .L0:
//' ret
//'@if $x64 & $windows & $clang
//' movzx eax, [rcx + 8]
//' mov rdx, [rdx]
//' mov r8, rdx
//' neg r8
//' seto r8b
//' xor al, 1
//' mov r9d, eax
//' or r9b, r8b
//' je .L0
//' and al, r8b
//' ret
//' .L0:
//' cmp [rcx], rdx
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[15..]
//' mov rdx, [rsi]
//' cmp byte ptr [rdi + 8], 0
//' je .L0
//' mov rcx, -9223372036854775808
//' xor eax, eax
//' cmp rdx, rcx
//' je .L1
//' mov rsi, [rdi]
//' cmp rsi, rdx
//' sete al
//' cmp rsi, rcx
//' setne dl
//' and eax, edx
//' .L1:
//' ret
//' .L0:
//' mov rax, -9223372036854775808
//' cmp rdx, rax
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[14..15]
//' cmp byte ptr [rdi + 8], 0
//' mov rdx, [rsi]
//' je .L0
//' mov rcx, -9223372036854775808
//' xor eax, eax
//' cmp rdx, rcx
//' je .L1
//' mov rsi, [rdi]
//' cmp rsi, rdx
//' sete al
//' cmp rsi, rcx
//' setne dl
//' and eax, edx
//' .L1:
//' ret
//' .L0:
//' mov rax, -9223372036854775808
//' cmp rdx, rax
//' sete al
//' ret
//'@if $x64 & $linux & $gcc[..14]
//' cmp byte ptr [rdi + 8], 0
//' mov rdx, [rsi]
//' je .L0
//' mov rcx, -9223372036854775808
//' xor eax, eax
//' cmp rdx, rcx
//' je .L1
//' mov rsi, [rdi]
//' cmp rsi, rcx
//' je .L1
//' cmp rsi, rdx
//' sete al
//' .L1:
//' ret
//' .L0:
//' mov rax, -9223372036854775808
//' cmp rdx, rax
//' sete al
//' ret
//'@if $x64 & $windows & $gcc
//' mov rdx, [rdx]
//' cmp byte ptr [rcx + 8], 0
//' je .L0
//' mov r8, -9223372036854775808
//' xor eax, eax
//' cmp rdx, r8
//' je .L1
//' mov rcx, [rcx]
//' cmp rcx, rdx
//' sete al
//' cmp rcx, r8
//' setne dl
//' and eax, edx
//' .L1:
//' ret
//' .L0:
//' mov rax, -9223372036854775808
//' cmp rdx, rax
//' sete al
//' ret
//'@if $arm64 & $linux & $gcc[15..]
//' ldrb w3, [x0, 8]
//' ldr x2, [x1]
//' tbz x3, 0, .L0
//' mov x3, -9223372036854775808
//' mov w1, 0
//' cmp x2, x3
//' beq .L1
//' ldr x0, [x0]
//' cmp x0, x2
//' ccmp x0, x3, 4, eq
//' cset w1, ne
//' .L1:
//' mov w0, w1
//' ret
//' .L0:
//' mov x0, -9223372036854775808
//' cmp x2, x0
//' cset w1, eq
//' mov w0, w1
//' ret
//'@if $arm64 & $linux & $gcc[14..15]
//' mov x2, x0
//' ldrb w0, [x0, 8]
//' ldr x1, [x1]
//' tbz x0, 0, .L0
//' mov x3, -9223372036854775808
//' mov w0, 0
//' cmp x1, x3
//' beq .L1
//' ldr x0, [x2]
//' cmp x0, x1
//' ccmp x0, x3, 4, eq
//' cset w0, ne
//' .L1:
//' ret
//' .L0:
//' mov x0, -9223372036854775808
//' cmp x1, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[13..14]
//' mov x2, x0
//' ldrb w0, [x0, 8]
//' ldr x1, [x1]
//' tbz x0, 0, .L0
//' mov x3, -9223372036854775808
//' mov w0, 0
//' cmp x1, x3
//' beq .L1
//' ldr x2, [x2]
//' cmp x2, x3
//' beq .L1
//' cmp x2, x1
//' cset w0, eq
//' .L1:
//' ret
//' .L0:
//' mov x0, -9223372036854775808
//' cmp x1, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $gcc[..13]
//' mov x2, x0
//' ldrb w0, [x0, 8]
//' ldr x1, [x1]
//' cbz w0, .L0
//' mov x3, -9223372036854775808
//' mov w0, 0
//' cmp x1, x3
//' beq .L1
//' ldr x2, [x2]
//' cmp x2, x3
//' beq .L1
//' cmp x2, x1
//' cset w0, eq
//' .L1:
//' ret
//' .L0:
//' mov x0, -9223372036854775808
//' cmp x1, x0
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[23..]
//' ldr x8, [x1]
//' mov x9, -9223372036854775808
//' ldrb w10, [x0, 8]
//' cmp x8, x9
//' eor w10, w10, 0x1
//' cset w9, eq
//' orr w11, w10, w9
//' tbz w11, 0, .L0
//' and w0, w10, w9
//' ret
//' .L0:
//' ldr x9, [x0]
//' cmp x9, x8
//' cset w0, eq
//' ret
//'@if $arm64 & $linux & $clang[19..23]
//' ldr x9, [x1]
//' mov x10, -9223372036854775808
//' ldrb w8, [x0, 8]
//' cmp x9, x10
//' eor w12, w8, 0x1
//' cset w11, eq
//' and w8, w12, w11
//' tbnz w12, 0, .L0
//' cmp x9, x10
//' b.eq .L0
//' ldr x8, [x0]
//' cmp x8, x9
//' cset w8, eq
//' .L0:
//' mov w0, w8
//' ret
//'@if $arm64 & $linux & $clang[18..19]
//' ldrb w11, [x0, 8]
//' ldr x9, [x1]
//' mov x10, -9223372036854775808
//' cmp w11, 0
//' ccmp x9, x10, 0, eq
//' cset w8, eq
//' cbz w11, .L0
//' cmp x9, x10
//' b.eq .L0
//' ldr x8, [x0]
//' cmp x8, x9
//' cset w8, eq
//' .L0:
//' mov w0, w8
//' ret
//'@if $arm64 & $linux & $clang[16..18]
//' ldrb w11, [x0, 8]
//' mov x10, -9223372036854775808
//' ldr x9, [x1]
//' mov x8, x0
//' cmp w11, 0
//' ccmp x9, x10, 0, eq
//' cset w0, eq
//' cbz w11, .L0
//' cmp x9, x10
//' b.eq .L0
//' ldr x8, [x8]
//' cmp x8, x10
//' ccmp x8, x9, 0, ne
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $clang[..16]
//' ldrb w11, [x0, 8]
//' mov x10, -9223372036854775808
//' ldr x9, [x1]
//' mov x8, x0
//' cmp w11, 0
//' ccmp x9, x10, 0, eq
//' cset w0, eq
//' cbz w11, .L0
//' cmp x9, x10
//' b.eq .L0
//' ldr x8, [x8]
//' mov x10, -9223372036854775808
//' cmp x8, x10
//' ccmp x8, x9, 0, ne
//' cset w0, eq
//' .L0:
//' ret
bool equal_option_option_int64_min_with_option_int64_min(const opt::option<opt::option<int64_t, opt::min>>& x, const opt::option<int64_t, opt::min>& y) {
    return x == y;
}

//'[equal_option_option_int64_min_with_int64]
//'@if $x64 & $linux & $clang[19..]
//' cmp byte ptr [rdi + 8], 1
//' jne .L0
//' mov rax, [rdi]
//' mov rcx, rax
//' neg rcx
//' setno cl
//' cmp rax, [rsi]
//' sete al
//' and al, cl
//' ret
//' .L0:
//' xor eax, eax
//' ret
//'@if $x64 & $linux & $clang[..19]
//' cmp byte ptr [rdi + 8], 0
//' je .L0
//' mov rax, [rdi]
//' mov rcx, -9223372036854775808
//' cmp rax, rcx
//' setne cl
//' cmp rax, [rsi]
//' sete al
//' and al, cl
//' ret
//' .L0:
//' xor eax, eax
//' ret
//'@if $x64 & $windows & $clang
//' cmp byte ptr [rcx + 8], 1
//' jne .L0
//' mov rax, [rcx]
//' mov rcx, rax
//' neg rcx
//' setno cl
//' cmp rax, [rdx]
//' sete al
//' and al, cl
//' ret
//' .L0:
//' xor eax, eax
//' ret
//'@if $x64 & $linux & $gcc
//' movzx eax, [rdi + 8]
//' test al, al
//' je .L0
//' mov rcx, -9223372036854775808
//' mov rdx, [rdi]
//' xor eax, eax
//' cmp rdx, rcx
//' je .L0
//' cmp [rsi], rdx
//' sete al
//' .L0:
//' ret
//'@if $x64 & $windows & $gcc
//' movzx eax, [rcx + 8]
//' mov r8, rdx
//' test al, al
//' je .L0
//' mov rdx, [rcx]
//' xor eax, eax
//' mov rcx, -9223372036854775808
//' cmp rdx, rcx
//' je .L0
//' cmp [r8], rdx
//' sete al
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[15..]
//' ldrb w2, [x0, 8]
//' tbz x2, 0, .L0
//' ldr x0, [x0]
//' mov x3, -9223372036854775808
//' mov w2, 0
//' cmp x0, x3
//' beq .L0
//' ldr x1, [x1]
//' cmp x1, x0
//' cset w2, eq
//' .L0:
//' mov w0, w2
//' ret
//'@if $arm64 & $linux & $gcc[13..15]
//' mov x2, x0
//' ldrb w0, [x0, 8]
//' tbz x0, 0, .L0
//' ldr x2, [x2]
//' mov x3, -9223372036854775808
//' mov w0, 0
//' cmp x2, x3
//' beq .L0
//' ldr x0, [x1]
//' cmp x0, x2
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & $gcc[..13]
//' mov x2, x0
//' ldrb w0, [x0, 8]
//' cbz w0, .L0
//' ldr x2, [x2]
//' mov x3, -9223372036854775808
//' mov w0, 0
//' cmp x2, x3
//' beq .L0
//' ldr x0, [x1]
//' cmp x0, x2
//' cset w0, eq
//' .L0:
//' ret
//'@if $arm64 & $linux & ($clang[18..19] | $clang[23..])
//' ldrb w8, [x0, 8]
//' cbz w8, .L0
//' ldr x8, [x0]
//' mov x9, -9223372036854775808
//' ldr x10, [x1]
//' cmp x8, x9
//' ccmp x8, x10, 0, ne
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, wzr
//' ret
//'@if $arm64 & $linux & $clang[19..23]
//' ldrb w8, [x0, 8]
//' cmp w8, 1
//' b.ne .L0
//' ldr x8, [x0]
//' mov x9, -9223372036854775808
//' ldr x10, [x1]
//' cmp x8, x9
//' ccmp x8, x10, 0, ne
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, wzr
//' ret
//'@if $arm64 & $linux & $clang[..18]
//' ldrb w8, [x0, 8]
//' cbz w8, .L0
//' ldr x8, [x0]
//' mov x10, -9223372036854775808
//' ldr x9, [x1]
//' cmp x8, x10
//' ccmp x8, x9, 0, ne
//' cset w0, eq
//' ret
//' .L0:
//' mov w0, wzr
//' ret
bool equal_option_option_int64_min_with_int64(const opt::option<opt::option<int64_t, opt::min>>& x, const int64_t& y) {
    return x == y;
}
