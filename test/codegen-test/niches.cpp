#include <opt/option.hpp>
#include <cstdint>

//'[make_option_bool]
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
opt::option<bool> make_option_bool(bool x) {
    return x;
}

//'[make_none_option_bool]
//'@if $x64 & $windows & $clang
//' mov al, 2
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, 2
//' ret
opt::option<bool> make_none_option_bool() {
    return opt::none;
}

//'[make_option_bool_flag]
//'@if $x64 & $windows & $clang
//' movzx eax, cl
//' or eax, 256
//' ret
//'@if $x64 & $windows & $gcc
//' movzx eax, cl
//' mov ah, 1
//' ret
opt::option<bool, opt::flag> make_option_bool_flag(bool x) {
    return x;
}

//'[make_none_option_bool_flag]
//'@if $x64 & $windows
//' xor eax, eax
//' ret
opt::option<bool, opt::flag> make_none_option_bool_flag() {
    return opt::none;
}

//'[make_option_float]
//'@if $x64 & $windows
//' movd eax, xmm0
//' ret
opt::option<float> make_option_float(float x) {
    return x;
}

//'[make_none_option_float]
//'@if $x64 & $windows
//' mov eax, -8331776
//' ret
opt::option<float> make_none_option_float() {
    return opt::none;
}

//'[make_option_double]
//'@if $x64 & $windows
//' movq rax, xmm0
//' ret
opt::option<double> make_option_double(double x) {
    return x;
}

//'[make_none_option_double]
//'@if $x64 & $windows
//' mov rax, -4258761611018240
//' ret
opt::option<double> make_none_option_double() {
    return opt::none;
}

//'[make_option_pointer]
//'@if $x64 & $windows
//' mov rax, rcx
//' ret
opt::option<int*> make_option_pointer(int* x) {
    return x;
}

//'[make_none_option_pointer]
//'@if $x64 & $windows
//' mov rax, -9079256848778918938
//' ret
opt::option<int*> make_none_option_pointer() {
    return opt::none;
}

//'[make_option_function_pointer]
//'@if $x64 & $windows
//' mov rax, rcx
//' ret
opt::option<int(*)(int)> make_option_function_pointer(int (*x)(int)) {
    return x;
}

//'[make_none_option_function_pointer]
//'@if $x64 & $windows
//' mov rax, -9079256848778918938
//' ret
opt::option<int(*)(int)> make_none_option_function_pointer() {
    return opt::none;
}

//'[make_option_option_bool]
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
opt::option<opt::option<bool>> make_option_option_bool(bool x) {
    return x;
}

//'[make_none_option_option_bool]
//'@if $x64 & $windows & $clang
//' mov al, 3
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, 3
//' ret
opt::option<opt::option<bool>> make_none_option_option_bool() {
    return opt::none;
}

//'[make_option_option_option_bool]
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
opt::option<opt::option<opt::option<bool>>> make_option_option_option_bool(bool x) {
    return x;
}

//'[make_none_option_option_option_bool]
//'@if $x64 & $windows & $clang
//' mov al, 4
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, 4
//' ret
opt::option<opt::option<opt::option<bool>>> make_none_option_option_option_bool() {
    return opt::none;
}

//'[make_option_option_int32]
//'@if $x64 & $windows & $clang
//' mov ecx, ecx
//' mov rax, 4294967296
//' or rax, rcx
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, ecx
//' bts rax, 32
//' ret
opt::option<opt::option<int32_t>> make_option_option_int32(int32_t x) {
    return x;
}

//'[make_none_option_option_int32]
//'@if $x64 & $windows
//' mov rax, 8589934592
//' ret
opt::option<opt::option<int32_t>> make_none_option_option_int32() {
    return opt::none;
}

//'[make_option_int32_min]
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
opt::option<int32_t, opt::min> make_option_int32_min(int32_t x) {
    return x;
}

//'[make_none_option_int32_min]
//'@if $x64 & $windows
//' mov eax, -2147483648
//' ret
opt::option<int32_t, opt::min> make_none_option_int32_min() {
    return opt::none;
}

//'[make_option_uint8_min]
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
opt::option<uint8_t, opt::min> make_option_uint8_min(uint8_t x) {
    return x;
}

