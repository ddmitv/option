// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#pragma once

#include <cstddef>
#include <cstring>
#include <cstdint>
#include <initializer_list>
#include <limits>

// Use narrower headers for construct_at and the iterator/ranges declarations.
// Fall back to the public headers if the internal headers are unavailable.
#if defined(_MSVC_STL_VERSION) && __has_include(<xutility>) && __has_include(<vcruntime_exception.h>)
    #include <xutility>
    #include <vcruntime_exception.h>

    #include <bit>
    #include <compare>
#elif defined(_LIBCPP_VERSION) && __has_include(<__iterator/iterator_traits.h>) && __has_include(<__memory/construct_at.h>) \
    && __has_include(<__ranges/enable_view.h>) && __has_include(<__utility/swap.h>) && __has_include(<__utility/in_place.h>) \
    && __has_include(<__type_traits/is_swappable.h>) && __has_include(<__exception/exception.h>) && __has_include(<__bit/endian.h>) \
    && __has_include(<__compare/ordering.h>) && __has_include(<__compare/three_way_comparable.h>) && __has_include(<__compare/compare_three_way_result.h>)
    #include <__iterator/iterator_traits.h>
    #include <__memory/construct_at.h>
    #include <__ranges/enable_view.h>
    #include <__utility/swap.h>
    #include <__utility/in_place.h>
    #include <__type_traits/is_swappable.h>
    #include <__exception/exception.h>
    #include <__bit/endian.h>
    #include <__compare/ordering.h>
    #include <__compare/three_way_comparable.h>
    #include <__compare/compare_three_way_result.h>
#elif defined(__GLIBCXX__) && __has_include(<bits/ranges_base.h>) && __has_include(<bits/stl_construct.h>) \
    && __has_include(<bits/inplace_tags.h>) && __has_include(<bits/exception.h>)
    #include <bits/ranges_base.h>
    #include <bits/stl_construct.h>
    #include <bits/inplace_tags.h>
    #include <bits/exception.h>

    #include <bit>
    #include <compare>
#else
    #include <iterator>
    #include <memory>
    #include <ranges>
    #include <utility>
    #include <exception>
    #include <type_traits>
    #include <bit>
    #include <compare>
#endif

#include <opt/details/preprocessor.hpp>
#include <opt/details/asan.hpp>
#include <opt/details/tysan.hpp>

OPTION_SUPPRESS_COMMON_WARNINGS_PUSH

// older STL defines only _CPPLIB_VER macro (_MSVC_STL_VERSION macro is defined since Visual Studio 2017 15.5)
#if defined(_MSVC_STL_VERSION) || defined(_CPPLIB_VER)
_STD_BEGIN
    #pragma push_macro("_EXPORT_STD")
    // _EXPORT_STD macro is defined since Visual Studio 2022 17.5 and doesn't exists for older versions
    #ifndef _EXPORT_STD
        #define _EXPORT_STD
    #endif

_EXPORT_STD template<class, std::size_t> class array;

    #pragma pop_macro("_EXPORT_STD")
_STD_END
#elif defined(_LIBCPP_VERSION)
OPTION_CLANG_SUPPRESS_WARNING_PUSH
OPTION_CLANG_SUPPRESS_WARNING("-Wpragma-clang-attribute") // libc++'s namespace macros trigger unused function-attribute warnings here
_LIBCPP_BEGIN_NAMESPACE_STD

template<class, size_t> struct array;

_LIBCPP_END_NAMESPACE_STD
OPTION_CLANG_SUPPRESS_WARNING_POP
#elif defined(__GLIBCXX__)
namespace std _GLIBCXX_VISIBILITY(default)
{
_GLIBCXX_BEGIN_NAMESPACE_VERSION

template<class, std::size_t> struct array;

_GLIBCXX_END_NAMESPACE_VERSION
}
#else
    // fallback: unknown C++ stdlib is being used
    #include <array>
#endif

#include "option_fwd.hpp"

namespace opt::inline v1 {

// https://eel.is/c++draft/optional#nullops
[[nodiscard]] constexpr std::strong_ordering operator<=>(const none_t, const none_t) noexcept { return std::strong_ordering::equal; }

[[nodiscard]] constexpr bool operator==(const none_t, const none_t) noexcept { return true; }
[[nodiscard]] constexpr bool operator!=(const none_t, const none_t) noexcept { return false; }
[[nodiscard]] constexpr bool operator>(const none_t, const none_t) noexcept { return false; }
[[nodiscard]] constexpr bool operator<(const none_t, const none_t) noexcept { return false; }
[[nodiscard]] constexpr bool operator>=(const none_t, const none_t) noexcept { return true; }
[[nodiscard]] constexpr bool operator<=(const none_t, const none_t) noexcept { return true; }

class bad_access final : public std::exception {
public:
    bad_access() = default;
    bad_access(const bad_access&) = default;
    bad_access& operator=(const bad_access&) = default;

    ~bad_access() override = default;
    [[nodiscard]] const char* what() const noexcept override {
        return "Bad opt::option access";
    }
};

namespace impl {
    // marked OPTION_COLD to improve codegen
    [[noreturn]] OPTION_COLD inline void throw_bad_option() {
#if OPTION_HAS_EXCEPTIONS
        throw bad_access{};
#else
        OPTION_VERIFY(false, "opt::bad_access was thrown but exceptions were disabled");
#endif
    }
}

namespace impl {
    // from https://github.com/microsoft/STL/blob/da52dc0fcadbd83690cfd1ed32408d2847439493/stl/inc/type_traits#L2295
#if OPTION_CLANG || defined(__EDG__) // TRANSITION, VSO-1681199
    void swap() = delete; // Block unqualified name lookup
#else // ^^^ no workaround / workaround vvv
    void swap();
#endif // ^^^ workaround ^^^

