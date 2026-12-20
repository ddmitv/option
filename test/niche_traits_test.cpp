// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#include <opt/option.hpp>
#include <tests.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <limits>
#include <memory>
#include <type_traits>

#if OPTION_CXX_VER > 202002L && __has_include(<stdfloat>)
#include <stdfloat>
#endif

namespace {

enum class status { reserved_first, reserved_second, ready };

}

template<>
struct opt::niche_traits<status, opt::standard> {
    static constexpr opt::niche_index niche_count = 2;

    static constexpr opt::niche_index get_niche(const status* value) noexcept {
        return static_cast<opt::niche_index>(*value);
    }

    static constexpr void set_niche(status* value, opt::niche_index index) noexcept {
        std::construct_at(value, static_cast<status>(index));
    }
};

namespace {

// Older TySan propagates the source tag through representation memcpy (llvm/llvm-project#122934), clear it before a representation read
template<typename Traits, typename T>
constexpr opt::niche_index get_niche(const T& value) {
    if (!std::is_constant_evaluated()) {
        OPTION_TYSAN_SET_TYPE_UNKNOWN(&value, sizeof(value));
    }
    return Traits::get_niche(&value);
}

template<typename Traits, bool ReadsRepresentation = false, typename T>
constexpr void check_niche_round_trips(T& value) {
    check_only_meta(Traits::get_niche(&value), opt::niche_index, noexcept);
    check_only_meta(Traits::set_niche(&value, 0), void, noexcept);

    const auto round_trip = [&value](opt::niche_index index) {
        Traits::set_niche(&value, index);
        if constexpr (ReadsRepresentation) {
            check(get_niche<Traits>(value) == index);
        } else {
            check(Traits::get_niche(&value) == index);
        }
    };

    round_trip(0);
    if constexpr (Traits::niche_count > 2) {
        round_trip(Traits::niche_count / 2);
    }
    if constexpr (Traits::niche_count > 1) {
        round_trip(Traits::niche_count - 1);
    }
}

constexpr bool test_sentinel_traits() {
    using Traits = opt::niche_traits<int, opt::niche<-1>>;
    static_assert(Traits::niche_count == 1);

    int sentinel = -1;
    check(Traits::get_niche(&sentinel) == 0);

    int value = 5;
    check(Traits::get_niche(&value) >= Traits::niche_count);
    check_niche_round_trips<Traits>(value);
    check(value == -1);
    return true;
}

constexpr bool test_limit_traits() {
    using Limits = std::numeric_limits<int>;
    using Max = opt::niche_traits<int, opt::max>;
    using Min = opt::niche_traits<int, opt::min>;
    static_assert(Max::niche_count == 1);
    static_assert(Min::niche_count == 1);

    int value = (Limits::max)();
    check(Max::get_niche(&value) == 0);
    check(Min::get_niche(&value) >= Min::niche_count);
    check_niche_round_trips<Min>(value);
    check(value == (Limits::min)());
    check(Max::get_niche(&value) >= Max::niche_count);
    check_niche_round_trips<Max>(value);
    check(value == (Limits::max)());
    return true;
}

constexpr bool test_must_niche_traits() {
    using Standard = opt::niche_traits<status, opt::standard>;
    using Required = opt::niche_traits<status, opt::must_niche>;
    static_assert(Required::niche_count == Standard::niche_count);
    static_assert(opt::niche_traits<status, opt::flag>::niche_count == 0);
    static_assert(std::is_same_v<opt::option<const status, opt::must_niche>::traits_type, Required>);

    status value = status::ready;
    check(Required::get_niche(&value) >= Required::niche_count);
    Required::set_niche(&value, 0);
    check(value == status::reserved_first);
    check(Standard::get_niche(&value) == 0);
    Standard::set_niche(&value, 1);
    check(value == status::reserved_second);
    check(Required::get_niche(&value) == 1);
    return true;
}

void test_member_traits() {
    struct payload {
        int value;
        status marker;
    };

    using Traits = opt::niche_traits<payload, opt::member<&payload::marker>>;
    using MemberTraits = opt::niche_traits<status, opt::standard>;
    static_assert(Traits::niche_count == MemberTraits::niche_count);
    static_assert(opt::niche_traits<payload, opt::member<&payload::value>>::niche_count == 0);

    payload value{5, status::ready};
    check(Traits::get_niche(&value) >= Traits::niche_count);
    check_niche_round_trips<Traits>(value);
    check(value.value == 5);
    check(value.marker == status::reserved_second);

    MemberTraits::set_niche(&value.marker, 0);
    check(Traits::get_niche(&value) == 0);
}

constexpr bool test_array_traits() {
    using Array = std::array<status, 3>;
    using Traits = opt::niche_traits<Array, opt::standard>;
    using ElementTraits = opt::niche_traits<status, opt::standard>;
    static_assert(Traits::niche_count == ElementTraits::niche_count);
    static_assert(opt::niche_traits<std::array<status, 1>, opt::standard>::niche_count == ElementTraits::niche_count);
    static_assert(opt::niche_traits<std::array<status, 0>, opt::standard>::niche_count == 0);
    static_assert(opt::niche_traits<std::array<int, 3>, opt::standard>::niche_count == 0);
    static_assert(opt::niche_traits<Array, opt::flag>::niche_count == 0);

    // Both reserved values occur after the first element and must be ignored.
    Array value{{status::ready, status::reserved_second, status::reserved_first}};
    check(Traits::get_niche(&value) >= Traits::niche_count);

    const auto check_index = [&value](opt::niche_index index) {
        Traits::set_niche(&value, index);
        check(Traits::get_niche(&value) == index);
        check(ElementTraits::get_niche(&value[0]) == index);
        check(value[1] == status::reserved_second);
        check(value[2] == status::reserved_first);
    };
    check_index(0);
    check_index(1);

    ElementTraits::set_niche(&value[0], 0);
    check(Traits::get_niche(&value) == 0);
    return true;
}

void test_engagement_flag_traits() {
    using Inner = opt::option<int>;
    using Traits = opt::niche_traits<Inner, opt::standard>;
    static_assert(Inner::traits_type::niche_count == 0);
    static_assert(Traits::niche_count > 1);

    Inner value;
    check(Traits::get_niche(&value) >= Traits::niche_count);
    value.emplace(5);
    check(Traits::get_niche(&value) >= Traits::niche_count);
    check_niche_round_trips<Traits>(value);
}

constexpr bool test_inherited_traits() {
    using Inner = opt::option<status>;
    using Traits = opt::niche_traits<Inner, opt::standard>;
    static_assert(Traits::niche_count == Inner::traits_type::niche_count - 1);
    static_assert(opt::niche_traits<opt::option<Inner>, opt::standard>::niche_count == 0);

    Inner value;
    check(Traits::get_niche(&value) >= Traits::niche_count);
    value.emplace(status::ready);
    check(Traits::get_niche(&value) >= Traits::niche_count);
    check_niche_round_trips<Traits>(value);
    return true;
}

template<typename T>
void test_pointer_traits() {
    using Traits = opt::niche_traits<T*, opt::standard>;
    static_assert(opt::niche_traits<T*, opt::flag>::niche_count == 0);

#if OPTION_SIZEOF_POINTER == 8 || (OPTION_SIZEOF_POINTER == 4 && \
    ((defined(_WIN32) && !defined(_WIN32_WCE) && !defined(_KERNEL_MODE)) || \
     (defined(__linux__) && !defined(__KERNEL__) && (defined(__i386__) || OPTION_X64))))
    static_assert(Traits::niche_count == 256);
#else
    static_assert(Traits::niche_count == 0);
#endif