//'[make_none_option_uint8_min]
//'@if $x64 & $windows
//' xor eax, eax
//' ret
opt::option<uint8_t, opt::min> make_none_option_uint8_min() {
    return opt::none;
}

//'[make_option_int32_max]
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
opt::option<int32_t, opt::max> make_option_int32_max(int32_t x) {
    return x;
}

//'[make_none_option_int32_max]
//'@if $x64 & $windows
//' mov eax, 2147483647
//' ret
opt::option<int32_t, opt::max> make_none_option_int32_max() {
    return opt::none;
}

//'[make_option_uint32_max]
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
opt::option<uint32_t, opt::max> make_option_uint32_max(uint32_t x) {
    return x;
}

//'[make_none_option_uint32_max]
//'@if $x64 & $windows
//' mov eax, -1
//' ret
opt::option<uint32_t, opt::max> make_none_option_uint32_max() {
    return opt::none;
}

//'[make_option_uint64_max]
//'@if $x64 & $windows
//' mov rax, rcx
//' ret
opt::option<uint64_t, opt::max> make_option_uint64_max(uint64_t x) {
    return x;
}

//'[make_none_option_uint64_max]
//'@if $x64 & $windows
//' mov rax, -1
//' ret
opt::option<uint64_t, opt::max> make_none_option_uint64_max() {
    return opt::none;
}

//'[make_option_float_qnan]
//'@if $x64 & $windows
//' movd eax, xmm0
//' ret
opt::option<float, opt::qnan> make_option_float_qnan(float x) {
    return x;
}

//'[make_none_option_float_qnan]
//'@if $x64 & $windows
//' mov eax, -4137472
//' ret
opt::option<float, opt::qnan> make_none_option_float_qnan() {
    return opt::none;
}

//'[make_option_float_snan]
//'@if $x64 & $windows
//' movd eax, xmm0
//' ret
opt::option<float, opt::snan> make_option_float_snan(float x) {
    return x;
}

//'[make_none_option_float_snan]
//'@if $x64 & $windows
//' mov eax, -8331776
//' ret
opt::option<float, opt::snan> make_none_option_float_snan() {
    return opt::none;
}

//'[make_option_double_qnan]
//'@if $x64 & $windows
//' movq rax, xmm0
//' ret
opt::option<double, opt::qnan> make_option_double_qnan(double x) {
    return x;
}

//'[make_none_option_double_qnan]
//'@if $x64 & $windows
//' mov rax, -2006961797332992
//' ret
opt::option<double, opt::qnan> make_none_option_double_qnan() {
    return opt::none;
}

//'[make_option_double_snan]
//'@if $x64 & $windows
//' movq rax, xmm0
//' ret
opt::option<double, opt::snan> make_option_double_snan(double x) {
    return x;
}

//'[make_none_option_double_snan]
//'@if $x64 & $windows
//' mov rax, -4258761611018240
//' ret
opt::option<double, opt::snan> make_none_option_double_snan() {
    return opt::none;
}

//'[make_option_int32_niche_0]
//'@if $x64 & $windows
//' mov eax, ecx
//' ret
opt::option<int32_t, opt::niche<0>> make_option_int32_niche_0(int32_t x) {
    return x;
}

//'[make_none_option_int32_niche_0]
//'@if $x64 & $windows
//' xor eax, eax
//' ret
opt::option<int32_t, opt::niche<0>> make_none_option_int32_niche_0() {
    return opt::none;
}

//'[make_none_option_uint64_niche_0]
//'@if $x64 & $windows
//' xor eax, eax
//' ret
opt::option<uint64_t, opt::niche<0>> make_none_option_uint64_niche_0() {
    return opt::none;
}

//'[make_none_option_int32_niche_neg1]
//'@if $x64 & $windows
//' mov eax, -1
//' ret
opt::option<int32_t, opt::niche<-1>> make_none_option_int32_niche_neg1() {
    return opt::none;
}

//'[make_none_option_uint8_niche_123]
//'@if $x64 & $windows & $clang
//' mov al, 123
//' ret
//'@if $x64 & $windows & $gcc
//' mov eax, 123
//' ret
opt::option<uint8_t, opt::niche<123>> make_none_option_uint8_niche_123() {
    return opt::none;
}

struct Struct1 {
    int32_t a;
    float b;
};