    template<typename T>
    inline constexpr bool is_trivially_swappable_v =
        OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)
        && OPTION_IS_TRIVIALLY_COPYABLE(T)
        && OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T)
        && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, T)
        && !requires(T& x) { swap(x, x); };

    template<>
    inline constexpr bool is_trivially_swappable_v<std::byte> = true;

    template<typename T>
    constexpr T my_min(const T a, const T b) {
        return a < b ? a : b;
    }

    template<std::size_t N> struct uint_holder {};
    template<> struct uint_holder<1> { using type = std::uint_least8_t;  };
    template<> struct uint_holder<2> { using type = std::uint_least16_t; };
    template<> struct uint_holder<3> { using type = std::uint_least32_t; };
    template<> struct uint_holder<4> { using type = std::uint_least32_t; };
    template<> struct uint_holder<5> { using type = std::uint_least64_t; };
    template<> struct uint_holder<6> { using type = std::uint_least64_t; };
    template<> struct uint_holder<7> { using type = std::uint_least64_t; };
    template<> struct uint_holder<8> { using type = std::uint_least64_t; };

    template<std::size_t N> struct uint_with_size {};
    template<> struct uint_with_size<1> { using type = std::uint8_t;  };
    template<> struct uint_with_size<2> { using type = std::uint16_t; };
    template<> struct uint_with_size<4> { using type = std::uint32_t; };
    template<> struct uint_with_size<8> { using type = std::uint64_t; };

    template<typename T>
    struct member_type {
        static_assert(sizeof(T) == 0, "Expected pointer-to-member type (M C::*)");
    };
    template<typename C, typename M>
    struct member_type<M C::*> {
        using type = M;
        using class_type = C;
    };

    template<typename T, typename NicheTraits>
    struct option_storage;

    template<typename T, typename NicheTraits>
        requires (NicheTraits::niche_count == 0)
    struct option_storage<T, NicheTraits> {
        using niche_traits_type = NicheTraits;

#if defined(OPTION_TRIVIALITY_THRESHOLD)
        // Keep large option payloads out of trivial copy/move operations, so an unengaged option does not force the compiler to copy the entire payload
        static constexpr bool force_nontrivial_special_members = sizeof(T) >= OPTION_TRIVIALITY_THRESHOLD;
#else
        static constexpr bool force_nontrivial_special_members = false;
#endif

        union {
            OPTION_REMOVE_CV(T) value;
            // a dummy union member is needed so the union has an active member during constant evaluation
            // (see GCC PR 110245 rejects the empty-union constexpr default ctor)
            // the dummy member is activated only in the constant evaluation branch of the set_unengaged(),
            // so it is not initialized at runtime and does not affect codegen.
            char dummy;
        };
        // engaged_tail[0] represents engaged / unengaged state (has_value())
        // engaged_tail[1..] must be filled with 0 (false)
        // opt::option must have canonical byte representation for operator== and other functionality to work
        bool engaged_tail[alignof(T)]; // uninit

        constexpr ~option_storage() requires (!OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)) {
            if (engaged_tail[0]) {
                this->value.~T();

#if OPTION_DESTRUCTOR_TOMBSTONES
                // set state to empty to resist use-after-free mistakes
                engaged_tail[0] = false;
#endif
            } else {
                // https://github.com/microsoft/STL/pull/6010
                // https://github.com/llvm/llvm-project/blob/main/compiler-rt/include/sanitizer/asan_interface.h
#if OPTION_INSERT_ANNONATION
                // Unpoison our storage when the std::optional is destroyed.
                // We're giving up control of these bytes, which can be validly reused for something else.
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    ::__asan_unpoison_memory_region(OPTION_ADDRESSOF(this->value), sizeof(T));
                }
#endif
            }
        }
        constexpr ~option_storage() = default;

        constexpr option_storage() noexcept {
            set_unengaged();
        }

        constexpr option_storage(const option_storage& other)
            requires(OPTION_IS_CONSTRUCTIBLE(T, const T&)
                && (!OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, const T&) || force_nontrivial_special_members))
        {
            if (other.has_value()) {
                this->construct(other.value);
            } else {
                set_unengaged();
            }
        }
        constexpr option_storage(const option_storage&)
            requires(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, const T&) && !force_nontrivial_special_members) = default;

        constexpr option_storage(option_storage&& other)
            noexcept(OPTION_IS_NOTHROW_CONSTRUCTIBLE(T, T&&))
            requires(OPTION_IS_CONSTRUCTIBLE(T, T&&)
                && (!OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T&&) || force_nontrivial_special_members))
        {
            if (other.has_value()) {
                this->construct(static_cast<option_storage&&>(other).value);
            } else {
                set_unengaged();
            }
        }
        constexpr option_storage(option_storage&&) requires(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T&&)) = default;

        constexpr option_storage& operator=(const option_storage& other)
            requires(OPTION_IS_CONSTRUCTIBLE(T, const T&) && OPTION_IS_ASSIGNABLE(T&, const T&)
                && (!(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, const T&) && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, const T&) && OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T))
                    || force_nontrivial_special_members))
        {
            if (this->engaged_tail[0] == other.engaged_tail[0]) {
                if (this->engaged_tail[0]) {
                    this->value = other.value;
                }
            } else {
                if (this->engaged_tail[0]) {
                    this->reset();
                } else {
                    this->construct(other.value);
                }
            }
            return *this;
        }
        constexpr option_storage& operator=(const option_storage& other)
            requires(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, const T&) && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, const T&)
                && OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T) && !force_nontrivial_special_members)
            = default;

        constexpr option_storage& operator=(option_storage&& other)
            noexcept(OPTION_IS_NOTHROW_ASSIGNABLE(T&, T&&) && OPTION_IS_NOTHROW_CONSTRUCTIBLE(T, T&&))
            requires(OPTION_IS_CONSTRUCTIBLE(T, T&&) && OPTION_IS_ASSIGNABLE(T&, T&&)
                && (!(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T&&) && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, T&&) && OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T))
                    || force_nontrivial_special_members))
        {
            if (this->engaged_tail[0] == other.engaged_tail[0]) {
                if (this->engaged_tail[0]) {
                    this->value = static_cast<T&&>(other.value);
                }
            } else {
                if (this->engaged_tail[0]) {
                    this->reset();
                } else {
                    this->construct(static_cast<T&&>(other.value));
                }
            }
            return *this;
        }
        constexpr option_storage& operator=(option_storage&& other)
            requires(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T&&) && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, T&&)
                && OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T) && !force_nontrivial_special_members)
            = default;

        template<class... Args>
        constexpr option_storage(std::in_place_t, Args&&... args)
            // use direct-initialization (not direct-list-initialization)
            : value(static_cast<Args&&>(args)...) {

            if (OPTION_IS_CONSTANT_EVALUATED()) {
                engaged_tail[0] = true;
                for (std::size_t i = 1; i < sizeof(engaged_tail); ++i) {
                    engaged_tail[i] = false;
                }
            } else {
#if !OPTION_MSVC || OPTION_CLANG
                // memcpy so the whole flag array becomes one constant store (improves codegen)
                const bool flag[alignof(T)]{true};
                static_assert(sizeof(engaged_tail) == sizeof(flag));

                std::memcpy(&engaged_tail, &flag, sizeof(flag));
#else
                // msvc optimizer cannot put array in a register so we need to use a scalar variable
                // only little endian
                const typename impl::uint_holder<sizeof(engaged_tail)>::type flag = 1;
                std::memcpy(&engaged_tail, &flag, sizeof(engaged_tail));
#endif
            }
        }

        constexpr void reset() noexcept {
            if constexpr (OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)) {
                if constexpr (OPTION_IS_INTEGRAL(T) && sizeof(T) <= OPTION_CANONICAL_REPR_THRESHOLD) {
                    // Keep the complete representation canonical for the small object operator== fast path
                    set_unengaged();
                } else {
                    // engaged_tail[1..] is already zeroed from constructor
                    engaged_tail[0] = false;
                }
            } else {
                if (engaged_tail[0]) {
                    value.~T();
                    set_unengaged();
                }
            }
        }
        template<typename That>
        constexpr void construct_from_another(That&& other) {
            using U = decltype(other.value);
            // improves codegen
            if constexpr (OPTION_IS_INTEGRAL(T) && OPTION_IS_INTEGRAL(U)
                && sizeof(T) <= OPTION_CANONICAL_REPR_THRESHOLD
                && sizeof(U) <= OPTION_CANONICAL_REPR_THRESHOLD) {
                // Integer -> integer conversion is cheap, total and cannot fault, so skip the branch:
                // convert the (possibly never written) source value unconditionally and copy the flag as is.
                // Not usable in constant evaluation, where reading an inactive union member is an error.
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    if constexpr (sizeof(*this) == sizeof(other)) {
                        // special case for identical sizes, improves codegen on some compilers that cannot optimize the code below
                        std::memcpy(this, &other, sizeof(*this));
                        return;
                    }
#if OPTION_MSVC && !OPTION_CLANG // codegen workaround
                    if constexpr (sizeof(other) <= sizeof(void*) && sizeof(engaged_tail) <= sizeof(void*)) {
                        std::uintptr_t src = 0;
                        std::memcpy(&src, &other, sizeof(other));
                        this->value = other.value;
                        src >>= sizeof(U) * 8;
                        std::memcpy(&this->engaged_tail, &src, sizeof(engaged_tail));
                        return;
                    }
#endif
#if OPTION_GCC // codegen workaround
                    if constexpr (sizeof(other) <= sizeof(std::uintptr_t)
                        && sizeof(U) < sizeof(std::uintptr_t)
                        && sizeof(this->engaged_tail) == sizeof(std::uintptr_t)) {
                        // Load the whole source with a single word load of the source width, then split
                        // it: the payload occupies the low sizeof(U) bytes and the flag bytes follow it.
                        // Deriving the flags as a shift of that word makes GCC emit a single shift
                        // (`lsr x1, x0, 32` on aarch64, `shr rdi, 32` on x86-64) instead of zeroing a
                        // register and inserting the flag bytes one at a time. The source word is
                        // widened to std::uintptr_t so the destination tail is stored in one go.
                        typename impl::uint_holder<sizeof(other)>::type src{};
                        std::memcpy(&src, &other, sizeof(other));
                        const std::uintptr_t flags = src >> (sizeof(U) * 8);
                        std::memcpy(&this->engaged_tail, &flags, sizeof(this->engaged_tail));
                        this->value = static_cast<U>(src);
                        return;
                    }
                    U tmp;
                    std::memcpy(&tmp, &other.value, sizeof(U));
                    this->value = tmp;

                    if constexpr (sizeof(this->engaged_tail) <= sizeof(std::uintptr_t)) {
                        // Copy the flags through a zero-initialized word: GCC then knows the tail bytes
                        // past the source's flag bytes are zero and can assemble the whole result in
                        // registers, instead of spilling it to the stack to preserve them.
                        std::uintptr_t flags = 0;
                        std::memcpy(&flags, &other.engaged_tail, my_min(sizeof(other.engaged_tail), sizeof(this->engaged_tail)));
                        std::memcpy(&this->engaged_tail, &flags, sizeof(this->engaged_tail));
                    } else {
                        std::memcpy(&this->engaged_tail, other.engaged_tail, my_min(sizeof(other.engaged_tail), sizeof(this->engaged_tail)));
                    }
                    return;
#else
                    U tmp;
                    std::memcpy(&tmp, &other.value, sizeof(U));
                    this->value = tmp; // implicit start lifetime
                    std::memcpy(&this->engaged_tail, other.engaged_tail, my_min(sizeof(other.engaged_tail), sizeof(this->engaged_tail))); // remaining bytes are already zeroed
                    return;
#endif
                }
            }

            if (other.has_value()) {
                this->construct(static_cast<That&&>(other).value);
            }
        }

        template<typename That>
        constexpr void assign_from_another(That&& other) {
            using U = decltype(other.value);
            // improves codegen
            if constexpr (OPTION_IS_INTEGRAL(T) && OPTION_IS_INTEGRAL(U)
                && sizeof(T) <= OPTION_CANONICAL_REPR_THRESHOLD
                && sizeof(U) <= OPTION_CANONICAL_REPR_THRESHOLD) {
                // Integer -> integer conversion is total, side-effect free, and cannot
                // fault, so we can assign both the (possibly indeterminate) payload
                // and the state byte unconditionally — no branch, no reset/construct.
                // Not valid in constant evaluation: reading an unengaged source's
                // payload is UB there.
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    U tmp;
                    std::memcpy(&tmp, &other.value, sizeof(U));
                    this->value = tmp; // implicit start lifetime
                    this->engaged_tail[0] = other.has_value();
                    return;
                }
            }

            if (other.has_value()) {
                if (this->has_value()) {
                    this->value = static_cast<That&&>(other).value;
                    OPTION_VERIFY(this->has_value(), "after assignment, the value is in an empty state");
                } else {
                    this->construct(static_cast<That&&>(other).value);
                }
            } else {
                this->reset();
            }
        }

        constexpr void set_unengaged() noexcept {
            if (OPTION_IS_CONSTANT_EVALUATED()) {
                // this is only evaluated for constexpr contexts because it produces poor codegen otherwise
                dummy = 0;
                for (bool& b : this->engaged_tail) {
                    b = false;
                }
            } else if constexpr (OPTION_IS_INTEGRAL(T) && sizeof(T) <= OPTION_CANONICAL_REPR_THRESHOLD) {
#if OPTION_GCC && __GNUC__ <= 14 // codegen workaround
                // A memset (or a loop, which GCC turns into one) takes the address of the
                // storage, so GCC <= 14 keeps the whole object in memory instead of folding
                // it into the return registers, and -fstack-protector then adds a stack canary.
                // Explicit stores with loop unrolling let GCC optimize the object into the return registers.
                this->value = T{};

                #pragma GCC unroll 16
                for (bool& b : this->engaged_tail) {
                    b = false;
                }
#else
                std::memset(static_cast<void*>(this), 0, sizeof(*this));
#endif
            } else {
                this->engaged_tail[0] = false;
            }
#if OPTION_INSERT_ANNONATION
            if constexpr (!OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)) {
                // Poison our storage when starting empty, until that changes or the std::optional is destroyed.
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    ::__asan_poison_memory_region(OPTION_ADDRESSOF(this->value), sizeof(T));
                }
            }
#endif
        }

        template<typename... Args>
        constexpr void construct(Args&&... args) {
#if OPTION_INSERT_ANNONATION
            // Only the non-trivially destructible case can use ASan annotations, as the destructor is needed to undo them.
            if constexpr (!OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)) {
                // Unpoison our storage when becoming non-empty.
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    ::__asan_unpoison_memory_region(OPTION_ADDRESSOF(this->value), sizeof(T));
                }
            }
