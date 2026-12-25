// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#pragma once

#ifdef __INTEL_COMPILER
    #define OPTION_CLANG 0
    #define OPTION_GCC   0
    #define OPTION_MSVC  0
    #define OPTION_ICC 1
#elif defined(_MSC_VER)
    #ifdef __clang__
        // clang with msvc frontend
        #define OPTION_CLANG 1
    #else
        #define OPTION_CLANG 0
    #endif
    #define OPTION_GCC   0
    #define OPTION_MSVC  1
    #define OPTION_ICC 0
#elif defined(__clang__)
    #define OPTION_CLANG 1
    #define OPTION_GCC   0
    #define OPTION_MSVC  0
    #define OPTION_ICC 0
#elif defined(__GNUC__) || defined(__GNUG__)
    #define OPTION_CLANG 0
    #define OPTION_GCC   1
    #define OPTION_MSVC  0
    #define OPTION_ICC 0
#else
    #define OPTION_CLANG 0
    #define OPTION_GCC   0
    #define OPTION_MSVC  0
    #define OPTION_ICC 0
#endif

#if defined(__aarch64__) || defined(__arm64__) || defined(_M_ARM64) || defined(_M_ARM64EC)
    #define OPTION_ARM64 1
    #define OPTION_X64 0
#elif defined(__x86_64__) || defined(__amd64__) || defined(_M_X64) || defined(_M_AMD64)
    #define OPTION_ARM64 0
    #define OPTION_X64 1
#else
    #define OPTION_ARM64 0
    #define OPTION_X64 0
#endif

#ifdef __SIZEOF_POINTER__
    #define OPTION_SIZEOF_POINTER __SIZEOF_POINTER__
#elif defined(_WIN64) || defined(__LP64__) || defined(_LP64)
    #define OPTION_SIZEOF_POINTER 8
#elif defined(_WIN32) || defined(__ILP32__)
    #define OPTION_SIZEOF_POINTER 4
#else
    #define OPTION_SIZEOF_POINTER 0
#endif

#if OPTION_CLANG && !OPTION_ICC
    #define OPTION_PRAGMA_TO_STR(x) _Pragma(#x)
    #define OPTION_CLANG_SUPPRESS_WARNING_PUSH _Pragma("clang diagnostic push")
    #define OPTION_CLANG_SUPPRESS_WARNING(w) OPTION_PRAGMA_TO_STR(clang diagnostic ignored w)
    #define OPTION_CLANG_SUPPRESS_WARNING_POP _Pragma("clang diagnostic pop")
#else
    #define OPTION_CLANG_SUPPRESS_WARNING_PUSH
    #define OPTION_CLANG_SUPPRESS_WARNING(w)
    #define OPTION_CLANG_SUPPRESS_WARNING_POP
#endif

#if OPTION_GCC
    #define OPTION_PRAGMA_TO_STR(x) _Pragma(#x)
    #define OPTION_GCC_SUPPRESS_WARNING_PUSH _Pragma("GCC diagnostic push")
    #define OPTION_GCC_SUPPRESS_WARNING(w) OPTION_PRAGMA_TO_STR(GCC diagnostic ignored w)
    #define OPTION_GCC_SUPPRESS_WARNING_POP _Pragma("GCC diagnostic pop")
#else
    #define OPTION_GCC_SUPPRESS_WARNING_PUSH
    #define OPTION_GCC_SUPPRESS_WARNING(w)
    #define OPTION_GCC_SUPPRESS_WARNING_POP
#endif

#if OPTION_MSVC
    #define OPTION_MSVC_SUPPRESS_WARNING_PUSH __pragma(warning(push))
    #define OPTION_MSVC_SUPPRESS_WARNING(w) __pragma(warning(disable : w)) // NOLINT(bugprone-macro-parentheses)
    #define OPTION_MSVC_SUPPRESS_WARNING_POP __pragma(warning(pop))
