#pragma once

#include <cstddef> // size_t
#include <opt/details/preprocessor.hpp>

// Before Clang 23, TySan propagated shadow types through memcpy, which could make later typed reads report false aliasing violations
// see https://github.com/llvm/llvm-project/issues/122934 and https://github.com/llvm/llvm-project/pull/199958
#if OPTION_HAS_FEATURE(type_sanitizer) && __clang_major__ < 23
    #if __has_include(<sanitizer/tysan_interface.h>)
        // see https://github.com/llvm/llvm-project/blob/54bfab88f86b57e63ada99cedf7ad7641fc71ee1/compiler-rt/include/sanitizer/tysan_interface.h
        #include <sanitizer/tysan_interface.h>
        #define OPTION_TYSAN_SET_TYPE_UNKNOWN(addr, size) ::__tysan_set_type_unknown(addr, size)
    #else
        // LLVM 20-22 export this symbol without a public header
        extern "C" void tysan_set_type_unknown(const void* addr, size_t size);
        #define OPTION_TYSAN_SET_TYPE_UNKNOWN(addr, size) ::tysan_set_type_unknown(addr, size)
    #endif
#else
    #define OPTION_TYSAN_SET_TYPE_UNKNOWN(addr, size) void()
#endif