#endif
            // if T's ctor throws an exception, the option must be unengaged (this->engaged = true MUST happen after std::construct_at call)
            std::construct_at(OPTION_ADDRESSOF(this->value), static_cast<Args&&>(args)...);

            if constexpr (OPTION_IS_INTEGRAL(T) && sizeof(*this) <= sizeof(void*)) { // sizeof(void*) = max register width
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    // supports only little endian
#if OPTION_MSVC && !OPTION_CLANG
                    constexpr std::uintptr_t state_bit = std::uintptr_t{1} << (sizeof(T) * 8);
                    const std::uintptr_t packed = (static_cast<std::uintptr_t>(this->value) & (state_bit - 1)) | state_bit;

                    std::memcpy(static_cast<void*>(this), &packed, sizeof(*this));
#else
                    std::uintptr_t packed{};
                    std::memcpy(&packed, &this->value, sizeof(T));
                    // Older TySan copies the payload's shadow type along with its bytes.
                    OPTION_TYSAN_SET_TYPE_UNKNOWN(&packed, sizeof(packed));
                    packed |= std::uintptr_t{1} << (sizeof(T) * 8);
                    std::memcpy(static_cast<void*>(this), &packed, sizeof(*this));
                    // reset TySan's shadow type after packing the payload and engagement flag
                    OPTION_TYSAN_SET_TYPE_UNKNOWN(this, sizeof(*this));
#endif
                    return;
                }
            }
            this->engaged_tail[0] = true;
        }

        [[nodiscard]] OPTION_PURE constexpr bool has_value() const noexcept {
            return this->engaged_tail[0];
        }
    };

    template<typename T, typename NicheTraits>
        requires (NicheTraits::niche_count > 0)
    struct option_storage<T, NicheTraits> {
        using niche_traits_type = NicheTraits;

        union {
            OPTION_REMOVE_CV(T) value;
            // A dummy union member is needed so the union has an active member during constant evaluation.
            // char dummy;
        };

        constexpr ~option_storage() requires (!OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)) {
            if (this->has_value()) {
                this->value.~T();

#if OPTION_DESTRUCTOR_TOMBSTONES
                this->set_unengaged();
#endif
            }
        }

        constexpr ~option_storage() = default;

        constexpr option_storage() noexcept {
            this->set_unengaged();
        }

        constexpr option_storage(const option_storage& other)
            requires(OPTION_IS_CONSTRUCTIBLE(T, const T&) && !OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, const T&))
        {
            if (other.has_value()) {
                this->construct(other.value);
            } else {
                this->set_unengaged();
            }
        }

        constexpr option_storage(const option_storage&)
            requires(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, const T&)) = default;

        constexpr option_storage(option_storage&& other)
            noexcept(OPTION_IS_NOTHROW_CONSTRUCTIBLE(T, T&&))
            requires(OPTION_IS_CONSTRUCTIBLE(T, T&&) && !OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T&&))
        {
            if (other.has_value()) {
                this->construct(static_cast<option_storage&&>(other).value);
            } else {
                this->set_unengaged();
            }
        }

        constexpr option_storage(option_storage&&)
            requires(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T&&)) = default;

        constexpr option_storage& operator=(const option_storage& other)
            requires(OPTION_IS_CONSTRUCTIBLE(T, const T&) && OPTION_IS_ASSIGNABLE(T&, const T&)
                && !(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, const T&) && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, const T&) && OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)))
        {
            if (this->has_value() == other.has_value()) {
                if (this->has_value()) {
                    this->value = other.value;
                    OPTION_VERIFY(this->has_value(), "Inconsistent niche policy: copy assigning a value produced the empty niche");
                }
            } else {
                if (this->has_value()) {
                    this->reset();
                } else {
                    this->construct(other.value);
                }
            }
            return *this;
        }

        constexpr option_storage& operator=(const option_storage& other)
            requires(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, const T&) && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, const T&) && OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T))
            = default;

        constexpr option_storage& operator=(option_storage&& other)
            noexcept(OPTION_IS_NOTHROW_ASSIGNABLE(T&, T&&) && OPTION_IS_NOTHROW_CONSTRUCTIBLE(T, T&&))
            requires(OPTION_IS_CONSTRUCTIBLE(T, T&&) && OPTION_IS_ASSIGNABLE(T&, T&&) && !(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T&&) && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, T&&) && OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)))
        {
            if (this->has_value() == other.has_value()) {
                if (this->has_value()) {
                    this->value = static_cast<T&&>(other.value);
                    OPTION_VERIFY(this->has_value(), "Inconsistent niche policy: move assigning a value produced the empty niche");
                }
            } else {
                if (this->has_value()) {
                    this->reset();
                } else {
                    this->construct(static_cast<T&&>(other.value));
                }
            }
            return *this;
        }

        constexpr option_storage& operator=(option_storage&& other)
            requires(OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, T&&) && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, T&&) && OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T))
            = default;

        template<class... Args>
        constexpr option_storage(std::in_place_t, Args&&... args)
            // use direct-initialization (not direct-list-initialization)
            : value(static_cast<Args&&>(args)...) {
            OPTION_VERIFY(has_value(), "Inconsistent policy: after constructing the value, get_niche returns 0 (meaning the option is unengaged)");
        }

        // precondition: this->value lifetime is not started
        constexpr void set_unengaged() noexcept {
            // option<T> uses niche at index 0
            // option<option<T>> uses niche at index 1 (since outer option niche_traits will +1 to the index)
            NicheTraits::set_niche(OPTION_ADDRESSOF(this->value), 0);
            if (!OPTION_IS_CONSTANT_EVALUATED()) {
                // reset TySan's shadow type after niche manipulation so subsequent accesses establish the correct type
                // for niche traits that change only part of the value (e.g., opt::member) it will reset type info for a full object, a limitation
                OPTION_TYSAN_SET_TYPE_UNKNOWN(OPTION_ADDRESSOF(this->value), sizeof(T));
            }
            OPTION_VERIFY(!has_value(), "Inconsistent policy: after setting niche index to 0, the get_niche returns non-zero value");
        }

        constexpr void reset() noexcept {
#ifdef OPTION_IS_WITHIN_LIFETIME
            if consteval {
                if (OPTION_IS_WITHIN_LIFETIME(OPTION_ADDRESSOF(this->value))) {
                    this->value.~T();
                }
            } else
#endif
            if constexpr (OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)) {
                this->set_unengaged();
            } else {
                if (has_value()) {
                    this->value.~T();
                    this->set_unengaged();
                }
            }
        }

        template<typename That>
        constexpr void construct_from_another(That&& other) {
            using U = decltype(other.value);
            using that_type = OPTION_REMOVE_CVREF(That);

            if constexpr (OPTION_IS_SAME(T, U) && OPTION_IS_TRIVIALLY_COPYABLE(T) && OPTION_IS_SAME(NicheTraits, typename that_type::niche_traits_type)) {
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    std::memcpy(OPTION_ADDRESSOF(this->value), OPTION_ADDRESSOF(other.value), sizeof(T));
                    return;
                }
            }
            if (other.has_value()) {
                this->construct(static_cast<That&&>(other).value);
            }
            // no need for an else branch with this->set_unengaged() since the default ctor was ran
        }

        template<typename That>
        constexpr void assign_from_another(That&& other) {
            using U = decltype(other.value);
            using that_type = OPTION_REMOVE_CVREF(That);

            if constexpr (OPTION_IS_SAME(T, U) && OPTION_IS_TRIVIALLY_COPYABLE(T) && OPTION_IS_SAME(NicheTraits, typename that_type::niche_traits_type)) {
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    std::memcpy(OPTION_ADDRESSOF(this->value), OPTION_ADDRESSOF(other.value), sizeof(T));
                    return;
                }
            }
            if (other.has_value()) {
                if (this->has_value()) {
                    this->value = static_cast<That&&>(other).value;
                    OPTION_VERIFY(this->has_value(), "after assignment, the value is in an unengaged state");
                } else {
                    this->construct(static_cast<That&&>(other).value);
                }
            } else {
                this->reset();
            }
        }

        template<typename... Args>
        constexpr void construct(Args&&... args) {
            std::construct_at(OPTION_ADDRESSOF(this->value), static_cast<Args&&>(args)...);
            OPTION_VERIFY(has_value(), "Inconsistent policy: after constructing the value, get_niche returns 0 (meaning the option is unengaged)");
        }

        [[nodiscard]] OPTION_PURE constexpr bool has_value() const noexcept {
#ifdef OPTION_IS_WITHIN_LIFETIME
            // establishes an immediate-function context for the lifetime check
            if consteval {
                return OPTION_IS_WITHIN_LIFETIME(OPTION_ADDRESSOF(this->value));
            }
#endif
            // Older TySan can mistake a representation read for an incompatible typed access.
            if (!OPTION_IS_CONSTANT_EVALUATED()) {
                OPTION_TYSAN_SET_TYPE_UNKNOWN(OPTION_ADDRESSOF(this->value), sizeof(T));
            }
            // NicheTraits::get_niche must be conceptually pure since has_value() is marked pure outside TySan.
            return NicheTraits::get_niche(OPTION_ADDRESSOF(this->value)) != 0;
        }
    };

    // https://eel.is/c++draft/optional#iterators
    template<typename T>
    class OPTION_GSL_POINTER option_iterator {
        // nullptr only when default constructed, .begin() and .end() methods never return nullptr
        T* ptr{};

        template<typename>
        friend class option_iterator;

        template<typename, typename>
        friend class opt::option;
    public:
        using iterator_category = std::random_access_iterator_tag;
        using iterator_concept = std::contiguous_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        using value_type = OPTION_REMOVE_CV(T);

        option_iterator() = default;

        template<typename U> requires OPTION_IS_CONVERTIBLE(U*, T*)
        constexpr option_iterator(const option_iterator<U>& other) noexcept : ptr{other.ptr} {}
    private:
        // only opt::option can construct option_iterator from a raw pointer from outside
        constexpr explicit option_iterator(T* const ptr_) noexcept : ptr{ptr_} {}
    public:
        [[nodiscard]] constexpr reference operator*() const noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot dereference value-initialized option_iterator");
            return *ptr;
        }
        [[nodiscard]] constexpr pointer operator->() const noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot dereference value-initialized option_iterator");
            return ptr;
        }
        constexpr option_iterator& operator++() noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot increment value-initialized option_iterator");
            ++ptr;
            return *this;
        }
        constexpr option_iterator operator++(int) noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot increment value-initialized option_iterator");
            option_iterator tmp{*this};
            ++ptr;
            return tmp;
        }
        constexpr option_iterator& operator--() noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot decrement value-initialized option_iterator");
            --ptr;
            return *this;
        }
        constexpr option_iterator operator--(int) noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot decrement value-initialized option_iterator");
            option_iterator tmp{*this};
            --ptr;
            return tmp;
        }
        constexpr option_iterator& operator+=(const difference_type offset) noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot seek value-initialized option_iterator");
            OPTION_VERIFY(offset >= -1 && offset <= 1, "cannot seek option_iterator beyond bounds [-1, 1]");
            ptr += offset;
            return *this;
        }
        constexpr option_iterator& operator-=(const difference_type offset) noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot seek value-initialized option_iterator");
            OPTION_VERIFY(offset >= -1 && offset <= 1, "cannot seek option_iterator beyond bounds [-1, 1]");
            ptr -= offset;
            return *this;
        }
        [[nodiscard]] constexpr reference operator[](const difference_type offset) const noexcept {
            OPTION_VERIFY(ptr != nullptr, "cannot dereference value-initialized option_iterator");
            OPTION_VERIFY(offset == -1 || offset == 0, "cannot dereference option_iterator with offset other than -1 or 0");
            return ptr[offset];
        }

        // https://eel.is/c++draft/forward.iterators#2
        // comparing value-initialized iterator with non-value-initialized is UB
        [[nodiscard]] friend constexpr bool operator==(const option_iterator& left, const option_iterator& right) noexcept {
            OPTION_VERIFY((left.ptr == nullptr) == (right.ptr == nullptr), "cannot compare value-initialized option_iterator with non-value-initialized option_iterator");
            OPTION_VERIFY((left.ptr - right.ptr) >= -1 && (left.ptr - right.ptr) <= 1, "cannot compare option iterators from different option containers");
            return left.ptr == right.ptr;
        }
        [[nodiscard]] friend constexpr std::strong_ordering operator<=>(const option_iterator& left, const option_iterator& right) noexcept {
            OPTION_VERIFY((left.ptr == nullptr) == (right.ptr == nullptr), "cannot compare value-initialized option_iterator with non-value-initialized option_iterator");
            OPTION_VERIFY((left.ptr - right.ptr) >= -1 && (left.ptr - right.ptr) <= 1, "cannot compare option iterators from different option containers");
            return left.ptr <=> right.ptr;
        }
        [[nodiscard]] friend constexpr option_iterator operator+(const option_iterator& it, const difference_type offset) noexcept {
            OPTION_VERIFY(it.ptr != nullptr, "cannot seek value-initialized option_iterator");
            OPTION_VERIFY(offset >= -1 && offset <= 1, "cannot seek option_iterator beyond bounds [-1, 1]");
            return option_iterator{it.ptr + offset};
        }
        [[nodiscard]] friend constexpr option_iterator operator+(const difference_type offset, const option_iterator& it) noexcept {
            OPTION_VERIFY(it.ptr != nullptr, "cannot seek value-initialized option_iterator");
            OPTION_VERIFY(offset >= -1 && offset <= 1, "cannot seek option_iterator beyond bounds [-1, 1]");
            return option_iterator{it.ptr + offset};
        }
        [[nodiscard]] friend constexpr option_iterator operator-(const option_iterator& it, const difference_type offset) noexcept {
            OPTION_VERIFY(it.ptr != nullptr, "cannot seek value-initialized option_iterator");
            OPTION_VERIFY(offset >= -1 && offset <= 1, "cannot seek option_iterator beyond bounds [-1, 1]");
            return option_iterator{it.ptr - offset};
        }
        [[nodiscard]] friend constexpr difference_type operator-(const option_iterator& left, const option_iterator& right) noexcept {
            OPTION_VERIFY((left.ptr == nullptr) == (right.ptr == nullptr), "cannot compare value-initialized option_iterator with non-value-initialized option_iterator");
            OPTION_VERIFY((left.ptr - right.ptr) >= -1 && (left.ptr - right.ptr) <= 1, "cannot compare option iterators from different option containers");
            return left.ptr - right.ptr;
        }
    };
}