#else
    #define OPTION_MSVC_SUPPRESS_WARNING_PUSH
    #define OPTION_MSVC_SUPPRESS_WARNING(w)
    #define OPTION_MSVC_SUPPRESS_WARNING_POP
    #define OPTION_MSVC_SUPPRESS_WARNING_WITH_PUSH(w)
#endif

#define OPTION_SUPPRESS_COMMON_WARNINGS_PUSH \
    OPTION_MSVC_SUPPRESS_WARNING_PUSH \
    OPTION_MSVC_SUPPRESS_WARNING(4514 /* 'function' : unreferenced inline function has been removed */) \
    OPTION_MSVC_SUPPRESS_WARNING(4582 /* 'type' : constructor is not implicitly called */) \
    OPTION_MSVC_SUPPRESS_WARNING(4583 /* 'type' : destructor is not implicitly called */) \
    OPTION_MSVC_SUPPRESS_WARNING(4625 /* 'derived class' : copy constructor was implicitly defined as deleted because a base class copy constructor is inaccessible or deleted */) \
    OPTION_MSVC_SUPPRESS_WARNING(4626 /* 'derived class' : assignment operator was implicitly defined as deleted because a base class assignment operator is inaccessible or deleted */) \
    OPTION_MSVC_SUPPRESS_WARNING(4702 /* unreachable code */) \
    OPTION_MSVC_SUPPRESS_WARNING(4820 /* 'bytes' bytes padding added after construct 'member_name' */) \
    OPTION_MSVC_SUPPRESS_WARNING(5026 /* 'type' : move constructor was implicitly defined as deleted */) \
    OPTION_MSVC_SUPPRESS_WARNING(5027 /* 'type' : move assignment operator was implicitly defined as deleted */) \
    OPTION_MSVC_SUPPRESS_WARNING(4643 /* Forward declaring 'identifier' in namespace std is not permitted by the C++ Standard. */) \
    OPTION_CLANG_SUPPRESS_WARNING_PUSH \
    OPTION_CLANG_SUPPRESS_WARNING("-Wunknown-warning-option") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wc++98-compat") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wc++98-compat-pedantic") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wpre-c++17-compat") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wpre-c++20-compat") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wpadded") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wc++98-compat-bind-to-temporary-copy") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wshadow-field-in-constructor") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wbitwise-instead-of-logical") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wweak-vtables") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wlifetime-safety-suggestions") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wlifetime-safety-lifetimebound-violation") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wunsafe-buffer-usage-in-libc-call") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wunsafe-buffer-usage") \
    OPTION_CLANG_SUPPRESS_WARNING("-Wunknown-sanitizers") \
    OPTION_GCC_SUPPRESS_WARNING_PUSH \
    OPTION_GCC_SUPPRESS_WARNING("-Wshadow") \
    /* GCC checks this after inlining and scalar replacement, so for trivially-copyable T it cannot correlate `engaged` with payload initialization and reports guarded reads of an empty option's never-written payload as maybe-uninitialized at -O2+ */ \
    OPTION_GCC_SUPPRESS_WARNING("-Wmaybe-uninitialized") \
    OPTION_GCC_SUPPRESS_WARNING("-Wuninitialized") /* TODO: try to remove -Wmaybe-uninitialized and -Wuninitialized warning suppressions */

#define OPTION_SUPPRESS_COMMON_WARNINGS_POP \
    OPTION_MSVC_SUPPRESS_WARNING_POP \
    OPTION_CLANG_SUPPRESS_WARNING_POP \
    OPTION_GCC_SUPPRESS_WARNING_POP

OPTION_SUPPRESS_COMMON_WARNINGS_PUSH

#ifdef _MSVC_LANG
    #if _MSVC_LANG > __cplusplus
        #define OPTION_CXX_VER _MSVC_LANG
    #else
        #define OPTION_CXX_VER __cplusplus
    #endif
#else
    #define OPTION_CXX_VER __cplusplus
#endif

#if OPTION_CXX_VER >= 202002L
    #define OPTION_IS_CXX20 1
#else
    #define OPTION_IS_CXX20 0
#endif

#ifdef __has_attribute
    #define OPTION_HAS_ATTRIBUTE(x) __has_attribute(x)