    if constexpr (Traits::niche_count != 0) {
        T* ptr = nullptr;
        check(get_niche<Traits>(ptr) >= Traits::niche_count);
        T value = 5;
        ptr = &value;
        check(get_niche<Traits>(ptr) >= Traits::niche_count);
        check_niche_round_trips<Traits, true>(ptr);
    }
}

template<typename T>
constexpr bool test_floating_point_traits() {
    using Limits = std::numeric_limits<T>;
    using Traits = opt::niche_traits<T, opt::standard>;
    if constexpr ((sizeof(T) == 8 || sizeof(T) == 4) && Limits::is_iec559 && Limits::has_signaling_NaN) {
        static_assert(Traits::niche_count > 1);

        const T values[] = {-T{0}, Limits::infinity(), Limits::quiet_NaN(), Limits::signaling_NaN()};
        for (const T& value : values) {
            check(get_niche<Traits>(value) >= Traits::niche_count);
        }
        T value = T{0};
        check_niche_round_trips<Traits, true>(value);
    } else {
        static_assert(Traits::niche_count == 0);
    }
    return true;
}

template<typename UInt, typename T>
constexpr UInt read_float_bits(const T& value) {
    if (std::is_constant_evaluated()) {
        return std::bit_cast<UInt>(value);
    }
    // GCC's runtime bit_cast can load the double through x87, which quiets a signaling NaN.
    UInt repr;
    std::memcpy(&repr, &value, sizeof(repr));
    OPTION_TYSAN_SET_TYPE_UNKNOWN(&repr, sizeof(repr));
    return repr;
}

