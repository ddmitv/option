// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#pragma once

#include <opt/details/preprocessor.hpp>

#if OPTION_CXX_VER > 202002L && __has_include(<stdfloat>)
    #include <stdfloat>
#endif

enum class fp_kind { fixed, bfloat16, float128 };

template<typename Fn>
void for_each_fp_type([[maybe_unused]] const Fn& fn) {
    using enum fp_kind;

#if defined(__FLT16_MANT_DIG__) && __FLT16_MANT_DIG__ == 11 && __FLT16_MAX_EXP__ == 16 && !(OPTION_GCC && OPTION_ARM64 && __GNUC__ < 13)
    fn.template operator()<_Float16, fixed>();
#endif
#if (OPTION_GCC && __GNUC__ >= 13 && defined(__BFLT16_MANT_DIG__)) || (OPTION_CLANG && __clang_major__ >= 17 && (OPTION_X64 || OPTION_ARM64 || (defined(__i386__) && defined(__SSE2__))))
    fn.template operator()<__bf16, bfloat16>();
#endif
#if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT32_MANT_DIG__) && __FLT32_MANT_DIG__ == 24 && __FLT32_MAX_EXP__ == 128
    fn.template operator()<_Float32, fixed>();
#endif
#if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT64_MANT_DIG__) && __FLT64_MANT_DIG__ == 53 && __FLT64_MAX_EXP__ == 1024
    fn.template operator()<_Float64, fixed>();
#endif
#if !defined(__mips__) || defined(__mips_nan2008)
    #if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT128_MANT_DIG__) && __FLT128_MANT_DIG__ == 113 && __FLT128_MAX_EXP__ == 16384
    fn.template operator()<_Float128, fixed>();
    #endif
    #if defined(__SIZEOF_FLOAT128__)
    fn.template operator()<__float128, float128>();
    #endif
#endif
#if OPTION_GCC && defined(__SIZEOF_FLOAT80__) && (OPTION_X64 || defined(__i386__))
    fn.template operator()<__float80, float128>();
#endif
#ifdef __STDCPP_FLOAT16_T__
    fn.template operator()<std::float16_t, fixed>();
#endif
#ifdef __STDCPP_FLOAT32_T__
    fn.template operator()<std::float32_t, fixed>();
#endif
#ifdef __STDCPP_FLOAT64_T__
    fn.template operator()<std::float64_t, fixed>();
#endif
#if defined(__STDCPP_FLOAT128_T__) && (!defined(__mips__) || defined(__mips_nan2008))
    fn.template operator()<std::float128_t, fixed>();
#endif
#ifdef __STDCPP_BFLOAT16_T__
    fn.template operator()<std::bfloat16_t, bfloat16>();
#endif
}