namespace impl {
    namespace policy_strategies {
        struct no_niches {
            static constexpr niche_index niche_count = 0;
        };

        struct boolean {
        private:
            using repr_t = uint_with_size<sizeof(bool)>::type;
        public:
            static constexpr niche_index niche_count = 254; // 2 states are for bool itself, so 256 - 2 = 254

            OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
            static niche_index get_niche(const bool* const value) noexcept {
                repr_t repr;
                std::memcpy(&repr, value, sizeof(bool));
                // assumes bool(false) is implemented as 0 in integer form and bool(true) as 1
                // so when subtracted from engaged object, raw_uint is either 0 or 1 -> it overflows
                // when raw_uint is 2 -> returns 0, meaning option is unengaged. raw_uint >2 values are used by outer layers of options
                return static_cast<niche_index>(repr - 2);
            }
            static void set_niche(bool* const value, const niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                const repr_t repr = static_cast<repr_t>(index + 2);
                std::memcpy(value, &repr, sizeof(bool));
            }
        };

        template<typename T>
        struct inherited_niche {
            // reuse niche of [inner] option in {option<}[option<T>]{>} in {outer} one
            // niche index of 0 describes that [inner] option is unengaged
            // niche index of 1 describes that {outer} option is unengaged
            // ...
            // any other niche index means that value is engaged (and so all other options, [inner] and {outer})
            static constexpr niche_index niche_count = T::traits_type::niche_count - 1; // ok, T::traits_type::niche_count >= 1

            OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
            static constexpr niche_index get_niche(const T* const value) noexcept {
                return T::traits_type::get_niche(OPTION_ADDRESSOF(value->storage.value)) - 1;
            }
            static constexpr void set_niche(T* const value, const niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                auto* const ptr = OPTION_ADDRESSOF(value->storage.value);
                T::traits_type::set_niche(ptr, index + 1);
                if (!OPTION_IS_CONSTANT_EVALUATED()) {
                    OPTION_TYSAN_SET_TYPE_UNKNOWN(ptr, sizeof(*ptr));
                }
                OPTION_VERIFY(T::traits_type::get_niche(ptr) == index + 1, "Inconsistent inherited niche policy: set_niche/get_niche mismatch");
            }
        };

        template<typename T>
        struct engagement_flag_niche {
            // when T doesn't have any niches, option fallbacks back to storing a boolean flag alongside with the T
            // but, boolean flag has niches available, so {outer} option in {option<}[option<T>]{>} can use the niches inside the bool flag of [inner] option
            // to avoid storing another boolean flag in {outer} option
            static constexpr niche_index niche_count = boolean::niche_count;

            static niche_index get_niche(const T* const value) noexcept {
                return boolean::get_niche(OPTION_ADDRESSOF(value->storage.engaged_tail[0]));
            }
            static void set_niche(T* const value, const niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                boolean::set_niche(OPTION_ADDRESSOF(value->storage.engaged_tail[0]), index);
            }
        };

        template<typename T>
        struct pointer {
#if OPTION_SIZEOF_POINTER == 8 || (OPTION_SIZEOF_POINTER == 4 && \
     ((defined(_WIN32) && !defined(_WIN32_WCE) && !defined(_KERNEL_MODE)) || \
      (defined(__linux__) && !defined(__KERNEL__) && (defined(__i386__) || OPTION_X64))))
        private:
#if OPTION_SIZEOF_POINTER == 8
            // non-canonical on x86-64 with both 48-bit and 57-bit virtual addressing
            // remains non-canonical with Intel Linear Address Masking (LAM), including LAM_SUP
            // nonzero top-byte tag
            // on aarch64 with Top Byte Ignore (TBI) enabled for the relevant address region, that byte is ignored during address translation, leaving an address in the normally unmapped low page

            // there is other ways to store niche inside pointers, but not quite fit in the requirement of option being transparent on storing internal value,
            // it includes using nullptr (0x0) and tagged pointers (low-order bits of aligned address) as a niche.
            static constexpr std::uintptr_t niche_range_start = 0x82000000000003E6;
#elif OPTION_SIZEOF_POINTER == 4
            // Win32 leaves at least the top 64 KiB outside application space, even under WOW64.
            // x86 Linux reserves the last page even for 32-bit processes on a 64-bit kernel
            // (see IA32_PAGE_OFFSET). Stay inside that page, away from one-past addresses
            // and common sentinels such as the all-ones representation.
            static constexpr std::uintptr_t niche_range_start = 0xFFFFF100;
#endif
        public:
            static_assert(sizeof(T) == sizeof(std::uintptr_t));

            static constexpr niche_index niche_count = 256;

            OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
            static niche_index get_niche(const T* const value) noexcept {
                std::uintptr_t repr;
                std::memcpy(&repr, value, sizeof(T));
                // Subtract at pointer width before widening to niche_index. Values outside
                // the reserved range wrap or map above niche_count - 1.
                return repr - niche_range_start;
            }
            static void set_niche(T* const value, const niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                const std::uintptr_t repr = niche_range_start + static_cast<std::uintptr_t>(index);
                std::memcpy(value, &repr, sizeof(std::uintptr_t));
            }
#else
            // we're possible on some exotic platform so lets not assume anything
            static constexpr niche_index niche_count = 0;
#endif
        };
        template<typename T, bool SignalingNaN>
        struct float64 {
        private:
            // negative IEEE 754 binary64 signaling/quiet NaNs
            static constexpr std::uint64_t niche_range_start = SignalingNaN ? 0xfff0deadcafe0000 : 0xfff8deadcafe0000;
        public:
            static constexpr niche_index niche_count = 256;

            OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
            static constexpr niche_index get_niche(const T* value) noexcept {
                if (OPTION_IS_CONSTANT_EVALUATED()) {
                    return OPTION_BIT_CAST(std::uint64_t, *value) - niche_range_start;
                }
#if OPTION_CLANG && defined(__i386__) && !defined(__SSE2__)
                if constexpr (SignalingNaN) {
                    // On x86 without SSE2, LLVM can reuse a floating-point load for this memcpy causing miscompilation that quites the signaling NaN
                    // Make the address opaque so x87 spill cannot quiet the sentinel (llvm/llvm-project#44497)
                    // See https://godbolt.org/z/4Kdfon6Gn
                    __asm__("" : "+r"(value));
                }
#endif
                std::uint64_t repr;
                std::memcpy(&repr, value, sizeof(T));
                return repr - niche_range_start;
            }
            static constexpr void set_niche(T* const value, const niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                const std::uint64_t repr = niche_range_start + index;
                if (OPTION_IS_CONSTANT_EVALUATED()) {
                    std::construct_at(value, (OPTION_BIT_CAST(T, repr))); // parenthesis around OPTION_BIT_CAST are required due to MSVC parsing bug
                } else {
                    std::memcpy(value, &repr, sizeof(std::uint64_t));
                }
            }
        };
        template<typename T, bool SignalingNaN>
        struct float32 {
        private:
            // negative IEEE 754 binary32 signaling/quiet NaNs
            static constexpr std::uint32_t niche_range_start = SignalingNaN ? 0xff80de00u : 0xffc0de00u;
        public:
            static constexpr niche_index niche_count = 256;

            OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
            static constexpr niche_index get_niche(const T* value) noexcept {
                if (OPTION_IS_CONSTANT_EVALUATED()) {
                    return OPTION_BIT_CAST(std::uint32_t, *value) - niche_range_start;
                }
#if OPTION_CLANG && defined(__i386__) && !defined(__SSE2__)
                if constexpr (SignalingNaN) {
                    // On x86 without SSE2, LLVM can reuse a floating-point load for this memcpy causing miscompilation that quites the signaling NaN
                    // Make the address opaque so x87 spill cannot quiet the sentinel (llvm/llvm-project#44497)
                    // See https://godbolt.org/z/4Kdfon6Gn
                    __asm__("" : "+r"(value));
                }
#endif
                std::uint32_t repr;
                std::memcpy(&repr, value, sizeof(T));
                return repr - niche_range_start;
            }
            static constexpr void set_niche(T* const value, const niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                const std::uint32_t repr = static_cast<std::uint32_t>(niche_range_start + index);
#if OPTION_MSVC && !OPTION_CLANG
                // MSVC quiets binary32 signaling NaNs during constexpr bit_cast.
                // Keep the same sentinel as clang-cl and use the runtime path for it.
                if constexpr (!SignalingNaN)
#endif
                {
                    if (OPTION_IS_CONSTANT_EVALUATED()) {
                        std::construct_at(value, (OPTION_BIT_CAST(T, repr))); // parentheses around OPTION_BIT_CAST are required due to MSVC parsing bug
                        return;
                    }
                }
                std::memcpy(value, &repr, sizeof(repr));
            }
        };

        template<typename T, bool SignalingNaN>
        struct float16 {
        private:
            // Negative binary16 NaNs with a nonzero fraction.
            static constexpr std::uint16_t niche_start = SignalingNaN ? 0xfd00u : 0xff00u;
        public:
            static constexpr niche_index niche_count = 256;

            static niche_index get_niche(const T* value) noexcept {
                std::uint16_t repr;
                std::memcpy(&repr, value, sizeof(repr));
                return static_cast<std::uint16_t>(repr - niche_start);
            }

            static void set_niche(T* value, niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                const auto repr = static_cast<std::uint16_t>(niche_start + index);
                std::memcpy(value, &repr, sizeof(repr));
            }
        };

        template<typename T, bool SignalingNaN>
        struct bfloat16 {
        private:
            // Negative bfloat16 NaNs. The fraction has six payload bits
            // besides the quiet bit, so reserve 32 indices.
            static constexpr std::uint16_t niche_start = SignalingNaN ? 0xffa0u : 0xffe0u;
        public:
            static constexpr niche_index niche_count = 32;

            static niche_index get_niche(const T* value) noexcept {
                std::uint16_t repr;
                std::memcpy(&repr, value, sizeof(repr));
                return static_cast<std::uint16_t>(repr - niche_start);
            }

            static void set_niche(T* value, niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                const auto repr = static_cast<std::uint16_t>(niche_start + index);
                std::memcpy(value, &repr, sizeof(repr));
            }
        };

        // Match the top 32 value bits in each layout. The remaining payload
        // bits are ignored, so checking engagement takes one comparison.
        template<typename T, bool SignalingNaN>
        struct float80 {
        private:
            // Little-endian x87: the top 16 bits of the significand are
            // followed by the sign and exponent, before any ABI padding.
            static constexpr std::uint32_t prefix_start = SignalingNaN ? 0xffff9e00u : 0xffffde00u;
        public:
            static constexpr niche_index niche_count = 256;

            OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
            static niche_index get_niche(const T* value) noexcept {
                std::uint32_t prefix;
                // Bytes [6; 7] hold the high 16 bits of the significand, bytes [8; 9] hold the sign and exponent, padding starts at byte 10
                std::memcpy(&prefix, reinterpret_cast<const unsigned char*>(value) + 6, sizeof(prefix));
                return prefix - prefix_start;
            }

            static void set_niche(T* value, niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                const std::uint64_t prefix = prefix_start + index;
                const std::uint64_t repr[2]{(prefix & 0xffffu) << 48, prefix >> 16};
                std::memcpy(value, repr, sizeof(T));
            }
        };