#else
    #define OPTION_HAS_ATTRIBUTE(x) (0)
#endif

#ifdef __has_cpp_attribute
    #define OPTION_HAS_CPP_ATTRIBUTE(x) __has_cpp_attribute(x)
#else
    #define OPTION_HAS_CPP_ATTRIBUTE(x) (0)
#endif

#ifdef __has_builtin
    #ifdef __is_identifier
        // Intel and older Clang require !__is_identifier for some built-ins:
        #define OPTION_HAS_BUILTIN(x) (__has_builtin(x) || !__is_identifier(x))
    #else
        #define OPTION_HAS_BUILTIN(x) __has_builtin(x)
    #endif
#else
    #define OPTION_HAS_BUILTIN(x) (0)
#endif

#ifdef __has_feature
    #define OPTION_HAS_FEATURE(x) __has_feature(x)
#else
    #define OPTION_HAS_FEATURE(x) (0)
#endif

#if OPTION_HAS_CPP_ATTRIBUTE(msvc::lifetimebound)
    #define OPTION_LIFETIMEBOUND [[msvc::lifetimebound]]
#elif OPTION_HAS_CPP_ATTRIBUTE(clang::lifetimebound)
    // https://clang.llvm.org/docs/LifetimeSafety.html#lifetimebound
    // https://clang.llvm.org/docs/AttributeReference.html#lifetimebound
    #define OPTION_LIFETIMEBOUND [[clang::lifetimebound]]
#else
    #define OPTION_LIFETIMEBOUND
#endif

// Some GCC's builtins are explicitly disallowed to be used outside of standard library code so we had to use the <type_traits> equivalent instead
#if (OPTION_HAS_BUILTIN(__is_trivially_destructible) && !OPTION_GCC) || OPTION_MSVC
    #define OPTION_IS_TRIVIALLY_DESTRUCTIBLE(x) __is_trivially_destructible(x)
#else
    #define OPTION_IS_TRIVIALLY_DESTRUCTIBLE(x) ::std::is_trivially_destructible_v<x>
#endif

#if (OPTION_HAS_BUILTIN(__is_trivially_constructible) && !OPTION_GCC) || OPTION_MSVC
    #define OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(...) __is_trivially_constructible(__VA_ARGS__)
#else
    #define OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(...) ::std::is_trivially_constructible_v<__VA_ARGS__>
#endif

// Do not use the macro for function return type (gcc will produce an error due to name mangling), use OPTION_RETURN_REMOVE_CV instead
#if OPTION_HAS_BUILTIN(__remove_cv)
    #define OPTION_REMOVE_CV(x) __remove_cv(x)
#else
    #define OPTION_REMOVE_CV(x) ::std::remove_cv_t<x>
#endif

// Use the macro for function return types
#if OPTION_HAS_BUILTIN(__remove_cv) && !OPTION_GCC
    #define OPTION_RETURN_REMOVE_CV(x) __remove_cv(x)
#else
    #define OPTION_RETURN_REMOVE_CV(x) ::std::remove_cv_t<x>
#endif

#if (OPTION_HAS_BUILTIN(__is_constructible) && !OPTION_GCC) || OPTION_MSVC
    #define OPTION_IS_CONSTRUCTIBLE(...) __is_constructible(__VA_ARGS__)
#else
    #define OPTION_IS_CONSTRUCTIBLE(...) ::std::is_constructible_v<__VA_ARGS__>
#endif

#if OPTION_HAS_BUILTIN(__is_nothrow_constructible) || OPTION_MSVC
    #define OPTION_IS_NOTHROW_CONSTRUCTIBLE(...) __is_nothrow_constructible(__VA_ARGS__)
#else
    #define OPTION_IS_NOTHROW_CONSTRUCTIBLE(...) ::std::is_nothrow_constructible_v<__VA_ARGS__>
#endif

#if (OPTION_HAS_BUILTIN(__is_assignable) && !OPTION_GCC) || OPTION_MSVC
    #define OPTION_IS_ASSIGNABLE(...) __is_assignable(__VA_ARGS__)