template<typename T, typename Policy>
constexpr bool test_nan_traits() {
    using Limits = std::numeric_limits<T>;
    if constexpr (Limits::is_iec559) {
        using Traits = opt::niche_traits<T, Policy>;
        constexpr bool is_quiet = std::is_same_v<Policy, opt::qnan>;
        using OtherPolicy = std::conditional_t<is_quiet, opt::snan, opt::qnan>;
        using OtherTraits = opt::niche_traits<T, OtherPolicy>;
        static_assert(Traits::niche_count > 1);

        T value = Limits::quiet_NaN();
        check(get_niche<Traits>(value) >= Traits::niche_count);
        if constexpr (Limits::has_signaling_NaN) {
            constexpr T signaling_nan = Limits::signaling_NaN();
            check(get_niche<Traits>(signaling_nan) >= Traits::niche_count);
        }
        check_niche_round_trips<Traits, true>(value);

        if constexpr (sizeof(T) == 8 || sizeof(T) == 4) {
            constexpr bool binary64 = sizeof(T) == 8;
            using UInt = std::conditional_t<binary64, std::uint64_t, std::uint32_t>;
            constexpr auto exponent_mask = static_cast<UInt>(binary64 ? 0x7ff0000000000000 : 0x7f800000);
            constexpr auto significand_mask = static_cast<UInt>(binary64 ? 0x000fffffffffffff : 0x007fffff);
            constexpr auto quiet_bit = static_cast<UInt>(binary64 ? 0x0008000000000000 : 0x00400000);
            Traits::set_niche(&value, 0);
            const UInt repr = read_float_bits<UInt>(value);
            check((repr & exponent_mask) == exponent_mask);
            check((repr & significand_mask) != 0);
            check(((repr & quiet_bit) != 0) == is_quiet);
            check(get_niche<OtherTraits>(value) >= OtherTraits::niche_count);
        }
    }
    return true;
}

template<typename T, typename Policy>
void test_wide_round_trips() {
    using Option = opt::option<T, Policy>;
    using Traits = typename Option::traits_type;
    static_assert(Traits::niche_count == 256);
    static_assert(sizeof(Option) == sizeof(T));
    static_assert(alignof(Option) == alignof(T));
    static_assert(sizeof(opt::option<Option>) == sizeof(T));

    T value = T{1};
    check(get_niche<Traits>(value) >= Traits::niche_count);
    check_niche_round_trips<Traits, true>(value);
    Option x;
    check(!x.has_value());
    x.emplace(T{42});
    check(x.has_value());
    check(*x == T{42});
    x.reset();
    check(!x.has_value());
}

template<typename T>
void test_wide_float() {
    using Standard = opt::niche_traits<T, opt::standard>;
    using Quiet = opt::niche_traits<T, opt::qnan>;
    using Signaling = opt::niche_traits<T, opt::snan>;
    using Limits = std::numeric_limits<T>;
    using Selected = std::conditional_t<!Limits::is_specialized || Limits::has_signaling_NaN, Signaling, Quiet>;
    test_wide_round_trips<T, opt::standard>();
    test_wide_round_trips<T, opt::qnan>();
    test_wide_round_trips<T, opt::snan>();
    static_assert(sizeof(opt::option<T, opt::must_niche>) == sizeof(T));
    static_assert(opt::option<T, opt::flag>::traits_type::niche_count == 0);

    T value = T{0};
    for (opt::niche_index i = 0; i < Standard::niche_count; ++i) {
        Standard::set_niche(&value, i);
        check(get_niche<Standard>(value) == i);
        // A low payload bit is outside the prefix on either value layout.
        auto* bytes = reinterpret_cast<unsigned char*>(&value);
        constexpr std::size_t low_byte = std::endian::native == std::endian::little ? 1 : sizeof(T) - 2;
        bytes[low_byte] ^= 1;
        check(get_niche<Standard>(value) == i);
        check(get_niche<Selected>(value) == i);
        Quiet::set_niche(&value, i);
        check(get_niche<Quiet>(value) == i);
        check(get_niche<Signaling>(value) >= Signaling::niche_count);
        bytes[low_byte] ^= 1;
        check(get_niche<Quiet>(value) == i);
        Signaling::set_niche(&value, i);
        check(get_niche<Signaling>(value) == i);
        check(get_niche<Quiet>(value) >= Quiet::niche_count);
        bytes[low_byte] ^= 1;
        check(get_niche<Signaling>(value) == i);
    }

    if constexpr (Limits::is_specialized) {
        for (const T& other : {T{0}, -T{0}, Limits::infinity(), -Limits::infinity(), Limits::quiet_NaN()}) {
            check(get_niche<Standard>(other) >= Standard::niche_count);
        }
    }

    using Inner = opt::option<T>;
    opt::option<Inner> outer;
    check(!outer.has_value());
    outer.emplace(opt::none);
    check(outer.has_value());
    check(!outer->has_value());
    auto copy = outer;
    outer.reset();
    outer.swap(copy);
    check(!copy.has_value());
    check(outer.has_value());
    check(!outer->has_value());
}