        template<typename T, bool SignalingNaN>
        struct float128 {
        private:
            // The prefix holds the sign (1 bit), exponent (15 bits), and high 16 bits of the fraction, including its quiet bit
            // It is the last four bytes on little-endian targets and the first four on big-endian targets
            // The low 96 fraction bits are ignored
            static constexpr std::size_t high_word = std::endian::native == std::endian::little ? 1 : 0;
            static constexpr std::size_t prefix_offset = std::endian::native == std::endian::little ? 12 : 0;
            // Use negative NaNs with a nonzero payload even for niche index zero.
            static constexpr std::uint32_t prefix_start = SignalingNaN ? 0xffff5e00u : 0xffffde00u;

        public:
            static constexpr niche_index niche_count = 256;

            OPTION_NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
            static niche_index get_niche(const T* value) noexcept {
                std::uint32_t prefix;
                std::memcpy(&prefix, reinterpret_cast<const unsigned char*>(value) + prefix_offset, sizeof(prefix));
                return prefix - prefix_start;
            }

            static void set_niche(T* value, niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                const std::uint64_t prefix = prefix_start + index;
                std::uint64_t repr[2]{};
                repr[high_word] = prefix << 32;
                std::memcpy(value, repr, sizeof(T));
            }
        };

        template<typename T, std::size_t N>
        struct std_array {
        private:
            using traits = niche_traits<T, standard>;
        public:
            static constexpr niche_index niche_count = N > 0 ? traits::niche_count : 0;

            static constexpr niche_index get_niche(const std::array<T, N>* const value) noexcept {
                return traits::get_niche(OPTION_ADDRESSOF((*value)[0]));
            }
            static constexpr void set_niche(std::array<T, N>* const value, const niche_index index) noexcept {
                OPTION_VERIFY(index < niche_count, "Niche index is out of range");
                traits::set_niche(OPTION_ADDRESSOF((*value)[0]), index);
            }
        };
    }

    enum class fp_niche_type {
        prefer_signaling_nan,
        quiet_nan,
        signaling_nan,
    };

    template<typename T, fp_niche_type NicheType>
    constexpr auto determine_floating_point_strategy() noexcept {
        using namespace policy_strategies;

        // Exclude arrays and nonobjects before instantiating numeric_limits.
        if constexpr (!OPTION_IS_CLASS(T) && !OPTION_IS_UNION(T) && !OPTION_IS_ARRAY(T) && OPTION_IS_OBJECT(T)) {
            using limits = std::numeric_limits<T>;
            constexpr bool signaling = NicheType == fp_niche_type::signaling_nan || (
                NicheType == fp_niche_type::prefer_signaling_nan && (!limits::is_specialized || limits::has_signaling_NaN)
            );
            static_assert(std::endian::native == std::endian::little || std::endian::native == std::endian::big, "Unsupported native endianness");

            // Extended types can lack numeric_limits specializations in strict C++20.
            // Older GCC on AArch64 defines the FLT16 macros for __fp16, but has no _Float16.
#if defined(__FLT16_MANT_DIG__) && __FLT16_MANT_DIG__ == 11 && __FLT16_MAX_EXP__ == 16 && !(OPTION_GCC && OPTION_ARM64 && __GNUC__ < 13)
            if constexpr (OPTION_IS_SAME(T, _Float16) && sizeof(_Float16) == 2) {
                return float16<T, signaling>{};
            } else
#endif
#if (OPTION_GCC && __GNUC__ >= 13 && defined(__BFLT16_MANT_DIG__)) || (OPTION_CLANG && __clang_major__ >= 17 && (OPTION_X64 || OPTION_ARM64 || (defined(__i386__) && defined(__SSE2__))))
            if constexpr (OPTION_IS_SAME(T, __bf16) && sizeof(__bf16) == 2) {
                return bfloat16<T, signaling>{};
            } else
#endif
#if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT32_MANT_DIG__) && __FLT32_MANT_DIG__ == 24 && __FLT32_MAX_EXP__ == 128
            if constexpr (OPTION_IS_SAME(T, _Float32) && sizeof(_Float32) == 4) {
                return float32<T, signaling>{};
            } else
#endif
#if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT64_MANT_DIG__) && __FLT64_MANT_DIG__ == 53 && __FLT64_MAX_EXP__ == 1024
            if constexpr (OPTION_IS_SAME(T, _Float64) && sizeof(_Float64) == 8) {
                return float64<T, signaling>{};
            } else
#endif
#if !defined(__mips__) || defined(__mips_nan2008)
    #if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT128_MANT_DIG__) && __FLT128_MANT_DIG__ == 113 && __FLT128_MAX_EXP__ == 16384
            if constexpr (OPTION_IS_SAME(T, _Float128) && sizeof(_Float128) == 16) {
                return float128<T, signaling>{};
            } else
    #endif
    #if defined(__SIZEOF_FLOAT128__)
            if constexpr (OPTION_IS_SAME(T, __float128) && sizeof(__float128) == 16) {
                return float128<T, signaling>{};
            } else
    #endif
#endif
#if OPTION_GCC && defined(__SIZEOF_FLOAT80__) && (OPTION_X64 || defined(__i386__))
            if constexpr (OPTION_IS_SAME(T, __float80) && (sizeof(__float80) == 12 || sizeof(__float80) == 16)) {
                return float80<T, signaling>{};
            } else
#endif
            if constexpr (!(limits::is_iec559 && limits::radix == 2 && (limits::has_signaling_NaN || limits::has_quiet_NaN))) {
                return no_niches{};
            } else if constexpr (sizeof(T) == 2 && limits::digits == 11 && limits::max_exponent == 16) {
                return float16<T, signaling>{};
            } else if constexpr (sizeof(T) == 2 && limits::digits == 8 && limits::max_exponent == 128) {
                return bfloat16<T, signaling>{};
            } else if constexpr (sizeof(T) == 8 && limits::digits == 53 && limits::max_exponent == 1024) {
                return float64<T, signaling>{};
            } else if constexpr (sizeof(T) == 4 && limits::digits == 24 && limits::max_exponent == 128) {
                return float32<T, signaling>{};
#if OPTION_X64 || defined(__i386__) || defined(_M_IX86)
            } else if constexpr (limits::max_exponent == 16384 && limits::digits == 64 && (sizeof(T) == 12 || sizeof(T) == 16)) {
                return float80<T, signaling>{};
#endif
#if !defined(__mips__) || defined(__mips_nan2008)
            // Legacy MIPS reverses the quiet bit.
            } else if constexpr (limits::max_exponent == 16384 && limits::digits == 113 && sizeof(T) == 16) {
                return float128<T, signaling>{};
#endif
            } else {
                return no_niches{};
            }
        } else {
            return no_niches{};
        }
    }

    // from rough compile time microbenchmarks in fastest->slowest order:
    // 1. Full struct specialization (baseline)
    // 2. Partial struct specialization ~1.26x slower than previous (~1.26x slower than baseline)
    // 3. if constexpr chain            ~1.94x slower than previous (~2.44x slower than baseline)
    // 4. Pointer function overloads    ~1.50x slower than previous (~3.67x slower than baseline)
    // 5. requires overloads            ~2.01x slower than previous (~7.4x slower than baseline)

    template<typename T>
    struct dispatch_niche_strategy {
        static constexpr auto determine() {
            using namespace policy_strategies;

#if OPTION_SIZEOF_POINTER == 8 || OPTION_SIZEOF_POINTER == 4
            // T may be a function pointer so we need to check if on this current platform function pointers are implemented as regular ones
            if constexpr (OPTION_IS_POINTER(T)) {
                if constexpr (sizeof(T) == sizeof(void*)) {
                    return pointer<T>{};
                } else {
                    return no_niches{};
                }
            } else
#endif
            if constexpr (constexpr auto fp_strategy = determine_floating_point_strategy<T, fp_niche_type::prefer_signaling_nan>();
                fp_strategy.niche_count != 0) {
                // not returning just fp_strategy to avoid Clang's -Wnrvo warning
                return decltype(fp_strategy){};
            } else if constexpr (opt::is_option_v<T>) {
                if constexpr (T::traits_type::niche_count >= 1) {
                    return inherited_niche<T>{};
                } else {
                    return engagement_flag_niche<T>{};
                }
            } else {
                return no_niches{};
            }
        }
    };
    template<typename T, typename Policy>
    struct dispatch_niche_strategy<option<T, Policy>> {
        static constexpr auto determine() {
            using option_type = option<T, Policy>;
            if constexpr (option_type::traits_type::niche_count >= 1) {
                return policy_strategies::inherited_niche<option_type>{};
            } else {
                return policy_strategies::engagement_flag_niche<option_type>{};
            }
        }
    };
    template<>
    struct dispatch_niche_strategy<bool> {
        static constexpr policy_strategies::boolean determine();
    };
    template<typename T, std::size_t N>
    struct dispatch_niche_strategy<std::array<T, N>> {
        static constexpr policy_strategies::std_array<T, N> determine();
    };
}

// describes ways to access niche states of a type T with standard policy
// for any T it can be overridden by specializing niche_traits
// to disable set static constexpr field niche_count to 0
template<typename T>
struct niche_traits<T, standard> : decltype(impl::dispatch_niche_strategy<T>::determine()) {};

template<typename T>
struct niche_traits<T, flag> {
    // force to always use separate engagement flag instead of relying on niche optimization
    static constexpr niche_index niche_count = 0;
};

template<typename T>
struct niche_traits<T, must_niche> : niche_traits<T, standard> {
    // we inherit from niche_traits<T, standard> rather than decltype(impl::determine_niche_strategy<T>())
    // because this allows users to specialize niche_traits, so this preserves their custom niche implementation

    // enforce to not store a boolean flag and use a niche
    static_assert(niche_traits<T, standard>::niche_count > 0, "opt::option<T, opt::must_niche> requires at least one available niche");
};

template<typename T, auto Value>
struct niche_traits<T, niche<Value>> {
    static_assert(OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T), "opt::niche<Value> requires a trivially destructible T");
    static_assert(OPTION_IS_NOTHROW_CONSTRUCTIBLE(T, decltype((Value))), "opt::niche<Value> requires a nothrow-constructible sentinel");

    // use niche value provided by Value
    static constexpr niche_index niche_count = 1;

    static constexpr niche_index get_niche(const T* const value) noexcept {
        return *value == Value ? 0u : 1u;
    }
    static constexpr void set_niche(T* const value, const niche_index index) noexcept {
        OPTION_VERIFY(index == 0, "Niche index is out of range");
        std::construct_at(value, Value);
    }
};

template<typename T, auto Member>
struct niche_traits<T, member<Member>> {
private:
    using member_type = typename impl::member_type<decltype(Member)>::type;
    using member_traits = niche_traits<member_type, standard>;
public:
    // use niches of the data member field of class/struct T
    static constexpr niche_index niche_count = member_traits::niche_count;

    static constexpr niche_index get_niche(const T* const value) noexcept {
        return member_traits::get_niche(OPTION_ADDRESSOF(value->*Member));
    }
    static constexpr void set_niche(T* const value, const niche_index index) noexcept {
        member_traits::set_niche(OPTION_ADDRESSOF(value->*Member), index);
    }
};

// (std::numeric_limits<T>::max) and (std::numeric_limits<T>::min) are inside parentheses due to WinAPI defining min and max are macros
template<typename T>
struct niche_traits<T, max> : niche_traits<T, niche<(std::numeric_limits<T>::max)()>> {};