//'[make_option_struct1]
//'@if $x64 & $windows
//' mov rax, rcx
//' ret
opt::option<Struct1, opt::member<&Struct1::b>> make_option_struct1(Struct1 x) {
    return x;
}

//'[make_none_option_struct1]
//'@if $x64 & $windows
//' mov rax, -35784705437597696
//' ret
opt::option<Struct1, opt::member<&Struct1::b>> make_none_option_struct1() {
    return opt::none;
}






//'[emplace_option_bool]
//'@if $x64 & $windows
//' mov [rcx], dl
//' ret
void emplace_option_bool(opt::option<bool>& x, bool y) {
    x.emplace(y);
}

//'[emplace_option_float]
//'@if $x64 & $windows
//' movss [rcx], xmm1
//' ret
void emplace_option_float(opt::option<float>& x, float y) {
    x.emplace(y);
}

//'[emplace_option_double]
//'@if $x64 & $windows
//' movsd [rcx], xmm1
//' ret
void emplace_option_double(opt::option<double>& x, double y) {
    x.emplace(y);
}

//'[emplace_option_uint64_max]
//'@if $x64 & $windows
//' mov [rcx], rdx
//' ret
void emplace_option_uint64_max(opt::option<uint64_t, opt::max>& x, uint64_t y) {
    x.emplace(y);
}

//'[emplace_option_struct1_member]
//'@if $x64 & $windows
//' mov [rcx], edx
//' movss [rcx + 4], xmm2
//' ret
void emplace_option_struct1_member(opt::option<Struct1, opt::member<&Struct1::b>>& x, int32_t a, float b) {
    x.emplace(Struct1{a, b});
}






//'[has_value_option_bool]
//'@if $x64 & $windows
//' cmp byte ptr [rcx], 2
//' setne al
//' ret
bool has_value_option_bool(const opt::option<bool>& x) {
    return x.has_value();
}

//'[has_value_option_float]
//'@if $x64 & $windows
//' cmp dword ptr [rcx], -8331776
//' setne al
//' ret
bool has_value_option_float(const opt::option<float>& x) {
    return x.has_value();
}

//'[has_value_option_double]
//'@if $x64 & $windows
//' mov rax, -4258761611018240
//' cmp [rcx], rax
//' setne al
//' ret
bool has_value_option_double(const opt::option<double>& x) {
    return x.has_value();
}

//'[has_value_option_pointer]
//'@if $x64 & $windows
//' mov rax, -9079256848778918938
//' cmp [rcx], rax
//' setne al
//' ret
bool has_value_option_pointer(const opt::option<void*>& x) {
    return x.has_value();
}

//'[has_value_option_int16_min]
//'@if $x64 & $windows & $clang
//' xor eax, eax
//' cmp ax, [rcx]
//' setno al
//' ret
//'@if $x64 & $windows & $gcc
//' cmp word ptr [rcx], -32768
//' setne al
//' ret
bool has_value_option_int16_min(const opt::option<int16_t, opt::min>& x) {
    return x.has_value();
}

//'[has_value_option_int32_min]
//'@if $x64 & $windows & $clang
//' xor eax, eax
//' cmp eax, [rcx]
//' setno al
//' ret
//'@if $x64 & $windows & $gcc
//' cmp dword ptr [rcx], -2147483648
//' setne al
//' ret
bool has_value_option_int32_min(const opt::option<int32_t, opt::min>& x) {
    return x.has_value();
}

//'[has_value_option_int64_min]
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
bool has_value_option_int64_min(const opt::option<int64_t, opt::min>& x) {
    return x.has_value();
}

//'[has_value_option_uint16_max]
//'@if $x64 & $windows
//' cmp word ptr [rcx], -1
//' setne al
//' ret
bool has_value_option_uint16_max(const opt::option<uint16_t, opt::max>& x) {
    return x.has_value();
}

//'[has_value_option_uint32_max]
//'@if $x64 & $windows
//' cmp dword ptr [rcx], -1
//' setne al
//' ret
bool has_value_option_uint32_max(const opt::option<uint32_t, opt::max>& x) {
    return x.has_value();
}

//'[has_value_option_uint64_max]
//'@if $x64 & $windows
//' cmp qword ptr [rcx], -1
//' setne al
//' ret
bool has_value_option_uint64_max(const opt::option<uint64_t, opt::max>& x) {
    return x.has_value();
}