template<typename T>
void test_binary_float_traits() {
    test_floating_point_traits<T>();
    test_nan_traits<T, opt::qnan>();
    test_nan_traits<T, opt::snan>();
}

template<typename T>
void test_long_double() {
    using Limits = std::numeric_limits<T>;
    if constexpr (sizeof(T) == 8 && Limits::digits == 53 && Limits::is_iec559) {
        test_binary_float_traits<T>();
    } else if constexpr (opt::niche_traits<T, opt::standard>::niche_count != 0) {
        test_wide_float<T>();
    }
}

template<typename T, opt::niche_index Count>
[[maybe_unused]] void test_fixed_float() {
    using Standard = opt::niche_traits<T, opt::standard>;
    using Quiet = opt::niche_traits<T, opt::qnan>;
    using Signaling = opt::niche_traits<T, opt::snan>;
    static_assert(Standard::niche_count == Count);
    static_assert(Quiet::niche_count == Count);
    static_assert(Signaling::niche_count == Count);
    static_assert(sizeof(opt::option<T>) == sizeof(T));

    T value{};
    check(get_niche<Standard>(value) >= Count);
    check_niche_round_trips<Standard, true>(value);
    check_niche_round_trips<Quiet, true>(value);
    check(get_niche<Signaling>(value) >= Count);
    check_niche_round_trips<Signaling, true>(value);
    check(get_niche<Quiet>(value) >= Count);
}

}

void niche_traits_test_suite() {
    static_assert(test_sentinel_traits());
    static_assert(test_limit_traits());
    static_assert(test_must_niche_traits());
    static_assert(test_array_traits());
    static_assert(test_inherited_traits());
    static_assert(test_floating_point_traits<double>());
    static_assert(test_nan_traits<double, opt::qnan>());
    static_assert(test_nan_traits<double, opt::snan>());
    static_assert(test_nan_traits<float, opt::qnan>());
#if !OPTION_MSVC || OPTION_CLANG
    // MSVC can only write the binary32 signaling sentinel at runtime.
    static_assert(test_floating_point_traits<float>());
    static_assert(test_nan_traits<float, opt::snan>());
#endif

    test_sentinel_traits();
    test_limit_traits();
    test_must_niche_traits();
    test_member_traits();
    test_array_traits();
    test_engagement_flag_traits();
    test_inherited_traits();
    test_pointer_traits<int>();
    test_binary_float_traits<double>();
    test_binary_float_traits<float>();
    test_long_double<long double>();
#if defined(__FLT16_MANT_DIG__) && __FLT16_MANT_DIG__ == 11 && __FLT16_MAX_EXP__ == 16 && !(OPTION_GCC && OPTION_ARM64 && __GNUC__ < 13)
    test_fixed_float<_Float16, 256>();
#endif
#if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT32_MANT_DIG__)
    test_fixed_float<_Float32, 256>();
#endif
#if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT64_MANT_DIG__)
    test_fixed_float<_Float64, 256>();
#endif
#if OPTION_GCC && __GNUC__ >= 13 && defined(__FLT128_MANT_DIG__) && (!defined(__mips__) || defined(__mips_nan2008))
    test_fixed_float<_Float128, 256>();
#endif
#if OPTION_GCC && __GNUC__ >= 13 && defined(__BFLT16_MANT_DIG__)
    test_fixed_float<__bf16, 32>();
#endif
#if OPTION_CXX_VER > 202002L && __has_include(<stdfloat>)
#ifdef __STDCPP_FLOAT16_T__
    test_fixed_float<std::float16_t, 256>();
#endif
#ifdef __STDCPP_FLOAT32_T__
    test_fixed_float<std::float32_t, 256>();
#endif
#ifdef __STDCPP_FLOAT64_T__
    test_fixed_float<std::float64_t, 256>();
#endif
#if defined(__STDCPP_FLOAT128_T__) && (!defined(__mips__) || defined(__mips_nan2008))
    test_fixed_float<std::float128_t, 256>();
#endif
#ifdef __STDCPP_BFLOAT16_T__
    test_fixed_float<std::bfloat16_t, 32>();
#endif
#endif
#if defined(__SIZEOF_FLOAT128__) && (!defined(__mips__) || defined(__mips_nan2008))
    test_wide_float<__float128>();
#endif
#if OPTION_GCC && defined(__SIZEOF_FLOAT80__) && (OPTION_X64 || defined(__i386__))
    test_wide_float<__float80>();
#endif
}