#else
    #define OPTION_IS_ASSIGNABLE(...) ::std::is_assignable_v<__VA_ARGS__>
#endif

#if (OPTION_HAS_BUILTIN(__is_trivially_assignable) && !OPTION_GCC) || OPTION_MSVC
    #define OPTION_IS_TRIVIALLY_ASSIGNABLE(...) __is_trivially_assignable(__VA_ARGS__)
#else
    #define OPTION_IS_TRIVIALLY_ASSIGNABLE(...) ::std::is_trivially_assignable_v<__VA_ARGS__>
#endif

#if OPTION_HAS_BUILTIN(__is_nothrow_assignable) || OPTION_MSVC
    #define OPTION_IS_NOTHROW_ASSIGNABLE(...) __is_nothrow_assignable(__VA_ARGS__)
#else
    #define OPTION_IS_NOTHROW_ASSIGNABLE(...) ::std::is_nothrow_assignable_v<__VA_ARGS__>
#endif

#if OPTION_HAS_BUILTIN(__is_convertible)
    #define OPTION_IS_CONVERTIBLE(...) __is_convertible(__VA_ARGS__)
#elif OPTION_MSVC
    #define OPTION_IS_CONVERTIBLE(...) __is_convertible_to(__VA_ARGS__)
#else
    #define OPTION_IS_CONVERTIBLE(...) ::std::is_convertible_v<__VA_ARGS__>
#endif

#if OPTION_HAS_BUILTIN(__is_same)
    #define OPTION_IS_SAME(...) __is_same(__VA_ARGS__)
#else
    #define OPTION_IS_SAME(...) ::std::is_same_v<__VA_ARGS__>
#endif

#if OPTION_HAS_BUILTIN(__remove_cvref)
    #define OPTION_REMOVE_CVREF(x) __remove_cvref(x)
#else
    #define OPTION_REMOVE_CVREF(x) ::std::remove_cvref_t<x>
#endif

// Clang before 19 misparses reversible type-trait builtins when libstdc++ declares class templates with the same names (see https://github.com/llvm/llvm-project/issues/95598)
#if OPTION_HAS_BUILTIN(__is_scalar) && (!OPTION_CLANG || __clang_major__ >= 19)
    #define OPTION_IS_SCALAR(x) __is_scalar(x)
#else
    #define OPTION_IS_SCALAR(x) ::std::is_scalar_v<x>
#endif

#if OPTION_HAS_BUILTIN(__decay)
    #define OPTION_DECAY(x) __decay(x)
#else
    #define OPTION_DECAY(x) ::std::decay_t<x>
#endif

#if OPTION_HAS_BUILTIN(__is_integral)
    #define OPTION_IS_INTEGRAL(x) __is_integral(x)
#else
    #define OPTION_IS_INTEGRAL(x) ::std::is_integral_v<x>
#endif

#if OPTION_HAS_BUILTIN(__is_trivially_copyable) || OPTION_MSVC
    #define OPTION_IS_TRIVIALLY_COPYABLE(x) __is_trivially_copyable(x)
#else
    #define OPTION_IS_TRIVIALLY_COPYABLE(x) ::std::is_trivially_copyable_v<x>
#endif

#if OPTION_HAS_BUILTIN(__builtin_addressof) || OPTION_MSVC
    #define OPTION_ADDRESSOF(x) __builtin_addressof(x)
#else
    #define OPTION_ADDRESSOF(x) ::std::addressof(x)
#endif

#if OPTION_HAS_BUILTIN(__is_volatile)
    #define OPTION_IS_VOLATILE(x) __is_volatile(x)
#else
    #define OPTION_IS_VOLATILE(x) ::std::is_volatile_v<x>
#endif

#if OPTION_HAS_BUILTIN(__is_array)
    #define OPTION_IS_ARRAY(x) __is_array(x)
#else
    #define OPTION_IS_ARRAY(x) ::std::is_array_v<x>
#endif