//'[has_value_option_uint16_niche_234]
//'@if $x64 & $windows
//' cmp word ptr [rcx], 234
//' setne al
//' ret
bool has_value_option_uint16_niche_234(const opt::option<uint16_t, opt::niche<234>>& x) {
    return x.has_value();
}

//'[has_value_option_int32_niche_neg1]
//'@if $x64 & $windows
//' cmp dword ptr [rcx], -1
//' setne al
//' ret
bool has_value_option_int32_niche_neg1(const opt::option<int32_t, opt::niche<-1>>& x) {
    return x.has_value();
}

//'[has_value_option_struct1_member]
//'@if $x64 & $windows
//' cmp dword ptr [rcx + 4], -8331776
//' setne al
//' ret
bool has_value_option_struct1_member(const opt::option<Struct1, opt::member<&Struct1::b>>& x) {
    return x.has_value();
}

struct Struct2 {
    uint64_t a;
    double b;
};

//'[has_value_option_struct2_member]
//'@if $x64 & $windows
//' mov rax, -4258761611018240
//' cmp [rcx + 8], rax
//' setne al
//' ret
bool has_value_option_struct2_member(const opt::option<Struct2, opt::member<&Struct2::b>>& x) {
    return x.has_value();
}









//'[swap_option_bool]
//'@if $x64 & $windows
//' movzx eax, [rcx]
//' movzx r8d, [rdx]
//' mov [rcx], r8b
//' mov [rdx], al
//' ret
void swap_option_bool(opt::option<bool>& x, opt::option<bool>& y) {
    x.swap(y);
}

//'[swap_option_float]
//'@if $x64 & $windows
//' mov eax, [rcx]
//' mov r8d, [rdx]
//' mov [rcx], r8d
//' mov [rdx], eax
//' ret
void swap_option_float(opt::option<float>& x, opt::option<float>& y) {
    x.swap(y);
}

//'[swap_option_double]
//'@if $x64 & $windows
//' mov rax, [rcx]
//' mov r8, [rdx]
//' mov [rcx], r8
//' mov [rdx], rax
//' ret
void swap_option_double(opt::option<double>& x, opt::option<double>& y) {
    x.swap(y);
}

//'[swap_option_uint64_max]
//'@if $x64 & $windows
//' mov rax, [rcx]
//' mov r8, [rdx]
//' mov [rcx], r8
//' mov [rdx], rax
//' ret
void swap_option_uint64_max(opt::option<uint64_t, opt::max>& x, opt::option<uint64_t, opt::max>& y) {
    x.swap(y);
}

//'[swap_option_int64_min]
//'@if $x64 & $windows
//' mov rax, [rcx]
//' mov r8, [rdx]
//' mov [rcx], r8
//' mov [rdx], rax
//' ret
void swap_option_int64_min(opt::option<int64_t, opt::min>& x, opt::option<int64_t, opt::min>& y) {
    x.swap(y);
}

















//'[equal_option_bool]
//'@if $x64 & $windows & $clang
//' movzx eax, [rdx]
//' cmp al, [rcx]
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
bool equal_option_bool(const opt::option<bool>& x, const opt::option<bool>& y) {
    return x == y;
}

//'[equal_option_float]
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
bool equal_option_float(const opt::option<float>& x, const opt::option<float>& y) {
    return x == y;
}

//'[equal_option_double]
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
bool equal_option_double(const opt::option<double>& x, const opt::option<double>& y) {
    return x == y;
}

//'[equal_option_pointer]
//'@if $x64 & $windows & $clang
//' mov rax, [rdx]
//' cmp rax, [rcx]
//' sete al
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
bool equal_option_pointer(const opt::option<void*>& x, const opt::option<void*>& y) {
    return x == y;
}

//'[equal_option_int32_min]
//'@if $x64 & $windows & $clang
//' cmp edx, [rcx]
//' sete al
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
bool equal_option_int32_min(const opt::option<int32_t, opt::min>& x, const opt::option<int32_t, opt::min> y) {
    return x == y;
}

//'[equal_option_int64_min]
//'@if $x64 & $windows & $clang
//' cmp rdx, [rcx]
//' sete al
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
bool equal_option_int64_min(const opt::option<int64_t, opt::min>& x, const opt::option<int64_t, opt::min> y) {
    return x == y;
}