template<typename T>
struct niche_traits<T, min> : niche_traits<T, niche<(std::numeric_limits<T>::min)()>> {};

template<typename T>
struct niche_traits<T, qnan> : decltype(impl::determine_floating_point_strategy<T, impl::fp_niche_type::quiet_nan>()) {};

template<typename T>
struct niche_traits<T, snan> : decltype(impl::determine_floating_point_strategy<T, impl::fp_niche_type::signaling_nan>()) {};

// https://eel.is/c++draft/optional

template<typename T, typename Policy = standard>
class OPTION_CONSUMABLE(unknown) option {
    // consumed == no value / disengaged
    // unconsumed == has value / engaged
    // unknown == maybe no value or has value / maybe engaged or disengaged

    // remove cv because option_storage already stores non-cv value, so when passing it to niche_traits, its type must match
    using niche_traits_t = niche_traits<OPTION_REMOVE_CV(T), Policy>;
    using storage_t = impl::option_storage<T, niche_traits_t>;

    storage_t storage;

    template<typename, typename>
    friend class option;
    template<typename>
    friend struct impl::policy_strategies::inherited_niche;
    template<typename>
    friend struct impl::policy_strategies::engagement_flag_niche;
public:
    using value_type = T;
    // https://eel.is/c++draft/optional#iterators
    using iterator = impl::option_iterator<T>;
    using const_iterator = impl::option_iterator<const T>;

    using policy_type = Policy; // extension
    using traits_type = niche_traits_t; // extension

    static_assert(OPTION_IS_DESTRUCTIBLE(T), "instantiation of opt::option with a non-destructible type is ill-formed");
    static_assert(!OPTION_IS_SAME(OPTION_REMOVE_CV(T), std::in_place_t), "instantiation of opt::option with std::in_place_t is ill-formed");
    static_assert(!OPTION_IS_SAME(OPTION_REMOVE_CV(T), opt::none_t), "instantiation of opt::option with opt::none_t is ill-formed");
    static_assert(!OPTION_IS_ARRAY(T), "instantiation of opt::option with an array type is ill-formed");

    // https://eel.is/c++draft/optional.optional#general-2

    // https://eel.is/c++draft/optional.optional#lib:optional,constructor
    // not trivially default constructible ("= default") since it produces worse codegen than non trivial one
    OPTION_RETURN_TYPESTATE(consumed)
    constexpr option() noexcept {}
    OPTION_RETURN_TYPESTATE(consumed)
    constexpr option(none_t) noexcept {}

    // https://eel.is/c++draft/optional.optional#lib:optional,constructor_
    OPTION_RETURN_TYPESTATE(unknown)
    option(const option&) = default;
    // https://eel.is/c++draft/optional.optional#lib:optional,constructor__
    OPTION_RETURN_TYPESTATE(unknown)
    option(option&&) = default;

    // https://eel.is/c++draft/optional.optional#lib:optional,constructor_____
    template<typename U = OPTION_REMOVE_CV(T)> requires(
        OPTION_IS_CONSTRUCTIBLE(T, U)
        && !OPTION_IS_SAME(OPTION_REMOVE_CVREF(U), std::in_place_t)
        && !OPTION_IS_SAME(OPTION_REMOVE_CVREF(U), option)
        && !(OPTION_IS_SAME(OPTION_REMOVE_CVREF(T), bool) && opt::is_option_v<OPTION_REMOVE_CVREF(U)>)
    )
    OPTION_RETURN_TYPESTATE(unconsumed)
    constexpr explicit(!OPTION_IS_CONVERTIBLE(U, T)) option(U&& value)
        : storage(std::in_place, static_cast<U&&>(value)) {}

    // https://eel.is/c++draft/optional.optional#lib:optional,constructor______
    // `!OPTION_IS_SAME(U, T)` excludes the same-type case, which is already handled by the
    // copy constructor. Apart from avoiding a redundant candidate it also keeps GCC from
    // evaluating `is_constructible_v<T, T>` while substituting this constructor, which is
    // self-referential for types constructible from `option<T>` (see the assignment operators below).
    template<typename U> requires(
        !OPTION_IS_SAME(U, T)
        && OPTION_IS_CONSTRUCTIBLE(T, const U&)
        && !OPTION_IS_SAME(OPTION_REMOVE_CVREF(T), bool) && !(
            OPTION_IS_CONSTRUCTIBLE(T, const option<U>) || OPTION_IS_CONSTRUCTIBLE(T, const option<U>&) ||
            OPTION_IS_CONSTRUCTIBLE(T, option<U>) || OPTION_IS_CONSTRUCTIBLE(T, option<U>&) ||
            OPTION_IS_CONVERTIBLE(const option<U>, T) || OPTION_IS_CONVERTIBLE(const option<U>&, T) ||
            OPTION_IS_CONVERTIBLE(option<U>, T) || OPTION_IS_CONVERTIBLE(option<U>&, T)
        )
    )
    OPTION_RETURN_TYPESTATE(unknown)
    constexpr explicit(!OPTION_IS_CONVERTIBLE(const U&, T)) option(const option<U>& other) {
        this->storage.construct_from_another(other.storage);
    }

    // https://eel.is/c++draft/optional.optional#lib:optional,constructor_______
    template<typename U> requires(
        !OPTION_IS_SAME(U, T)
        && OPTION_IS_CONSTRUCTIBLE(T, U)
        && !OPTION_IS_SAME(OPTION_REMOVE_CVREF(T), bool) && !(
            OPTION_IS_CONSTRUCTIBLE(T, const option<U>) || OPTION_IS_CONSTRUCTIBLE(T, const option<U>&) ||
            OPTION_IS_CONSTRUCTIBLE(T, option<U>) || OPTION_IS_CONSTRUCTIBLE(T, option<U>&) ||
            OPTION_IS_CONVERTIBLE(const option<U>, T) || OPTION_IS_CONVERTIBLE(const option<U>&, T) ||
            OPTION_IS_CONVERTIBLE(option<U>, T) || OPTION_IS_CONVERTIBLE(option<U>&, T)
        )
    )
    OPTION_RETURN_TYPESTATE(unknown)
    constexpr explicit(!OPTION_IS_CONVERTIBLE(U, T)) option(option<U>&& other) {
        this->storage.construct_from_another(static_cast<option<U>&&>(other).storage);
    }

    // https://eel.is/c++draft/optional.optional#lib:optional,constructor___
    template<class... Args> requires(OPTION_IS_CONSTRUCTIBLE(T, Args...))
    OPTION_RETURN_TYPESTATE(unconsumed)
    constexpr explicit option(std::in_place_t, Args&&... args)
        : storage(std::in_place, static_cast<Args&&>(args)...) {}

    // https://eel.is/c++draft/optional.optional#lib:optional,constructor____
    template<class U, class... Args> requires(OPTION_IS_CONSTRUCTIBLE(T, std::initializer_list<U>&, Args...))
    OPTION_RETURN_TYPESTATE(unconsumed)
    constexpr explicit option(std::in_place_t, std::initializer_list<U> ilist, Args&&... args)
        : storage(std::in_place, ilist, static_cast<Args&&>(args)...) {}

    // https://eel.is/c++draft/optional.optional#lib:operator=,optional_
    OPTION_SET_TYPESTATE(unknown)
    option& operator=(const option&) = default;
    // https://eel.is/c++draft/optional.optional#lib:operator=,optional__
    OPTION_SET_TYPESTATE(unknown)
    option& operator=(option&&) = default;

    // https://eel.is/c++draft/optional.optional#lib:operator=,optional
    OPTION_SET_TYPESTATE(consumed)
    constexpr option& operator=(none_t) noexcept {
        storage.reset();
        return *this;
    }

