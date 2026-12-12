// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#include <opt/option.hpp>
#include <tests.hpp>

#include <bit>
#include <cstdint>
#include <cstring>
#include <limits>
#include <memory>
#include <type_traits>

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

template<typename Traits, typename T>
constexpr void check_niche_round_trips(T& value) {
    check_only_meta(Traits::get_niche(&value), opt::niche_index, noexcept);
    check_only_meta(Traits::set_niche(&value, 0), void, noexcept);

    Traits::set_niche(&value, 0);
    check(Traits::get_niche(&value) == 0);
    if constexpr (Traits::niche_count > 2) {
        Traits::set_niche(&value, Traits::niche_count / 2);
        check(Traits::get_niche(&value) == Traits::niche_count / 2);
    }
    if constexpr (Traits::niche_count > 1) {
        Traits::set_niche(&value, Traits::niche_count - 1);
        check(Traits::get_niche(&value) == Traits::niche_count - 1);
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
        check(Traits::get_niche(&ptr) >= Traits::niche_count);
        T value = 5;
        ptr = &value;
        check(Traits::get_niche(&ptr) >= Traits::niche_count);
        check_niche_round_trips<Traits>(ptr);
    }
}

template<typename T>
constexpr bool test_floating_point_traits() {
    using Limits = std::numeric_limits<T>;
    using Traits = opt::niche_traits<T, opt::standard>;
    if constexpr ((sizeof(T) == 8 || sizeof(T) == 4) && Limits::is_iec559 && Limits::has_signaling_NaN) {
        static_assert(Traits::niche_count > 1);

        T value = -T{0};
        check(Traits::get_niche(&value) >= Traits::niche_count);
        value = Limits::infinity();
        check(Traits::get_niche(&value) >= Traits::niche_count);
        value = Limits::quiet_NaN();
        check(Traits::get_niche(&value) >= Traits::niche_count);
        value = Limits::signaling_NaN();
        check(Traits::get_niche(&value) >= Traits::niche_count);
        check_niche_round_trips<Traits>(value);
    } else {
        static_assert(Traits::niche_count == 0);
    }
    return true;
}

template<typename T, typename Policy, typename OtherPolicy>
constexpr bool test_nan_traits() {
    using Limits = std::numeric_limits<T>;
    if constexpr (!Limits::is_iec559) {
        return true;
    }
    using Traits = opt::niche_traits<T, Policy>;
    using OtherTraits = opt::niche_traits<T, OtherPolicy>;
    static_assert(Traits::niche_count > 1);

    T value = Limits::quiet_NaN();
    check(Traits::get_niche(&value) >= Traits::niche_count);
    if constexpr (Limits::has_signaling_NaN) {
        constexpr T signaling_nan = Limits::signaling_NaN();
        check(Traits::get_niche(&signaling_nan) >= Traits::niche_count);
    }
    check_niche_round_trips<Traits>(value);
    Traits::set_niche(&value, 0);

    if constexpr (sizeof(T) == 8) {
        // GCC's runtime bit_cast can load the double through x87, which quiets a signaling NaN.
        constexpr std::uint64_t exponent_mask = 0x7ff0000000000000;
        constexpr std::uint64_t significand_mask = 0x000fffffffffffff;
        constexpr std::uint64_t quiet_bit = 0x0008000000000000;
        std::uint64_t repr;
        if (std::is_constant_evaluated()) {
            repr = std::bit_cast<std::uint64_t>(value);
        } else {
            std::memcpy(&repr, &value, sizeof(repr));
        }
        check((repr & exponent_mask) == exponent_mask);
        check((repr & significand_mask) != 0);
        check(((repr & quiet_bit) != 0) == (std::is_same_v<Policy, opt::qnan>));
        check(OtherTraits::get_niche(&value) >= OtherTraits::niche_count);
    }
    if constexpr (sizeof(T) == 4) {
        constexpr std::uint32_t exponent_mask = 0x7f800000;
        constexpr std::uint32_t significand_mask = 0x007fffff;
        constexpr std::uint32_t quiet_bit = 0x00400000;
        std::uint32_t repr;
        if (std::is_constant_evaluated()) {
            repr = std::bit_cast<std::uint32_t>(value);
        } else {
            std::memcpy(&repr, &value, sizeof(repr));
        }
        check((repr & exponent_mask) == exponent_mask);
        check((repr & significand_mask) != 0);
        check(((repr & quiet_bit) != 0) == (std::is_same_v<Policy, opt::qnan>));
        check(OtherTraits::get_niche(&value) >= OtherTraits::niche_count);
    }
    return true;
}

}

void niche_traits_test_suite() {
    static_assert(test_sentinel_traits());
    static_assert(test_limit_traits());
    static_assert(test_must_niche_traits());
    static_assert(test_inherited_traits());
    static_assert(test_floating_point_traits<double>());
    static_assert(test_nan_traits<double, opt::qnan, opt::snan>());
    static_assert(test_nan_traits<double, opt::snan, opt::qnan>());
    static_assert(test_nan_traits<float, opt::qnan, opt::snan>());
#if !OPTION_MSVC || OPTION_CLANG
    // MSVC can only write the binary32 signaling sentinel at runtime.
    static_assert(test_floating_point_traits<float>());
    static_assert(test_nan_traits<float, opt::snan, opt::qnan>());
#endif

    test_sentinel_traits();
    test_limit_traits();
    test_must_niche_traits();
    test_member_traits();
    test_engagement_flag_traits();
    test_inherited_traits();
    test_pointer_traits<int>();
    test_floating_point_traits<double>();
    test_floating_point_traits<float>();
    test_nan_traits<double, opt::qnan, opt::snan>();
    test_nan_traits<double, opt::snan, opt::qnan>();
    test_nan_traits<float, opt::qnan, opt::snan>();
    test_nan_traits<float, opt::snan, opt::qnan>();
}