//'[equal_with_t_option_bool]
//'@if $x64 & $windows & $clang
//' movzx eax, [rcx]
//' cmp al, 2
//' setne cl
//' cmp al, [rdx]
//' sete al
//' and al, cl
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
bool equal_with_t_option_bool(const opt::option<bool>& x, const bool& y) {
    return x == y;
}


//'[equal_with_t_option_float]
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
bool equal_with_t_option_float(const opt::option<float>& x, const float& y) {
    return x == y;
}

//'[equal_with_t_option_double]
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
bool equal_with_t_option_double(const opt::option<double>& x, const double& y) {
    return x == y;
}

//'[equal_with_t_option_int32_min]
//'@if $x64 & $windows & $clang
//' mov eax, [rcx]
//' mov ecx, eax
//' neg ecx
//' setno cl
//' cmp eax, [rdx]
//' sete al
//' and al, cl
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
bool equal_with_t_option_int32_min(const opt::option<int32_t, opt::min>& x, const int32_t& y) {
    return x == y;
}

//'[equal_with_t_option_int64_min]
//'@if $x64 & $windows & $clang
//' mov rax, [rcx]
//' mov rcx, rax
//' neg rcx
//' setno cl
//' cmp rax, [rdx]
//' sete al
//' and al, cl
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
bool equal_with_t_option_int64_min(const opt::option<int64_t, opt::min>& x, const int64_t& y) {
    return x == y;
}

//'[equal_with_t_option_uint32_max]
//'@if $x64 & $windows & $clang
//' mov eax, [rcx]
//' cmp eax, -1
//' setne cl
//' cmp eax, [rdx]
//' sete al
//' and al, cl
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
bool equal_with_t_option_uint32_max(const opt::option<uint32_t, opt::max>& x, const uint32_t& y) {
    return x == y;
}

//'[equal_with_t_option_uint64_max]
//'@if $x64 & $windows & $clang
//' mov rax, [rcx]
//' cmp rax, -1
//' setne cl
//' cmp rax, [rdx]
//' sete al
//' and al, cl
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
bool equal_with_t_option_uint64_max(const opt::option<uint64_t, opt::max>& x, const uint64_t& y) {
    return x == y;
}

//'[equal_option_option_bool_with_option_bool]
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
bool equal_option_option_bool_with_option_bool(const opt::option<opt::option<bool>>& x, const opt::option<bool>& y) {
    return x == y;
}

//'[equal_option_option_bool_with_bool]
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
bool equal_option_option_bool_with_bool(const opt::option<opt::option<bool>>& x, const bool& y) {
    return x == y;
}

//'[equal_option_option_float_with_option_float]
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
bool equal_option_option_float_with_option_float(const opt::option<opt::option<float>>& x, const opt::option<float>& y) {
    return x == y;
}

//'[equal_option_option_float_with_float]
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
bool equal_option_option_float_with_float(const opt::option<opt::option<float>>& x, const float& y) {
    return x == y;
}

//'[equal_option_option_double_with_option_double]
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
bool equal_option_option_double_with_option_double(const opt::option<opt::option<double>>& x, const opt::option<double>& y) {
    return x == y;
}

//'[equal_option_option_double_with_double]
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
bool equal_option_option_double_with_double(const opt::option<opt::option<double>>& x, const double& y) {
    return x == y;
}

//'[equal_option_option_pointer_with_option_pointer]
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
bool equal_option_option_pointer_with_option_pointer(const opt::option<opt::option<void*>>& x, const opt::option<void*>& y) {
    return x == y;
}

//'[equal_option_option_pointer_with_pointer]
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
bool equal_option_option_pointer_with_pointer(const opt::option<opt::option<void*>>& x, const void*& y) {
    return x == y;
}

//'[equal_option_option_int64_min_with_option_int64_min]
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
bool equal_option_option_int64_min_with_option_int64_min(const opt::option<opt::option<int64_t, opt::min>>& x, const opt::option<int64_t, opt::min>& y) {
    return x == y;
}

//'[equal_option_option_int64_min_with_int64]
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
bool equal_option_option_int64_min_with_int64(const opt::option<opt::option<int64_t, opt::min>>& x, const int64_t& y) {
    return x == y;
}