#if OPTION_HAS_BUILTIN(__is_object)
    #define OPTION_IS_OBJECT(x) __is_object(x)
#else
    #define OPTION_IS_OBJECT(x) ::std::is_object_v<x>
#endif

#if OPTION_HAS_BUILTIN(__is_class) || OPTION_MSVC
    #define OPTION_IS_CLASS(x) __is_class(x)
#else
    #define OPTION_IS_CLASS(x) ::std::is_class_v<x>
#endif

#if OPTION_HAS_BUILTIN(__is_union) || OPTION_MSVC
    #define OPTION_IS_UNION(x) __is_union(x)
#else
    #define OPTION_IS_UNION(x) ::std::is_union_v<x>
#endif

// Use the standard trait on affected Clang versions (see the LLVM issue at OPTION_IS_SCALAR)
#if OPTION_HAS_BUILTIN(__is_pointer) && (!OPTION_CLANG || __clang_major__ >= 19)
    #define OPTION_IS_POINTER(x) __is_pointer(x)
#else
    #define OPTION_IS_POINTER(x) ::std::is_pointer_v<x>
#endif

#if OPTION_HAS_BUILTIN(__is_destructible) || OPTION_MSVC
    #define OPTION_IS_DESTRUCTIBLE(x) __is_destructible(x)
#else
    #define OPTION_IS_DESTRUCTIBLE(x) ::std::is_destructible_v<x>
#endif

#if OPTION_HAS_BUILTIN(__builtin_bit_cast) || (OPTION_MSVC && _MSC_VER >= 1930 /*VS 2022 and greater*/)
    #define OPTION_BIT_CAST(t, x) __builtin_bit_cast(t, x)
#else
    #define OPTION_BIT_CAST(t, x) ::std::bit_cast<t>(x)
#endif

#if OPTION_HAS_BUILTIN(__builtin_is_constant_evaluated) || (OPTION_MSVC && _MSC_VER >= 1925 /*VS 2019 version 16.5*/)
    #define OPTION_IS_CONSTANT_EVALUATED() __builtin_is_constant_evaluated()
#else
    #define OPTION_IS_CONSTANT_EVALUATED() ::std::is_constant_evaluated()
#endif

// require if consteval to also be available since you're usually need both to do something useful
#if OPTION_HAS_BUILTIN(__builtin_is_within_lifetime) && defined(__cpp_if_consteval) && __cpp_if_consteval >= 202106L
    #define OPTION_IS_WITHIN_LIFETIME(x) __builtin_is_within_lifetime(x)
#elif defined(__cpp_lib_is_within_lifetime) && __cpp_lib_is_within_lifetime >= 202306L
    #define OPTION_IS_WITHIN_LIFETIME(x) ::std::is_within_lifetime(x) // <type_traits>
#else
    #undef OPTION_IS_WITHIN_LIFETIME
#endif
// experimental (turned off)
#undef OPTION_IS_WITHIN_LIFETIME

#ifndef OPTION_CONSUMED_ANNOTATION_CHECKING
    #define OPTION_CONSUMED_ANNOTATION_CHECKING 0
#endif

// https://clang.llvm.org/docs/AttributeReference.html#consumed-annotation-checking
#if OPTION_CONSUMED_ANNOTATION_CHECKING \
    && OPTION_HAS_CPP_ATTRIBUTE(clang::consumable) && OPTION_HAS_CPP_ATTRIBUTE(clang::callable_when) \
    && OPTION_HAS_CPP_ATTRIBUTE(clang::param_typestate) && OPTION_HAS_CPP_ATTRIBUTE(clang::return_typestate) \
    && OPTION_HAS_CPP_ATTRIBUTE(clang::set_typestate) && OPTION_HAS_CPP_ATTRIBUTE(clang::test_typestate)

    #define OPTION_CONSUMABLE(...) [[clang::consumable(__VA_ARGS__)]]
    #define OPTION_CALLABLE_WHEN(...) [[clang::callable_when(__VA_ARGS__)]]
    #define OPTION_PARAM_TYPESTATE(...) [[clang::param_typestate(__VA_ARGS__)]]
    #define OPTION_RETURN_TYPESTATE(...) [[clang::return_typestate(__VA_ARGS__)]]
    #define OPTION_SET_TYPESTATE(...) [[clang::set_typestate(__VA_ARGS__)]]
    #define OPTION_TEST_TYPESTATE(...) [[clang::test_typestate(__VA_ARGS__)]]
