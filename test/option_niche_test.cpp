// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#include <opt/option.hpp>
#include <tests.hpp>

#include <cmath>
#include <limits>
#include <type_traits>
#include <utility>

namespace {

enum class state { empty, ready };

}

template<>
struct opt::niche_traits<state, opt::standard> : opt::niche_traits<state, opt::niche<state::empty>> {};

namespace {

constexpr bool test_niche_value() {
    using O = opt::option<int, opt::niche<-1>>;
    static_assert(sizeof(O) == sizeof(int));
    static_assert(alignof(O) == alignof(int));
    static_assert(std::is_trivially_copyable_v<O>);
    static_assert(sizeof(opt::option<const int, opt::niche<-1>>) == sizeof(int));

    O empty;
    O opt(opt::none);
    check(!empty.has_value());
    check(!opt.has_value());

    const opt::option<short> other(short{3});
    O converted(other);
    check(converted.has_value());
    check(*converted == 3);
    const opt::option<short> other_empty;
    O converted_empty(other_empty);
    check(!converted_empty.has_value());
    O converted_move(opt::option<short>(short{4}));
    check(converted_move.has_value());
    check(*converted_move == 4);

    opt.emplace(5);
    O copy(opt);
    check(copy.has_value());
    check(*copy == 5);
    empty.swap(copy);
    check(empty.has_value());
    check(*empty == 5);
    check(!copy.has_value());

    opt = opt::none;
    check(!opt.has_value());
    opt = std::move(empty);
    check(opt.has_value());
    check(*opt == 5);
    opt.reset();
    check(!opt.has_value());
    opt.emplace(7);
    opt = copy;
    check(!opt.has_value());
    return true;
}

template<typename Policy>
constexpr bool test_limit_niche(int value) {
    using O = opt::option<int, Policy>;
    static_assert(sizeof(O) == sizeof(int));
    static_assert(alignof(O) == alignof(int));

    O opt;
    check(!opt.has_value());
    opt.emplace(value);
    check(opt.has_value());
    check(*opt == value);
    opt.reset();
    check(!opt.has_value());
    return true;
}

constexpr bool test_custom_niche() {
    using O = opt::option<state>;
    using MustNiche = opt::option<state, opt::must_niche>;
    using Flag = opt::option<state, opt::flag>;
    static_assert(std::is_same_v<O::policy_type, opt::standard>);
    static_assert(std::is_same_v<O::traits_type, opt::niche_traits<state, opt::standard>>);
    static_assert(sizeof(O) == sizeof(state));
    static_assert(sizeof(MustNiche) == sizeof(state));
    static_assert(sizeof(Flag) > sizeof(state));

    O opt;
    check(!opt.has_value());
    opt.emplace(state::ready);
    check(opt.has_value());
    check(*opt == state::ready);

    MustNiche required(state::ready);
    check(required.has_value());
    check(*required == state::ready);
    required.reset();
    check(!required.has_value());

    Flag flagged(state::empty);
    check(flagged.has_value());
    check(*flagged == state::empty);
    flagged.reset();
    check(!flagged.has_value());
    return true;
}

constexpr bool test_converting_assignment() {
    using O = opt::option<int, opt::niche<-1>>;
    const opt::option<short> engaged(short{3});
    const opt::option<short> empty;
    O opt;

    opt = empty;
    check(!opt.has_value());
    opt = engaged;
    check(opt.has_value());
    check(*opt == 3);
    opt = opt::option<short>(short{4});
    check(opt.has_value());
    check(*opt == 4);
    opt = empty;
    check(!opt.has_value());
    opt = opt::option<short>(short{5});
    check(opt.has_value());
    check(*opt == 5);
    opt = opt::option<short>(opt::none);
    check(!opt.has_value());
    return true;
}

struct tracked {
    static inline int destroyed = 0;

    int value;
    state marker;

    explicit tracked(int v) noexcept : value(v), marker(state::ready) {}
#if OPTION_HAS_EXCEPTIONS && !GCC_HWASAN_UNWINDER_BROKEN
    struct fail {};
    // Keep the empty niche until construction succeeds.
    [[noreturn]] explicit tracked(fail) : value(0), marker(state::empty) { throw 6; }
#endif
    tracked(const tracked&) = default;
    tracked(tracked&& other) noexcept : value(std::exchange(other.value, 0)), marker(other.marker) {}
    tracked& operator=(const tracked&) = default;
    tracked& operator=(tracked&& other) noexcept {
        value = std::exchange(other.value, 0);
        marker = other.marker;
        return *this;
    }
    tracked& operator=(int v) noexcept {
        value = v;
        return *this;
    }
    ~tracked() { ++destroyed; }