    // https://eel.is/c++draft/optional.optional#lib:operator=,optional___
    template<typename U = OPTION_REMOVE_CV(T)> requires(
        !OPTION_IS_SAME(OPTION_REMOVE_CVREF(U), option)
        && OPTION_IS_CONSTRUCTIBLE(T, U) && OPTION_IS_ASSIGNABLE(T&, U)
        && !(OPTION_IS_SCALAR(T) && OPTION_IS_SAME(T, OPTION_DECAY(U)))
    )
    OPTION_SET_TYPESTATE(unconsumed)
    constexpr option& operator=(U&& value) {
        if constexpr (OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)
                  && OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, U)
                  && OPTION_IS_TRIVIALLY_ASSIGNABLE(T&, U)) {
            // Constructing over a live trivially-destructible object is fine, and
            // trivial construct == trivial assign, so there's no reason to branch.
            // improves codegen
            this->storage.construct(static_cast<U&&>(value));
        } else {
            if (this->has_value()) {
                this->storage.value = static_cast<U&&>(value);
                OPTION_VERIFY(this->storage.has_value(), "Inconsistent niche policy: convertion assigning a value produced the empty niche");
            } else {
                this->storage.construct(static_cast<U&&>(value));
            }
        }
        return *this;
    }

    // https://eel.is/c++draft/optional.optional#lib:operator=,optional____
    // `!OPTION_IS_SAME(U, T)` excludes the same-type case handled by the copy assignment
    // operator. It must come first: otherwise GCC evaluates `is_constructible_v<T, T>` while
    // substituting this operator for `option<T> = option<T>`, and for a T constructible from
    // `option<T>` that query depends on itself.
    template<typename U> requires(
        !OPTION_IS_SAME(U, T)
        && OPTION_IS_CONSTRUCTIBLE(T, const U&) && OPTION_IS_ASSIGNABLE(T&, const U&)
        && !(
            OPTION_IS_CONSTRUCTIBLE(T, const option<U>) || OPTION_IS_CONSTRUCTIBLE(T, const option<U>&) ||
            OPTION_IS_CONSTRUCTIBLE(T, option<U>) || OPTION_IS_CONSTRUCTIBLE(T, option<U>&) ||
            OPTION_IS_CONVERTIBLE(const option<U>, T) || OPTION_IS_CONVERTIBLE(const option<U>&, T) ||
            OPTION_IS_CONVERTIBLE(option<U>, T) || OPTION_IS_CONVERTIBLE(option<U>&, T) ||
            OPTION_IS_ASSIGNABLE(T&, const option<U>) || OPTION_IS_ASSIGNABLE(T&, const option<U>&) ||
            OPTION_IS_ASSIGNABLE(T&, option<U>) || OPTION_IS_ASSIGNABLE(T&, option<U>&)
        )
    )
    OPTION_SET_TYPESTATE(unknown)
    constexpr option& operator=(const option<U>& other) {
        this->storage.assign_from_another(other.storage);
        return *this;
    }

    // https://eel.is/c++draft/optional.optional#lib:operator=,optional_____
    template<typename U> requires(
        !OPTION_IS_SAME(U, T)
        && OPTION_IS_CONSTRUCTIBLE(T, U) && OPTION_IS_ASSIGNABLE(T&, U)
        && !(
            OPTION_IS_CONSTRUCTIBLE(T, const option<U>) || OPTION_IS_CONSTRUCTIBLE(T, const option<U>&) ||
            OPTION_IS_CONSTRUCTIBLE(T, option<U>) || OPTION_IS_CONSTRUCTIBLE(T, option<U>&) ||
            OPTION_IS_CONVERTIBLE(const option<U>, T) || OPTION_IS_CONVERTIBLE(const option<U>&, T) ||
            OPTION_IS_CONVERTIBLE(option<U>, T) || OPTION_IS_CONVERTIBLE(option<U>&, T) ||
            OPTION_IS_ASSIGNABLE(T&, const option<U>) || OPTION_IS_ASSIGNABLE(T&, const option<U>&) ||
            OPTION_IS_ASSIGNABLE(T&, option<U>) || OPTION_IS_ASSIGNABLE(T&, option<U>&)
        )
    )
    OPTION_SET_TYPESTATE(unknown)
    constexpr option& operator=(option<U>&& other) {
        this->storage.assign_from_another(static_cast<option<U>&&>(other).storage);
        return *this;
    }

    // https://eel.is/c++draft/optional.optional#lib:has_value,optional
    OPTION_TEST_TYPESTATE(unconsumed) OPTION_PURE
    [[nodiscard]] constexpr bool has_value() const noexcept {
        return this->storage.has_value();
    }

    // https://eel.is/c++draft/optional.optional#lib:reset,optional
    OPTION_SET_TYPESTATE(consumed)
    constexpr void reset() noexcept {
        this->storage.reset();
    }

    // https://eel.is/c++draft/optional.assign#lib:emplace,optional
    template<typename... Args> requires(OPTION_IS_CONSTRUCTIBLE(T, Args...))
    OPTION_SET_TYPESTATE(unconsumed)
    constexpr T& emplace(Args&&... args) OPTION_LIFETIMEBOUND {
        // if exception is thrown during the call to T's ctor, option must not contain a value and the previous value must be dtored.
        if constexpr (OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T) && OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, Args...)) {
            // No observable destruction or construction effects, so we don't need to transition through the unengaged state (improves codegen)
            this->storage.construct(static_cast<Args&&>(args)...);
        } else {
            this->storage.reset();
            this->storage.construct(static_cast<Args&&>(args)...);
        }
        return this->storage.value;
    }
    // https://eel.is/c++draft/optional.assign#lib:emplace,optional_
    template<typename U, typename... Args> requires(OPTION_IS_CONSTRUCTIBLE(T, std::initializer_list<U>&, Args...))
    OPTION_SET_TYPESTATE(unconsumed)
    constexpr T& emplace(std::initializer_list<U> ilist, Args&&... args) OPTION_LIFETIMEBOUND {
        if constexpr (OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T) && OPTION_IS_TRIVIALLY_CONSTRUCTIBLE(T, std::initializer_list<U>&, Args...)) {
            // see emplace(Args&&...)
            this->storage.construct(ilist, static_cast<Args&&>(args)...);
        } else {
            this->storage.reset();
            this->storage.construct(ilist, static_cast<Args&&>(args)...);
        }
        return this->storage.value;
    }

    // https://eel.is/c++draft/optional.swap
    OPTION_SET_TYPESTATE(unknown)
    constexpr void swap(option& other) noexcept(OPTION_IS_NOTHROW_CONSTRUCTIBLE(T, T&&) && std::is_nothrow_swappable_v<T>) {
        // https://github.com/microsoft/STL/blob/da52dc0fcadbd83690cfd1ed32408d2847439493/stl/inc/optional#L422-L447

        if constexpr (impl::is_trivially_swappable_v<T>) {
            if (!OPTION_IS_CONSTANT_EVALUATED()) {
                // for trivially swappable types improves codegen

                // static_cast<void*> and static_cast<const void*> are to avoid -Wclass-memaccess warning on GCC
                alignas(storage_t) unsigned char tmp[sizeof(storage_t)];
                std::memcpy(static_cast<void*>(&tmp), static_cast<const void*>(&this->storage), sizeof(storage_t));
                std::memcpy(static_cast<void*>(&this->storage), static_cast<const void*>(&other.storage), sizeof(storage_t));
                std::memcpy(static_cast<void*>(&other.storage), static_cast<const void*>(&tmp), sizeof(storage_t));
                return;
            }
        }
        if (this->has_value() == other.has_value()) {
            if (this->has_value()) {
                using std::swap;
                swap(this->storage.value, other.storage.value);
                OPTION_VERIFY(this->has_value() && other.has_value(), "Inconsistent niche policy: swapping engaged values produced an empty niche");
            }
        } else {
            if (this->has_value()) {
                other.storage.construct(static_cast<option&&>(*this).storage.value);
                this->reset();
            } else {
                this->storage.construct(static_cast<option&&>(other).storage.value);
                other.storage.reset();
            }
        }
    }

    // https://eel.is/c++draft/optional#iterators
    [[nodiscard]] constexpr iterator begin() noexcept OPTION_LIFETIMEBOUND {
        return iterator{OPTION_ADDRESSOF(this->storage.value)};
    }
    [[nodiscard]] constexpr const_iterator begin() const noexcept OPTION_LIFETIMEBOUND {
        return const_iterator{OPTION_ADDRESSOF(this->storage.value)};
    }
    [[nodiscard]] constexpr iterator end() noexcept OPTION_LIFETIMEBOUND {
        // NOTE: written as begin() + has_value() (the standard's literal wording, see https://eel.is/c++draft/optional#iterators)
        // instead of iterator{OPTION_ADDRESSOF(storage.value) + has_value()}. Both are semantically equivalent, but the latter performs pointer
        // arithmetic on the unqualified T* and only then converts to const T*, which GCC >= 8.1 fails to constant-evaluate for const-qualified
        // option_iterator (see GCC PR c++/XXXXXX). Doing the arithmetic on the already-converted const T* stored in the iterator avoids that.
        return begin() + (this->storage.has_value() ? 1 : 0);
    }
    [[nodiscard]] constexpr const_iterator end() const noexcept OPTION_LIFETIMEBOUND {
        return begin() + (this->storage.has_value() ? 1 : 0); // same as above
    }

    // not sure if i should remove "unknown" state available since it may be useful to detect bugs on accessing option from function argument
    // which's state is unknown
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr T& get() & OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot access value of empty opt::option");
        return this->storage.value;
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr const T& get() const& OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot access value of empty opt::option");
        return this->storage.value;
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr T&& get() && OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot access value of empty opt::option");
        return static_cast<T&&>(this->storage.value);
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr const T&& get() const&& OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot access value of empty opt::option");
        return static_cast<const T&&>(this->storage.value);
    }

    // on purpose no clang's consumed annotation attributes
    [[nodiscard]] OPTION_PURE constexpr T& get_unchecked() & OPTION_LIFETIMEBOUND {
        return this->storage.value;
    }
    [[nodiscard]] OPTION_PURE constexpr const T& get_unchecked() const& OPTION_LIFETIMEBOUND {
        return this->storage.value;
    }
    [[nodiscard]] OPTION_PURE constexpr T&& get_unchecked() && OPTION_LIFETIMEBOUND {
        return static_cast<T&&>(this->storage.value);
    }
    [[nodiscard]] OPTION_PURE constexpr const T&& get_unchecked() const&& OPTION_LIFETIMEBOUND {
        return static_cast<const T&&>(this->storage.value);
    }

    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr const T* operator->() const noexcept OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot dereference empty opt::option");
        return OPTION_ADDRESSOF(this->storage.value);
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr T* operator->() noexcept OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot dereference empty opt::option");
        return OPTION_ADDRESSOF(this->storage.value);
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr T& operator*() & noexcept OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot dereference empty opt::option");
        return this->storage.value;
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr const T& operator*() const& noexcept OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot dereference empty opt::option");
        return this->storage.value;
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr T&& operator*() && noexcept OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot dereference empty opt::option");
        return static_cast<T&&>(this->storage.value);
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown") OPTION_PURE
    [[nodiscard]] constexpr const T&& operator*() const&& noexcept OPTION_LIFETIMEBOUND {
        OPTION_VERIFY(this->storage.has_value(), "cannot dereference empty opt::option");
        return static_cast<const T&&>(this->storage.value);
    }

    // https://eel.is/c++draft/optional.optional#optional.observe
    // no OPTION_PURE since clang treats it as nounwind in IR which means throwing is UB
    OPTION_CALLABLE_WHEN("unconsumed", "unknown")
    [[nodiscard]] constexpr T& value() & OPTION_LIFETIMEBOUND {
        if (!this->storage.has_value()) {
            impl::throw_bad_option();
        }
        return this->storage.value;
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown")
    [[nodiscard]] constexpr const T& value() const& OPTION_LIFETIMEBOUND {
        if (!this->storage.has_value()) {
            impl::throw_bad_option();
        }
        return this->storage.value;
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown")
    [[nodiscard]] constexpr T&& value() && OPTION_LIFETIMEBOUND {
        if (!this->storage.has_value()) {
            impl::throw_bad_option();
        }
        return static_cast<T&&>(this->storage.value);
    }
    OPTION_CALLABLE_WHEN("unconsumed", "unknown")
    [[nodiscard]] constexpr const T&& value() const&& OPTION_LIFETIMEBOUND {
        if (!this->storage.has_value()) {
            impl::throw_bad_option();
        }
        return static_cast<const T&&>(this->storage.value);
    }

    // https://eel.is/c++draft/optional.optional#lib:value_or,optional
    template<typename U = OPTION_REMOVE_CV(T)>
    [[nodiscard]] constexpr OPTION_RETURN_REMOVE_CV(T) value_or(U&& v) const& {
        using uncv_t = OPTION_REMOVE_CV(T);
        // is_convertible instead of the is_copy_constructible (LWG 3424)
        static_assert(OPTION_IS_CONVERTIBLE(const T&, uncv_t), "opt::option::value_or: const T& must be convertible to remove_cv_t<T>");
        static_assert(OPTION_IS_CONVERTIBLE(U&&, uncv_t), "opt::option::value_or: U must be convertible to remove_cv_t<T>");
        // if statement instead of ternary (LWG 4281/4406)
        if (this->storage.has_value()) {
            return this->storage.value;
        } else {
            // no static_cast<uncv_t> (LWG 4406)
            return static_cast<U&&>(v);
        }
    }
    // https://eel.is/c++draft/optional.optional#lib:value_or,optional_
    template<typename U = OPTION_REMOVE_CV(T)>
    [[nodiscard]] constexpr OPTION_RETURN_REMOVE_CV(T) value_or(U&& v) && {
        using uncv_t = OPTION_REMOVE_CV(T);
        // is_convertible instead of the is_move_constructible (LWG 3424)
        static_assert(OPTION_IS_CONVERTIBLE(T, uncv_t), "opt::option::value_or: T must be convertible to remove_cv_t<T>");
        static_assert(OPTION_IS_CONVERTIBLE(U&&, uncv_t), "opt::option::value_or: U must be convertible to remove_cv_t<T>");
        // if statement instead of ternary (LWG 4281/4406)
        if (this->storage.has_value()) {
            return static_cast<T&&>(this->storage.value);
        } else {
            // no static_cast<uncv_t> (LWG 4406)
            return static_cast<U&&>(v);
        }
    }
};

template<class T>
option(T) -> option<T>;

namespace impl {
    template<typename From, typename To>
    concept core_convertible_to = requires(void (*consumer)(To), From (*producer)()) {
        // producer() returns prvalue instead of rvalue like std::declval does
        consumer(producer());
    };
}

// https://eel.is/c++draft/optional#lib:operator==,optional
template<typename T1, typename P1, typename T2, typename P2> OPTION_NO_SANITIZE("bool")
constexpr bool operator==(const option<T1, P1>& x, const option<T2, P2>& y) requires requires {
    { x.get() == y.get() } -> impl::core_convertible_to<bool>;
} {
    // Only small integral values with the same flag-based layout have a shared canonical representation.
    // Volatile values are excluded because reads of inactive union members can't be elided.
    if constexpr (OPTION_IS_INTEGRAL(T1) && OPTION_IS_SAME(OPTION_REMOVE_CV(T1), OPTION_REMOVE_CV(T2))
        && option<T1, P1>::traits_type::niche_count == 0 && option<T2, P2>::traits_type::niche_count == 0
        && sizeof(T1) <= OPTION_CANONICAL_REPR_THRESHOLD
        && !OPTION_IS_VOLATILE(T1) && !OPTION_IS_VOLATILE(T2))
    {
        if (!OPTION_IS_CONSTANT_EVALUATED()) {
            if constexpr (sizeof(x) == sizeof(y)) {
#if !OPTION_MSVC || OPTION_CLANG
                return std::memcmp(&x, &y, sizeof(x)) == 0;
#else
                if constexpr (sizeof(x) <= sizeof(void*)) {
                    typename impl::uint_holder<sizeof(x)>::type a = 0;
                    typename impl::uint_holder<sizeof(y)>::type b = 0;
                    std::memcpy(&a, &x, sizeof(x));
                    std::memcpy(&b, &y, sizeof(y));
                    return a == b;
                } else if constexpr (sizeof(x) <= sizeof(void*) * 2) {
                    constexpr auto word_size = sizeof(std::uintptr_t);
                    std::uintptr_t a0;
                    typename impl::uint_holder<sizeof(x) - word_size>::type a1;
                    std::uintptr_t b0;
                    typename impl::uint_holder<sizeof(y) - word_size>::type b1;
                    std::memcpy(&a0, &x, word_size);
                    std::memcpy(&a1, reinterpret_cast<const char*>(&x) + word_size, sizeof(x) - word_size);
                    std::memcpy(&b0, &y, word_size);
                    std::memcpy(&b1, reinterpret_cast<const char*>(&y) + word_size, sizeof(y) - word_size);
                    return ((a0 ^ b0) | (a1 ^ b1)) == 0;
                }
#endif
            }
        }
    }
    if (!x.has_value()) {
        return !y.has_value();
    }
    if (!y.has_value()) {
        return false;
    }
    return x.get() == y.get();
}
// https://eel.is/c++draft/optional#lib:operator!=,optional
template<typename T1, typename P1, typename T2, typename P2>
constexpr bool operator!=(const option<T1, P1>& x, const option<T2, P2>& y) requires requires {
    { x.get() != y.get() } -> impl::core_convertible_to<bool>;
} {
    if (!x.has_value()) {
        return y.has_value();
    }
    if (!y.has_value()) {
        return true;
    }
    return x.get() != y.get();
}

template<typename T1, typename P1, typename T2, typename P2>
constexpr bool operator<(const option<T1, P1>& x, const option<T2, P2>& y) requires requires {
    { x.get() < y.get() } -> impl::core_convertible_to<bool>;
} {
    if (!y.has_value()) {
        return false;
    }
    if (!x.has_value()) {
        return true;
    }
    return x.get() < y.get();
}

template<typename T1, typename P1, typename T2, typename P2>
constexpr bool operator>(const option<T1, P1>& x, const option<T2, P2>& y) requires requires {
    { x.get() > y.get() } -> impl::core_convertible_to<bool>;
} {
    if (!x.has_value()) {
        return false;
    }
    if (!y.has_value()) {
        return true;
    }
    return x.get() > y.get();
}

template<typename T1, typename P1, typename T2, typename P2>
constexpr bool operator<=(const option<T1, P1>& x, const option<T2, P2>& y) requires requires {
    { x.get() <= y.get() } -> impl::core_convertible_to<bool>;
} {
    if (!x.has_value()) {
        return true;
    }
    if (!y.has_value()) {
        return false;
    }
    return x.get() <= y.get();
}

template<typename T1, typename P1, typename T2, typename P2>
constexpr bool operator>=(const option<T1, P1>& x, const option<T2, P2>& y) requires requires {
    { x.get() >= y.get() } -> impl::core_convertible_to<bool>;
} {
    if (!y.has_value()) {
        return true;
    }
    if (!x.has_value()) {
        return false;
    }
    return x.get() >= y.get();
}

// https://eel.is/c++draft/optional#lib:operator%3c=%3e,optional
template<typename T1, typename P1, typename T2, typename P2> requires std::three_way_comparable_with<T1, T2>
constexpr std::compare_three_way_result_t<T1, T2> operator<=>(const option<T1, P1>& x, const option<T2, P2>& y) {
    if (x.has_value() && y.has_value()) {
        return x.get() <=> y.get();
    }
    return x.has_value() <=> y.has_value();
}

// https://eel.is/c++draft/optional#lib:operator==,optional_
template<typename T, typename P>
constexpr bool operator==(const option<T, P>& x, const none_t) noexcept {
    return !x.has_value();
}

// https://eel.is/c++draft/optional#lib:operator%3c=%3e,optional_
template<typename T, typename P>
constexpr std::strong_ordering operator<=>(const option<T, P>& x, const none_t) noexcept {
    return x.has_value() <=> false;
}


// https://eel.is/c++draft/optional.comp.with.t

// should use impl::is_derived_from_option instead of is_option_v for comparison operators with T?

template<typename T1, typename P1, typename T2> OPTION_NO_SANITIZE("bool")
constexpr bool operator==(const option<T1, P1>& x, const T2& y) requires (!is_option_v<T2>) && requires {
    { x.get() == y } -> impl::core_convertible_to<bool>;
} {
    if constexpr (OPTION_IS_INTEGRAL(T1) && OPTION_IS_INTEGRAL(T2)
        && option<T1, P1>::traits_type::niche_count == 0
        && sizeof(T1) <= OPTION_CANONICAL_REPR_THRESHOLD
        && sizeof(T2) <= OPTION_CANONICAL_REPR_THRESHOLD
        && !OPTION_IS_VOLATILE(T1) && !OPTION_IS_VOLATILE(T2)) {
        if (!OPTION_IS_CONSTANT_EVALUATED()) {
            // improves codegen (requires no_sanitize("bool") attribute)
            return x.has_value() & (x.get_unchecked() == y);
        }
    }
    if (x.has_value()) {
        return x.get() == y;
    }
    return false;
}

template<typename T1, typename T2, typename P2> OPTION_NO_SANITIZE("bool")
constexpr bool operator==(const T1& x, const option<T2, P2>& y) requires (!is_option_v<T1>) && requires {
    { x == y.get() } -> impl::core_convertible_to<bool>;
} {
    if constexpr (OPTION_IS_INTEGRAL(T1) && OPTION_IS_INTEGRAL(T2)
        && option<T2, P2>::traits_type::niche_count == 0
        && sizeof(T1) <= OPTION_CANONICAL_REPR_THRESHOLD
        && sizeof(T2) <= OPTION_CANONICAL_REPR_THRESHOLD
        && !OPTION_IS_VOLATILE(T1) && !OPTION_IS_VOLATILE(T2)) {
        if (!OPTION_IS_CONSTANT_EVALUATED()) {
            // improves codegen (requires no_sanitize("bool") attribute)
            return y.has_value() & (x == y.get_unchecked());
        }
    }
    if (y.has_value()) {
        return x == y.get();
    }
    return false;
}

template<typename T1, typename P1, typename T2>
constexpr bool operator!=(const option<T1, P1>& x, const T2& y) requires (!is_option_v<T2>) && requires {
    { x.get() != y } -> impl::core_convertible_to<bool>;
} {
    if (x.has_value()) {
        return x.get() != y;
    }
    return true;
}

template<typename T1, typename T2, typename P2>
constexpr bool operator!=(const T1& x, const option<T2, P2>& y) requires (!is_option_v<T1>) && requires {
    { x != y.get() } -> impl::core_convertible_to<bool>;
} {
    if (y.has_value()) {
        return x != y.get();
    }
    return true;
}

template<typename T1, typename P1, typename T2>
constexpr bool operator<(const option<T1, P1>& x, const T2& y) requires (!is_option_v<T2>) && requires {
    { x.get() < y } -> impl::core_convertible_to<bool>;
} {
    if (x.has_value()) {
        return x.get() < y;
    }
    return true;
}

template<typename T1, typename T2, typename P2>
constexpr bool operator<(const T1& x, const option<T2, P2>& y) requires (!is_option_v<T1>) && requires {
    { x < y.get() } -> impl::core_convertible_to<bool>;
} {
    if (y.has_value()) {
        return x < y.get();
    }
    return false;
}

template<typename T1, typename P1, typename T2>
constexpr bool operator<=(const option<T1, P1>& x, const T2& y) requires (!is_option_v<T2>) && requires {
    { x.get() <= y } -> impl::core_convertible_to<bool>;
} {
    if (x.has_value()) {
        return x.get() <= y;
    }
    return true;
}

template<typename T1, typename T2, typename P2>
constexpr bool operator<=(const T1& x, const option<T2, P2>& y) requires (!is_option_v<T1>) && requires {
    { x <= y.get() } -> impl::core_convertible_to<bool>;
} {
    if (y.has_value()) {
        return x <= y.get();
    }
    return false;
}

template<typename T1, typename P1, typename T2>
constexpr bool operator>(const option<T1, P1>& x, const T2& y) requires (!is_option_v<T2>) && requires {
    { x.get() > y } -> impl::core_convertible_to<bool>;
} {
    if (x.has_value()) {
        return x.get() > y;
    }
    return false;
}

template<typename T1, typename T2, typename P2>
constexpr bool operator>(const T1& x, const option<T2, P2>& y) requires (!is_option_v<T1>) && requires {
    { x > y.get() } -> impl::core_convertible_to<bool>;
} {
    if (y.has_value()) {
        return x > y.get();
    }
    return true;
}

template<typename T1, typename P1, typename T2>
constexpr bool operator>=(const option<T1, P1>& x, const T2& y) requires (!is_option_v<T2>) && requires {
    { x.get() >= y } -> impl::core_convertible_to<bool>;
} {
    if (x.has_value()) {
        return x.get() >= y;
    }
    return false;
}

template<typename T1, typename T2, typename P2>
constexpr bool operator>=(const T1& x, const option<T2, P2>& y) requires (!is_option_v<T1>) && requires {
    { x >= y.get() } -> impl::core_convertible_to<bool>;
} {
    if (y.has_value()) {
        return x >= y.get();
    }
    return true;
}

namespace impl {
    // https://eel.is/c++draft/optional#concept:is-derived-from-optional
#if OPTION_MSVC // workaround for msvc
    // https://github.com/microsoft/STL/blob/da52dc0fcadbd83690cfd1ed32408d2847439493/stl/inc/optional#L1012-L1020
    template<typename U, typename P>
    void is_derived_from_option_helper(const option<U, P>&);

    template<typename T>
    concept is_derived_from_option = requires(const T& x) {
        is_derived_from_option_helper(x);
    };
#else
    template<typename T>
    concept is_derived_from_option = requires(const T& x) {
        []<typename U, typename P>(const option<U, P>&) {}(x);
    };
#endif
}

// https://eel.is/c++draft/optional#lib:operator%3c=%3e,optional__
template<typename T1, typename P1, typename T2> requires (!impl::is_derived_from_option<T2> && std::three_way_comparable_with<T1, T2>)
constexpr std::compare_three_way_result_t<T1, T2> operator<=>(const option<T1, P1>& x, const T2& y) {
    return x.has_value() ? x.get() <=> y : std::strong_ordering::less;
}

// https://eel.is/c++draft/optional#specalg
template<typename T> requires OPTION_IS_CONSTRUCTIBLE(T, T) && std::is_swappable_v<T>
constexpr void swap(option<T>& x, option<T>& y) noexcept(noexcept(x.swap(y))) {
    x.swap(y);
}

}

template<typename T>
constexpr bool std::ranges::enable_view<opt::option<T>> = true;

OPTION_SUPPRESS_COMMON_WARNINGS_POP