#else
    #define OPTION_CONSUMABLE(...)
    #define OPTION_CALLABLE_WHEN(...)
    #define OPTION_PARAM_TYPESTATE(...)
    #define OPTION_RETURN_TYPESTATE(...)
    #define OPTION_SET_TYPESTATE(...)
    #define OPTION_TEST_TYPESTATE(...)
#endif

#ifndef OPTION_DEBUG_BREAK
    #if OPTION_HAS_BUILTIN(__builtin_debugtrap) || OPTION_CLANG
        // https://clang.llvm.org/docs/LanguageExtensions.html#builtin-debugtrap
        #define OPTION_DEBUG_BREAK __builtin_debugtrap()
    #elif OPTION_MSVC
        // https://learn.microsoft.com/cpp/intrinsics/debugbreak
        #define OPTION_DEBUG_BREAK __debugbreak()
    #elif OPTION_HAS_BUILTIN(__builtin_trap) || OPTION_GCC
        // https://gcc.gnu.org/onlinedocs/gcc/Other-Builtins.html#index-_005f_005fbuiltin_005ftrap
        #define OPTION_DEBUG_BREAK __builtin_trap()
    #else
        #include <csignal>
        #include <cstdlib>
        #ifdef SIGTRAP
            #define OPTION_DEBUG_BREAK (::std::raise(SIGTRAP), ::std::abort())
        #else
            #define OPTION_DEBUG_BREAK (::std::raise(SIGABRT), ::std::abort())
        #endif
    #endif
#endif

// clang <=18 reported that [[assume]] attribute existed but not emitted the @llvm.assume IR, so we firstly check for clang and use __builtin_assume
#if OPTION_CLANG
    // https://clang.llvm.org/docs/LanguageExtensions.html#builtin-assume
    #define OPTION_ASSUME(expr) __builtin_assume(expr)
#elif OPTION_GCC && __GNUC__ >= 13
    // https://gcc.gnu.org/onlinedocs/gcc-15.1.0/gcc/Statement-Attributes.html#index-assume-statement-attribute
    #define OPTION_ASSUME(expr) __attribute__((__assume__(expr)))
#elif OPTION_GCC
    // https://gcc.gnu.org/onlinedocs/gcc/Other-Builtins.html#index-_005f_005fbuiltin_005funreachable
    #define OPTION_ASSUME(expr) if (expr) {} else __builtin_unreachable()
#elif OPTION_HAS_CPP_ATTRIBUTE(assume)
    // https://en.cppreference.com/cpp/language/attributes/assume
    #define OPTION_ASSUME(expr) [[assume(expr)]]
#elif OPTION_MSVC
    // https://learn.microsoft.com/cpp/intrinsics/assume
    #define OPTION_ASSUME(expr) __assume(expr)
#else
    #define OPTION_ASSUME(expr) // noop
#endif