    friend void swap(tracked& lhs, tracked& rhs) noexcept {
        std::swap(lhs.value, rhs.value);
        std::swap(lhs.marker, rhs.marker);
    }
};

void test_member_niche() {
    using O = opt::option<tracked, opt::member<&tracked::marker>>;
    static_assert(sizeof(O) == sizeof(tracked));
    static_assert(alignof(O) == alignof(tracked));

    tracked::destroyed = 0;
    {
        O empty;
        O copy(empty);
        O moved(std::move(empty));
        check(!copy.has_value());
        check(!moved.has_value());
        moved.reset();
        check(tracked::destroyed == 0);

        empty.emplace(5);
        copy = empty;
        check(copy.has_value());
        check(copy->value == 5);
        O engaged_copy(copy);
        O engaged_move(std::move(engaged_copy));
        check(engaged_move.has_value());
        check(engaged_move->value == 5);
        check(engaged_copy.has_value() && engaged_copy->value == 0);

        moved = std::move(engaged_move);
        check(moved.has_value());
        check(moved->value == 5);

        copy = 6;
        check(copy->value == 6);
        moved = copy;
        check(moved.has_value());
        check(moved->value == 6);
        engaged_copy = std::move(moved);
        check(engaged_copy.has_value());
        check(engaged_copy->value == 6);
        check(moved.has_value() && moved->value == 0);
        check(tracked::destroyed == 0);

        copy.reset();
        copy.reset();
        check(!copy.has_value());
        check(tracked::destroyed == 1);
        moved = copy;
        check(!moved.has_value());
        check(tracked::destroyed == 2);

        engaged_copy.swap(engaged_move);
        check(engaged_copy.has_value());
        check(engaged_copy->value == 0);
        check(engaged_move.has_value());
        check(engaged_move->value == 6);
        check(tracked::destroyed == 2);

        moved.swap(engaged_move);
        check(!engaged_move.has_value());
        check(moved.has_value());
        check(moved->value == 6);
        check(tracked::destroyed == 3);
    }
    check(tracked::destroyed == 6);
}

#if OPTION_HAS_EXCEPTIONS && !GCC_HWASAN_UNWINDER_BROKEN
void test_throwing_emplace() {
    using O = opt::option<tracked, opt::member<&tracked::marker>>;

    tracked::destroyed = 0;
    {
        O opt(std::in_place, 5);
        check_throw_value(opt.emplace(tracked::fail{}), int, 6);
        check(!opt.has_value());
        check(tracked::destroyed == 1);

        opt.emplace(7);
        check(opt.has_value());
        check(opt->value == 7);
    }
    check(tracked::destroyed == 2);
}
#endif

template<typename Inner>
void test_nested_niches() {
    using Middle = opt::option<Inner>;
    using Outer = opt::option<Middle>;
    static_assert(sizeof(Middle) == sizeof(Inner));
    static_assert(sizeof(Outer) == sizeof(Inner));

    Outer opt;
    check(!opt.has_value());

    opt.emplace();
    check(opt.has_value());
    check(!opt->has_value());

    opt.emplace(std::in_place);
    check(opt.has_value());
    auto& middle = *opt;
    check(middle.has_value());
    check(!middle->has_value());

    opt.emplace(std::in_place, std::in_place, typename Inner::value_type{5});
    check(opt.has_value());
    auto& engaged_middle = *opt;
    check(engaged_middle.has_value());
    auto& inner = *engaged_middle;
    check(inner.has_value());
    check(*inner == 5);

    opt.reset();
    check(!opt.has_value());
}

void test_exhausted_niche() {
    using Inner = opt::option<int, opt::niche<-1>>;
    using Middle = opt::option<Inner>;
    using Outer = opt::option<Middle>;

    static_assert(Middle::traits_type::niche_count == 0);
    static_assert(sizeof(Middle) > sizeof(Inner));

    static_assert(Outer::traits_type::niche_count > 0);
    static_assert(sizeof(Outer) == sizeof(Middle));

    {
        Middle o;
        check(!o.has_value());
        o.emplace();
        check(o.has_value());
        check(!o->has_value());
    }
    {
        Outer o;
        check(!o.has_value());
        o.emplace();
        check(o.has_value());
        check(!o->has_value());
        o.emplace(0);
        check(o.has_value());
        check(o->has_value());
        check((*o)->has_value());
        check((*o)->get() == 0);
    }
}

int pointer_target() {
    return 5;
}

void test_pointer_niche() {
    using O = opt::option<int*>;
    static_assert(O::traits_type::niche_count == 0 ? sizeof(O) > sizeof(int*) : sizeof(O) == sizeof(int*));
    static_assert(alignof(O) == alignof(int*));

    O opt;
    check(!opt.has_value());
    opt.emplace(nullptr);
    check(opt.has_value());
    check(*opt == nullptr);

    int value = 5;
    opt.emplace(&value);
    check(opt.has_value());
    check(*opt == &value);
    opt.reset();
    check(!opt.has_value());

    using Outer = opt::option<O>;
    static_assert(sizeof(Outer) == sizeof(O));
    Outer nested;
    check(!nested.has_value());
    nested.emplace();
    check(nested.has_value());
    check(!nested->has_value());
    nested.emplace(nullptr);
    check(nested.has_value());
    check(nested->has_value());
    check(**nested == nullptr);
    nested.reset();
    check(!nested.has_value());

    using F = decltype(&pointer_target);
    static_assert(sizeof(F) != sizeof(int*) || opt::option<F>::traits_type::niche_count == O::traits_type::niche_count);
    static_assert(opt::option<F>::traits_type::niche_count == 0 || sizeof(opt::option<F>) == sizeof(F));
    opt::option<F> function;
    check(!function.has_value());
    function.emplace(&pointer_target);
    check(function.has_value());
    check((*function)() == 5);
    function.reset();
    check(!function.has_value());
}

template<typename T>
constexpr bool test_cv_conversion() {
    const opt::option<const T> engaged(T{5});
    const opt::option<const T> empty;
    opt::option<T> opt(engaged);
    opt::option<T> other(empty);
    check(opt.has_value());
    check(*opt == T{5});
    check(!other.has_value());

    opt = empty;
    check(!opt.has_value());
    opt = opt::option<const T>(T{6});
    check(opt.has_value());
    check(*opt == T{6});
    return true;
}

template<typename T>
void test_floating_point_niche() {
    using Limits = std::numeric_limits<T>;
    using O = opt::option<T>;
    static_assert(sizeof(O) == sizeof(T));
    static_assert(alignof(O) == alignof(T));

#if OPTION_MSVC && !OPTION_CLANG
    // MSVC can only write the binary32 signaling sentinel at runtime.
    if constexpr (sizeof(T) != 4 || !Limits::has_signaling_NaN)
#endif
    {
        constexpr O empty;
        static_assert(!empty.has_value());
        static_assert(test_cv_conversion<T>());
    }
    constexpr O engaged(T{5});
    static_assert(engaged.has_value());
    test_cv_conversion<T>();

    O opt(opt::none);
    check(!opt.has_value());
    opt.emplace(-T{0});
    check(opt.has_value());
    check(*opt == T{0});
    check(std::signbit(*opt));

    opt.emplace(Limits::quiet_NaN());
    check(opt.has_value());
    check(std::isnan(*opt));
    opt.reset();
    check(!opt.has_value());

    test_nested_niches<O>();
}

template<typename T, typename Policy>
void test_nan_niche() {
    using Limits = std::numeric_limits<T>;
    using O = opt::option<T, Policy>;
    static_assert(sizeof(O) == sizeof(T));
    static_assert(alignof(O) == alignof(T));

#if OPTION_MSVC && !OPTION_CLANG
    if constexpr (sizeof(T) != 4 || !std::is_same_v<Policy, opt::snan>)
#endif
    {
        constexpr O empty;
        static_assert(!empty.has_value());
    }
    constexpr O engaged(T{5});
    static_assert(engaged.has_value());

    O o;
    check(!o.has_value());
    o.emplace(Limits::quiet_NaN());
    check(o.has_value());
    check(std::isnan(*o));
    o.emplace(Limits::signaling_NaN());
    check(o.has_value());
    check(std::isnan(*o));
    o.reset();
    check(!o.has_value());
    o.reset();
    check(!o.has_value());

    test_nested_niches<O>();
}

}

void niche_test_suite() {
    using Limits = std::numeric_limits<int>;
    static_assert(test_niche_value());
    static_assert(test_limit_niche<opt::max>((Limits::min)()));
    static_assert(test_limit_niche<opt::min>((Limits::max)()));
    static_assert(test_custom_niche());
    static_assert(test_converting_assignment());
    test_niche_value();
    test_limit_niche<opt::max>((Limits::min)());
    test_limit_niche<opt::min>((Limits::max)());
    test_custom_niche();
    test_converting_assignment();
    test_member_niche();
#if OPTION_HAS_EXCEPTIONS && !GCC_HWASAN_UNWINDER_BROKEN
    test_throwing_emplace();
#endif
    test_nested_niches<opt::option<int>>();
    test_exhausted_niche();
    test_pointer_niche();
    test_floating_point_niche<double>();
    test_floating_point_niche<float>();
    test_nan_niche<double, opt::qnan>();
    test_nan_niche<double, opt::snan>();
    test_nan_niche<float, opt::qnan>();
    test_nan_niche<float, opt::snan>();
}