#ifndef OPTION_VERIFY
    #ifndef NDEBUG
        #include <cstdio>
        #define OPTION_VERIFY(expr, msg) \
            ((expr) ? void() : (\
                void(::std::fprintf(stderr, "%s:%d: assertion '%s' failed: %s\n", __FILE__, __LINE__, #expr, msg)), \
                void(::std::fflush(stderr)), \
                void(OPTION_DEBUG_BREAK) \
            ))
    #else
        // evaluate expr outside of OPTION_ASSUME since it could have side effects (and produce -Wassume warning)
        #define OPTION_VERIFY(expr, msg) \
            do { \
                [[maybe_unused]] const auto _option_verify_result_ = expr; \
                OPTION_ASSUME(_option_verify_result_); \
            } while (false)
    #endif
#endif

// Observers can reset shadow state under older TySan, so those calls must not be treated as pure.
#if OPTION_HAS_CPP_ATTRIBUTE(gnu::pure) && !(OPTION_HAS_FEATURE(type_sanitizer) && __clang_major__ < 23)
    // https://gcc.gnu.org/onlinedocs/gcc/Common-Attributes.html#index-pure
    #define OPTION_PURE [[gnu::pure]]
#else
    // no alternative for msvc
    #define OPTION_PURE
#endif

#if OPTION_HAS_CPP_ATTRIBUTE(gnu::no_sanitize)
    // https://gcc.gnu.org/onlinedocs/gcc/Common-Attributes.html#index-no_005fsanitize-function-attribute
    #define OPTION_NO_SANITIZE(...) [[gnu::no_sanitize(__VA_ARGS__)]]
#elif OPTION_HAS_ATTRIBUTE(no_sanitize)
    #define OPTION_NO_SANITIZE(...) __attribute__((no_sanitize(__VA_ARGS__)))
#else
    #define OPTION_NO_SANITIZE(...)
#endif

// https://clang.llvm.org/docs/TypeSanitizer.html
#if OPTION_HAS_FEATURE(type_sanitizer)
    #define OPTION_NO_SANITIZE_TYPE OPTION_NO_SANITIZE("type")
#else
    #define OPTION_NO_SANITIZE_TYPE
#endif

// https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html (see unsigned-integer-overflow)
// separate macro because gcc doesn't accept "unsigned-integer-overflow" in no_sanitize attribute
#if OPTION_CLANG
    #define OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW OPTION_NO_SANITIZE("unsigned-integer-overflow")
#else
    #define OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
#endif

// see https://github.com/microsoft/STL/issues/5315, https://github.com/microsoft/STL/pull/5318
#define OPTION_DESTRUCTOR_TOMBSTONES 1

#if OPTION_MSVC
    // search for _CPPUNWIND at https://learn.microsoft.com/cpp/preprocessor/predefined-macros
    #ifdef _CPPUNWIND
        #define OPTION_HAS_EXCEPTIONS 1
    #else
        #define OPTION_HAS_EXCEPTIONS 0
    #endif
#else
    #if defined(__cpp_exceptions) || defined(__EXCEPTIONS) || OPTION_HAS_FEATURE(cxx_exceptions)
        #define OPTION_HAS_EXCEPTIONS 1
    #else
        #define OPTION_HAS_EXCEPTIONS 0
    #endif
#endif

#if OPTION_HAS_CPP_ATTRIBUTE(gnu::cold) && OPTION_HAS_CPP_ATTRIBUTE(gnu::noinline)
    // https://gcc.gnu.org/onlinedocs/gcc/Common-Attributes.html#index-cold
    // https://gcc.gnu.org/onlinedocs/gcc/Common-Attributes.html#index-noinline
    #define OPTION_COLD [[gnu::cold, gnu::noinline]]
#elif OPTION_MSVC
    // https://learn.microsoft.com/cpp/cpp/noinline
    #define OPTION_COLD __declspec(noinline)
#else
    #define OPTION_COLD
#endif

#if OPTION_HAS_CPP_ATTRIBUTE(gsl::Pointer)
    // https://clang.llvm.org/docs/AttributeReference.html#pointer
    #define OPTION_GSL_POINTER [[gsl::Pointer]]
#else
    #define OPTION_GSL_POINTER
#endif

// Optionally force non-trivial copy/move construction and assignment when sizeof(T) is greater than or equal to this byte threshold.
// Leave undefined to preserve std::optional-like triviality for trivially copyable payloads
// vvv
// #define OPTION_TRIVIALITY_THRESHOLD 64
// ^^^

// Maximum integral payload size (in bytes) for which opt::option maintains a canonical empty
// object representation and uses the corresponding bytewise == fast path
#ifndef OPTION_CANONICAL_REPR_THRESHOLD
    #define OPTION_CANONICAL_REPR_THRESHOLD 16
#endif

OPTION_SUPPRESS_COMMON_WARNINGS_POP
