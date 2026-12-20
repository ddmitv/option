// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#include <opt/option.hpp>
#include <array>
#include <bit>
#include <utility>
#include <variant>
#include <string>
#include <string_view>
#include <vector>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>

#include "fp_types.hpp"
#include "tests.hpp"

OPTION_SUPPRESS_COMMON_WARNINGS_PUSH

#if OPTION_INSERT_ANNONATION
    #define asan_check_poisoned(T, addr) \
        if constexpr (!OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)) check(::__asan_address_is_poisoned((addr)) != 0)
    #define asan_check_unpoisoned(T, addr) \
        if constexpr (!OPTION_IS_TRIVIALLY_DESTRUCTIBLE(T)) check(::__asan_address_is_poisoned((addr)) == 0)
#else
    #define asan_check_poisoned(T, addr) (void)addr
    #define asan_check_unpoisoned(T, addr) (void)addr
#endif

namespace {

enum class niche_state { reserved, first, second };

}

template<>
struct opt::niche_traits<niche_state, opt::standard> : opt::niche_traits<niche_state, opt::niche<niche_state::reserved>> {};

namespace {

struct some_struct {
    constexpr some_struct(int a, float b, char c) : a{a}, b{b}, c{c} {}

    constexpr auto operator<=>(const some_struct&) const = default;

    int a = 2;
    float b = 34.3f;
    char c = 'b';
};

struct member_payload {
    bool marker;
    char value;

    constexpr auto operator<=>(const member_payload&) const = default;
};

// std::variant produces false-positives on TypeSanitizer
template<typename T, typename Policy> OPTION_NO_SANITIZE_TYPE
void test_address_sanitizer(const std::remove_cv_t<T>& first_value, const std::remove_cv_t<T>& second_value) {
    using Option = opt::option<T, Policy>;
    {
        std::variant<Option, int> var{std::in_place_index<0>, first_value};
        // std::variant can store its discriminator before the active alternative.
        const auto* const payload = std::addressof(std::get<0>(var).get());
        asan_check_unpoisoned(T, payload);
        check(std::get<0>(var).get() == first_value);

        std::get<0>(var).reset();
        asan_check_poisoned(T, payload);
        check(!std::get<0>(var).has_value());

        var.template emplace<1>(563);
        asan_check_unpoisoned(T, std::addressof(std::get<1>(var)));
        check(std::get<1>(var) == 563);
    }
    {
        Option o;
        asan_check_poisoned(T, &o);
        check(!o.has_value());

        [[maybe_unused]] auto&& _1 = o.emplace(second_value);
        asan_check_unpoisoned(T, &o);
        check(o.get() == second_value);
    }
    {
        Option o{second_value};
        asan_check_unpoisoned(T, &o);
        check(o.get() == second_value);

        o.reset();
        asan_check_poisoned(T, &o);
        check(!o.has_value());
    }
    { // option(const option&)
        Option o1{first_value};
        asan_check_unpoisoned(T, &o1);
        Option o2{o1};
        asan_check_unpoisoned(T, &o2);

        Option o3;
        asan_check_poisoned(T, &o3);
        Option o4{o3};
        asan_check_poisoned(T, &o4);
    }
}

template<typename T, typename Policy = opt::standard>
void test_generic_const_opt_option(const std::remove_cv_t<T>& first_value, [[maybe_unused]] const std::remove_cv_t<T>& second_value) {
    using Option = opt::option<T, Policy>;
    { // constructors
        { // option()/option(none_t)
            {
                Option o;
                check(!o.has_value());
            }
            {
                Option o(opt::none);
                check(!o.has_value());
            }
            {
                Option o = opt::none;
                check(!o.has_value());
            }
        }
        { // option(U&&)
            Option o(first_value);
            check(o.get() == first_value);
        }
        { // option(const option&)
            {
                Option o1{first_value};
                check(o1.get() == first_value);
                Option o2{o1};
                check(o2.get() == first_value);
                check(o1.get() == first_value);
            }
            {
                Option o1;
                check(!o1.has_value());
                Option o2{o1};
                check(!o2.has_value());
                check(!o1.has_value());
            }
        }
        { // option(option&&)
            {
                Option o1{first_value};
                check(o1.get() == first_value);
                Option o2{std::move(o1)};
                check(o2.get() == first_value);
                check(o1.has_value());
            }
            {
                Option o1;
                check(!o1.has_value());
                Option o2{std::move(o1)};
                check(!o2.has_value());
                check(!o1.has_value());
            }
        }
        { // option(in_place_t, Args&&...)
            Option o1{std::in_place, first_value};
            check(o1.get() == first_value);
        }
    }
    { // get()
        Option o{first_value};
        check(o.get() == first_value);
        check(std::as_const(o).get() == first_value);
        check(std::move(o).get() == first_value);
        check(std::move(std::as_const(o)).get() == first_value);

        static_assert(std::is_same_v<decltype(o.get()), T&>);
        static_assert(std::is_same_v<decltype(std::as_const(o).get()), const T&>);
        static_assert(std::is_same_v<decltype(std::move(o).get()), T&&>);
        static_assert(std::is_same_v<decltype(std::move(std::as_const(o)).get()), const T&&>);
    }
    { // operator->
        Option o{first_value};
        check(o.operator->() == &o.get());
        check(std::as_const(o).operator->() == &std::as_const(o).get());

        static_assert(std::is_same_v<decltype(o.operator->()), T*>);
        static_assert(std::is_same_v<decltype(std::as_const(o).operator->()), const T*>);
    }
    { // operator*
        Option o{first_value};
        check(*o == first_value);
        check(*std::as_const(o) == first_value);
        check(*std::move(o) == first_value);
        check(*std::move(std::as_const(o)) == first_value);

        static_assert(std::is_same_v<decltype(*o), T&>);
        static_assert(std::is_same_v<decltype(*std::as_const(o)), const T&>);
        static_assert(std::is_same_v<decltype(*std::move(o)), T&&>);
        static_assert(std::is_same_v<decltype(*std::move(std::as_const(o))), const T&&>);
    }
    // Nested options have heterogeneous comparisons; function pointers have no portable ordering.
    if constexpr (!opt::is_option_v<std::remove_cv_t<T>> && !std::is_function_v<std::remove_pointer_t<T>>) {
        // https://github.com/llvm/llvm-project/blob/0e802c072a9f7f7845d83e57fd1baea9f5b1cad3/libcxx/test/std/utilities/optional/optional.relops/equal.pass.cpp
        Option o1;
        Option o2 = first_value;
        Option o3 = second_value;

        { // operator==(const option<T1>&, const option<T2>&)
            check(o1 == o1);
            check(!(o1 == o2));
            check(!(o1 == o3));
            check(o2 == o2);
            check((o2 == o3) == (first_value == second_value));
            check(o3 == o3);
        }
        { // operator!=(const option<T1>&, const option<T2>&)
            check(!(o1 != o1));
            check(o1 != o2);
            check(o1 != o3);
            check(!(o2 != o2));
            check((o2 != o3) == (first_value != second_value));
            check(!(o3 != o3));
        }
        { // operator<(const option<T1>&, const option<T2>&)
            check(!(o1 < o1));
            check(o1 < o2);
            check(o1 < o3);
            check(!(o2 < o1));
            check(!(o2 < o2));
            check((o2 < o3) == (first_value < second_value));
            check(!(o3 < o1));
            check((o3 < o2) == (second_value < first_value));
            check(!(o3 < o3));
        }
        { // operator>(const option<T1>&, const option<T2>&)
            check(!(o1 > o1));
            check(!(o1 > o2));
            check(!(o1 > o3));
            check(o2 > o1);
            check(!(o2 > o2));
            check((o2 > o3) == (first_value > second_value));
            check(o3 > o1);
            check((o3 > o2) == (second_value > first_value));
            check(!(o3 > o3));
        }
        { // operator<=(const option<T1>&, const option<T2>&)
            check(o1 <= o1);
            check(o1 <= o2);
            check(o1 <= o3);
            check(!(o2 <= o1));
            check(o2 <= o2);
            check((o2 <= o3) == (first_value <= second_value));
            check(!(o3 <= o1));
            check((o3 <= o2) == (second_value <= first_value));
            check(o3 <= o3);
        }
        { // operator>=(const option<T1>&, const option<T2>&)
            check(o1 >= o1);
            check(!(o1 >= o2));
            check(!(o1 >= o3));
            check(o2 >= o1);
            check(o2 >= o2);
            check((o2 >= o3) == (first_value >= second_value));
            check(o3 >= o1);
            check((o3 >= o2) == (second_value >= first_value));
            check(o3 >= o3);
        }
        // operator<=>(const option<T1>&, const option<T2>&)
        if constexpr (std::three_way_comparable_with<T, T>) {
            check((o1 <=> o1) == std::strong_ordering::equal);
            check((o1 <=> o2) == std::strong_ordering::less);
            check((o1 <=> o3) == std::strong_ordering::less);
            check((o2 <=> o1) == std::strong_ordering::greater);
            check((o2 <=> o2) == std::strong_ordering::equal);
            check((o2 <=> o3) == (first_value <=> second_value));
            check((o3 <=> o1) == std::strong_ordering::greater);
            check((o3 <=> o2) == (second_value <=> first_value));
            check((o3 <=> o3) == std::strong_ordering::equal);
        }
        { // operator==(const option<T>&, const none_t)
            check(o1 == opt::none);
            check(!(o2 == opt::none));
            check(!(o3 == opt::none));
        }
        { // operator<=>(const option<T>&, const none_t)
            check((o1 <=> opt::none) == std::strong_ordering::equal);
            check((o2 <=> opt::none) == std::strong_ordering::greater);
            check((o3 <=> opt::none) == std::strong_ordering::greater);
        }
        { // operator==(const option<T1>&, const T2&)
            check(!(o1 == first_value));
            check(o2 == first_value);
            check((o3 == first_value) == (second_value == first_value));
            check(!(o1 == second_value));
            check((o2 == second_value) == (first_value == second_value));
            check(o3 == second_value);
        }
        { // operator==(const T1&, const option<T2>&)
            check(!(first_value == o1));
            check(first_value == o2);
            check((first_value == o3) == (first_value == second_value));
            check(!(second_value == o1));
            check((second_value == o2) == (second_value == first_value));
            check(second_value == o3);
        }
        { // operator!=(const option<T1>&, const T2&)
            check(o1 != first_value);
            check(!(o2 != first_value));
            check((o3 != first_value) == (second_value != first_value));
            check(o1 != second_value);
            check((o2 != second_value) == (first_value != second_value));
            check(!(o3 != second_value));
        }
        { // operator!=(const T1&, const option<T2>&)
            check(first_value != o1);
            check(!(first_value != o2));
            check((first_value != o3) == (first_value != second_value));
            check(second_value != o1);
            check((second_value != o2) == (second_value != first_value));
            check(!(second_value != o3));
        }
        { // operator<(const option<T1>&, const T2&)
            check(o1 < first_value);
            check(!(o2 < first_value));
            check((o3 < first_value) == (second_value < first_value));
            check(o1 < second_value);
            check((o2 < second_value) == (first_value < second_value));
            check(!(o3 < second_value));
        }
        { // operator<(const T1&, const option<T2>&)
            check(!(first_value < o1));
            check(!(first_value < o2));
            check((first_value < o3) == (first_value < second_value));
            check(!(second_value < o1));
            check((second_value < o2) == (second_value < first_value));
            check(!(second_value < o3));
        }
        { // operator<=(const option<T1>&, const T2&)
            check(o1 <= first_value);
            check(o2 <= first_value);
            check((o3 <= first_value) == (second_value <= first_value));
            check(o1 <= second_value);
            check((o2 <= second_value) == (first_value <= second_value));
            check(o3 <= second_value);
        }
        { // operator<=(const T1&, const option<T2>&)
            check(!(first_value <= o1));
            check(first_value <= o2);
            check((first_value <= o3) == (first_value <= second_value));
            check(!(second_value <= o1));
            check((second_value <= o2) == (second_value <= first_value));
            check(second_value <= o3);
        }
        { // operator>(const option<T1>&, const T2&)
            check(!(o1 > first_value));
            check(!(o2 > first_value));
            check((o3 > first_value) == (second_value > first_value));
            check(!(o1 > second_value));
            check((o2 > second_value) == (first_value > second_value));
            check(!(o3 > second_value));
        }
        { // operator>(const T1&, const option<T2>&)
            check(first_value > o1);
            check(!(first_value > o2));
            check((first_value > o3) == (first_value > second_value));
            check(second_value > o1);
            check((second_value > o2) == (second_value > first_value));
            check(!(second_value > o3));
        }
        { // operator>=(const option<T1>&, const T2&)
            check(!(o1 >= first_value));
            check(o2 >= first_value);
            check((o3 >= first_value) == (second_value >= first_value));
            check(!(o1 >= second_value));
            check((o2 >= second_value) == (first_value >= second_value));
            check(o3 >= second_value);
        }
        { // operator>=(const T1&, const option<T2>&)
            check(first_value >= o1);
            check(first_value >= o2);
            check((first_value >= o3) == (first_value >= second_value));
            check(second_value >= o1);
            check((second_value >= o2) == (second_value >= first_value));
            check(second_value >= o3);
        }
        // operator<=>(const option<T1>&, const T2&)
        if constexpr (std::three_way_comparable_with<T, std::remove_cv_t<T>>) {
            check((o1 <=> first_value) == std::strong_ordering::less);
            check((o2 <=> first_value) == std::strong_ordering::equal);
            check((o3 <=> first_value) == (second_value <=> first_value));
            check((o1 <=> second_value) == std::strong_ordering::less);
            check((o2 <=> second_value) == (first_value <=> second_value));
            check((o3 <=> second_value) == std::strong_ordering::equal);
        }
    }
}

template<typename T, typename Policy = opt::standard>
void test_generic_opt_option(const std::remove_cv_t<T>& first_value, const std::remove_cv_t<T>& second_value) {
    using Option = opt::option<T, Policy>;
    { // operator=
        { // operator=(none_t)
            {
                Option o{first_value};
                check(o.has_value());
                o = opt::none;
                check(!o.has_value());

                static_assert(std::is_same_v<decltype(o = opt::none), Option&>);
            }
            {
                Option o;
                check(!o.has_value());
                o = opt::none;
                check(!o.has_value());
            }
        }
        { // operator=(U&& value)
            {
                Option o{first_value};
                check(o.get() == first_value);
                o = second_value;
                check(o.get() == second_value);
                o = first_value;
                check(o.get() == first_value);

                static_assert(std::is_same_v<decltype(o = first_value), Option&>);
            }
            {
                Option o;
                check(!o.has_value());
                o = second_value;
                check(o.get() == second_value);
            }
        }
        { // operator=(const option&)
            {
                Option o1{first_value};
                check(o1.get() == first_value);
                Option o2{second_value};
                check(o2.get() == second_value);

                o1 = o2;
                check(o1.get() == second_value);
                check(o2.get() == second_value);

                static_assert(std::is_same_v<decltype(o1 = o2), Option&>);
            }
            {
                Option o1;
                check(!o1.has_value());
                Option o2{second_value};
                check(o2.get() == second_value);

                o1 = o2;
                check(o1.get() == second_value);
                check(o2.get() == second_value);
            }
            {
                Option o1{first_value};
                check(o1.get() == first_value);
                Option o2;
                check(!o2.has_value());

                o1 = o2;
                check(!o1.has_value());
                check(!o2.has_value());
            }
            {
                Option o1;
                check(!o1.has_value());
                Option o2;
                check(!o2.has_value());

                o1 = o2;
                check(!o1.has_value());
                check(!o2.has_value());
            }
            { // self-assignment
                Option o;
                check(!o.has_value());

                o = o;
                check(!o.has_value());

                o = first_value;
                check(o.has_value());
                o = o;
                check(o.has_value());
                check(o.get() == first_value);
            }
        }
        { // operator=(option&&)
            {
                Option o1{first_value};
                check(o1.get() == first_value);
                Option o2{second_value};
                check(o2.get() == second_value);

                o1 = std::move(o2);
                check(o1.get() == second_value);
                check(o2.has_value());

                static_assert(std::is_same_v<decltype(o1 = std::move(o2)), Option&>);
            }
            {
                Option o1;
                check(!o1.has_value());
                Option o2{second_value};
                check(o2.get() == second_value);

                o1 = std::move(o2);
                check(o1.get() == second_value);
                check(o2.has_value());
            }
            {
                Option o1{first_value};
                check(o1.get() == first_value);
                Option o2;
                check(!o2.has_value());

                o1 = std::move(o2);
                check(!o1.has_value());
                check(!o2.has_value());
            }
            {
                Option o1;
                check(!o1.has_value());
                Option o2;
                check(!o2.has_value());

                o1 = std::move(o2);
                check(!o1.has_value());
                check(!o2.has_value());
            }
            { // self-assignment
                Option o;
                check(!o.has_value());

                o = std::move(o);
                check(!o.has_value());

                o = first_value;
                check(o.has_value());
                o = std::move(o);
                check(o.has_value()); // after self-assignment most T types are in unspecified state
            }
        }
    }
    { // .reset()
        {
            Option o{first_value};
            check(o.has_value());
            check(o.get() == first_value);
            o.reset();
            check(!o.has_value());
        }
        {
            Option o;
            check(!o.has_value());
            o.reset();
            check(!o.has_value());
        }
    }
    { // emplace(Args&&... args)
        {
            Option o{first_value};
            check(o.has_value());

            [[maybe_unused]] auto&& r = o.emplace(second_value);
            check(o.get() == second_value);

            auto& a = o.emplace(second_value);
            check(o.get() == second_value);
            check(&a == &o.get());

            a = first_value;
            check(o.get() == first_value);
            check(a == first_value);

            static_assert(std::is_same_v<decltype(o.emplace(first_value)), T&>);
        }
        {
            Option o;
            check(!o.has_value());

            [[maybe_unused]] auto&& _1 = o.emplace(first_value);
            check(o.has_value());
            check(o.get() == first_value);

            [[maybe_unused]] auto&& _2 = o.emplace(first_value);
            check(o.has_value());
            check(o.get() == first_value);

            auto& a = o.emplace(second_value);
            check(o.has_value());
            check(o.get() == second_value);
            check(&a == &o.get());
        }
        {
            Option o;
            check(!o.has_value());

            [[maybe_unused]] auto&& _1 = o.emplace(second_value);
            check(o.has_value());
            check(o.get() == second_value);

            [[maybe_unused]] auto&& _2 = o.emplace(first_value);
            check(o.has_value());
            check(o.get() == first_value);
        }
    }
    { // swap(option&)
        {
            Option o1{first_value};
            Option o2{second_value};
            check(o1.has_value());
            check(o2.has_value());

            o1.swap(o2);
            check(o1.get() == second_value);
            check(o2.get() == first_value);
        }
        {
            Option o1;
            Option o2{first_value};
            check(!o1.has_value());
            check(o2.has_value());

            o1.swap(o2);
            check(o1.get() == first_value);
            check(!o2.has_value());
        }
        {
            Option o1{first_value};
            Option o2;
            check(o1.has_value());
            check(!o2.has_value());

            o1.swap(o2);
            check(!o1.has_value());
            check(o2.get() == first_value);
        }
        {
            Option o1;
            Option o2;
            check(!o1.has_value());
            check(!o2.has_value());

            o1.swap(o2);
            check(!o1.has_value());
            check(!o2.has_value());
        }
    }
    test_address_sanitizer<T, Policy>(first_value, second_value);
}

template<typename T, typename Policy = opt::standard>
void test_constness_generic_opt_option(const std::remove_cv_t<T>& first_value, const std::remove_cv_t<T>& second_value) {
    test_generic_opt_option<T, Policy>(first_value, second_value);
    test_generic_const_opt_option<T, Policy>(first_value, second_value);
    test_generic_const_opt_option<const T, Policy>(first_value, second_value);
}

template<typename T>
void test_cv_generic_opt_option(const std::remove_cv_t<T>& first_value, const std::remove_cv_t<T>& second_value) {
    test_generic_opt_option<T>(first_value, second_value);
    test_generic_opt_option<volatile T>(first_value, second_value);
    test_generic_const_opt_option<T>(first_value, second_value);
    test_generic_const_opt_option<const T>(first_value, second_value);
    test_generic_const_opt_option<volatile T>(first_value, second_value);
    test_generic_const_opt_option<volatile const T>(first_value, second_value);
}

void test_special_opt_option() {
    { // option(U&& value) ctor
        opt::option<uint32_t> o1{uint8_t{1}};
        check(o1.get() == 1);

        opt::option<int16_t> o2{uint8_t{123}};
        check(o2.get() == 123);

        opt::option o3 = 5u;
        check(o3.get() == 5);
    }
    { // option(const option<U>& other) ctor
        {
            opt::option o1 = 1u;
            opt::option<int64_t> o2{o1};
            check(o2.get() == 1);
            check(o1.get() == 1);
        }
        {
            opt::option<uint16_t> o1;
            opt::option<int32_t> o2{o1};
            check(!o2.has_value());
            check(!o1.has_value());
            o1 = uint16_t{5};
            check(!o2.has_value());
            check(o1.get() == 5);
            o2 = 10;
            check(o2.get() == 10);
            check(o1.get() == 5);
        }
    }
    { // option(option<U>&& other)
        {
            opt::option<std::string> o1 = "123";
            opt::option<std::string_view> o2{std::move(o1)};
            check(o2.get() == "123");
            check(o1.has_value());
        }
        {
            opt::option<std::string> o1;
            opt::option<std::string_view> o2{std::move(o1)};
            check(!o2.has_value());
            check(!o1.has_value());
            o1 = "456";
            check(!o2.has_value());
            check(o1.get() == "456");
            o2 = "789";
            check(o2.get() == "789");
            check(o1.get() == "456");
        }
    }
    { // option(in_place_t, Args&&...)
        opt::option<some_struct> o1{std::in_place, 10, 20.f, 'z'};
        check(o1->a == 10);
        check(o1->b == 20.f);
        check(o1->c == 'z');
    }
    { // option(in_place_t, initializer_list<U>, Args&&...)
        {
            std::initializer_list<int> il = {1, 2, 3};
            opt::option<std::initializer_list<int>> o{std::in_place, il};
            check(o.has_value());
            check(o->size() == 3);
            check(o->begin()[0] == 1);
            check(o->begin()[1] == 2);
            check(o->begin()[2] == 3);
        }
        {
            opt::option<std::vector<int>> o{std::in_place, {4, 5, 6, 7}};
            check(o.has_value());
            check(o->size() == 4);
            check(o.get()[0] == 4);
            check(o.get()[1] == 5);
            check(o.get()[2] == 6);
            check(o.get()[3] == 7);
        }
    }
    { // operator=(const option<U>& other)
        {
            opt::option<std::string> o1 = "abc";
            check(o1.get() == "abc");
            opt::option<std::string_view> o2 = "def";
            check(o2.get() == "def");

            o1 = o2;
            check(o1.get() == "def");
            check(o2.get() == "def");
        }
        {
            opt::option<std::string> o1;
            check(!o1.has_value());
            opt::option<std::string_view> o2 = "abc";
            check(o2.get() == "abc");

            o1 = o2;
            check(o1.get() == "abc");
            check(o2.get() == "abc");
        }
        {
            opt::option<std::string> o1 = "abc";
            check(o1.get() == "abc");
            opt::option<std::string_view> o2;
            check(!o2.has_value());

            o1 = o2;
            check(!o1.has_value());
            check(!o2.has_value());
        }
        {
            opt::option<std::string> o1;
            check(!o1.has_value());
            opt::option<std::string_view> o2;
            check(!o2.has_value());

            o1 = o2;
            check(!o1.has_value());
            check(!o2.has_value());
        }
    }
    { // operator=(option<U>&& other)
        {
            opt::option<std::string_view> o1 = "abc";
            check(o1.get() == "abc");
            opt::option<std::string> o2 = "def";
            check(o2.get() == "def");

            o1 = std::move(o2);
            check(o1.get() == "def");
            check(o2.has_value());
        }
        {
            opt::option<std::string_view> o1;
            check(!o1.has_value());
            opt::option<std::string> o2 = "abc";
            check(o2.get() == "abc");

            o1 = std::move(o2);
            check(o1.get() == "abc");
            check(o2.has_value());
        }
        {
            opt::option<std::string_view> o1 = "abc";
            check(o1.get() == "abc");
            opt::option<std::string> o2;
            check(!o2.has_value());

            o1 = std::move(o2);
            check(!o1.has_value());
            check(!o2.has_value());
        }
        {
            opt::option<std::string_view> o1;
            check(!o1.has_value());
            opt::option<std::string> o2;
            check(!o2.has_value());

            o1 = std::move(o2);
            check(!o1.has_value());
            check(!o2.has_value());
        }
    }
    { // emplace(std::initializer_list<U>, Args&&...)
        {
            std::initializer_list<int> il1 = {1, 2, 3};
            opt::option o{il1};
            check(o.has_value());
            check(o->size() == 3);
            check(o->begin()[0] == 1);
            check(o->begin()[1] == 2);
            check(o->begin()[2] == 3);

            std::initializer_list<int> il2 = {4, 5};
            auto& a = o.emplace(il2);
            check(o.has_value());
            check(o->size() == 2);
            check(o->begin()[0] == 4);
            check(o->begin()[1] == 5);
            check(&a == &o.get());

            o.reset();
            check(!o.has_value());

            std::initializer_list<int> il3 = {10};
            o.emplace(il3);
            check(o.has_value());
            check(o->size() == 1);
            check(o->begin()[0] == 10);
        }
        {
            opt::option<std::vector<int>> o;
            check(!o.has_value());

            o.emplace({-1, -2, -3});
            check(o.has_value());
            check(o->size() == 3);
            check(o.get()[0] == -1);
            check(o.get()[1] == -2);
            check(o.get()[2] == -3);

            o.reset();
            check(!o.has_value());

            o.emplace({0});
            check(o.has_value());
            check(o->size() == 1);
            check(o->front() == 0);
        }
    }
}

struct base {
    base(int base_value_) : base_value{base_value_} {}
    virtual ~base() = default;

    int base_value;
};

struct derived : base {
    derived(int base_value_, int derived_value_) : base{base_value_}, derived_value{derived_value_} {}

    int derived_value;
};

void test_unique_ptr_opt_option() {
    { // option()
        opt::option<std::unique_ptr<int>> o;
        check(!o.has_value());
    }
    { // option(none_t)
        opt::option<std::unique_ptr<int>> o{opt::none};
        check(!o.has_value());
    }
    { // option(U&& value)
        {
            opt::option<std::unique_ptr<int>> o{std::make_unique<int>(123)};
            check(*o.get() == 123);
        }
        {
            opt::option<std::unique_ptr<base>> o{std::make_unique<derived>(1, 2)};
            check(o.get()->base_value == 1);
        }
    }
    { // option(option&&)
        opt::option<std::unique_ptr<int>> o1{std::make_unique<int>(3)};
        check(o1.has_value());

        opt::option<std::unique_ptr<int>> o2{std::move(o1)};
        check(*o2.get() == 3);
    }
    { // option(option<U>&& other)
        opt::option<std::unique_ptr<derived>> o1{std::make_unique<derived>(1, 2)};
        check(o1.get()->base_value == 1);
        check(o1.get()->derived_value == 2);

        opt::option<std::unique_ptr<base>> o2{std::move(o1)};
        check(o2.get()->base_value == 1);
    }
    { // option(in_place_t, Args&&...)
        opt::option<std::unique_ptr<int>> o{std::in_place, std::make_unique<int>(1)};
        check(*o.get() == 1);
    }
    { // operator=(U&&)
        {
            opt::option<std::unique_ptr<int>> o;
            check(!o.has_value());

            o = std::make_unique<int>(5);
            check(o.has_value());
            check(*o.get() == 5);
        }
        {
            opt::option<std::unique_ptr<int>> o{std::make_unique<int>(10)};
            check(o.has_value());
            check(*o.get() == 10);

            o = std::make_unique<int>(5);
            check(o.has_value());
            check(*o.get() == 5);
        }
    }
    { // operator=(option<U>&&)
        {
            opt::option<std::unique_ptr<base>> o1;
            check(!o1.has_value());

            opt::option<std::unique_ptr<derived>> o2 = std::make_unique<derived>(-1, -2);
            check(o2.has_value());

            o1 = std::move(o2);
            check(o1.has_value());
            check(o1.get()->base_value == -1);
            check(o2.has_value());
        }
    }
    { // reset()
        opt::option<std::unique_ptr<int>> o;
        check(!o.has_value());

        o.reset();
        check(!o.has_value());

        o = std::make_unique<int>(3);
        check(*o.get() == 3);

        o.reset();
        check(!o.has_value());
    }
    { // emplace(Args&&...)
        {
            opt::option<std::unique_ptr<int>> o;
            check(!o.has_value());

            o.emplace(std::make_unique<int>(23));
            check(o.has_value());
            check(*o.get() == 23);

            o.emplace(std::make_unique<int>(32));
            check(o.has_value());
            check(*o.get() == 32);
        }
        {
            opt::option<std::unique_ptr<base>> o;
            check(!o.has_value());

            o.emplace(std::make_unique<derived>(20, 30));
            check(o.has_value());
            check(o.get()->base_value == 20);

            o.emplace(std::make_unique<base>(40));
            check(o.has_value());
            check(o.get()->base_value == 40);
        }
    }
}

template<typename BFloat16>
[[maybe_unused]] void test_bfloat16() {
    using Bits = std::uint16_t;
    constexpr Bits first = 0x3f80; // 1
    constexpr Bits second = 0xc000; // -2
    opt::option<BFloat16> empty;
    check(!empty.has_value());
    empty.emplace(std::bit_cast<BFloat16>(first));
    check(std::bit_cast<Bits>(empty.get()) == first);
    opt::option<BFloat16> copy(empty);
    check(copy.has_value());
    check(std::bit_cast<Bits>(copy.get()) == first);
    empty = std::bit_cast<BFloat16>(second);
    check(std::bit_cast<Bits>(empty.get()) == second);
    empty.swap(copy);
    check(empty.has_value() && std::bit_cast<Bits>(empty.get()) == first);
    check(copy.has_value() && std::bit_cast<Bits>(copy.get()) == second);
    empty.reset();
    check(!empty.has_value());
}

// Inlined variant lifetime and discriminator accesses can retain stale TySan tags.
#if OPTION_HAS_FEATURE(type_sanitizer)
[[clang::noinline]]
#endif
OPTION_NO_SANITIZE_TYPE
void test_variant_option() {
#if OPTION_HAS_FEATURE(type_sanitizer) && defined(__GLIBCXX__)
    // libstdc++ can report stale variant tags inside the new payload's constructor.
    using Variant = std::variant<int, int>;
    test_constness_generic_opt_option<Variant>(Variant{std::in_place_index<0>, 42}, Variant{std::in_place_index<1>, 17});
#else
    test_constness_generic_opt_option<std::variant<int, std::string>>(42, std::string{"hello"});
#endif
}

}

void main_test_suite() {
    test_cv_generic_opt_option<int>(1, 2);
    test_cv_generic_opt_option<bool>(true, false);
    test_cv_generic_opt_option<float>(1.f, 2.f);
    test_cv_generic_opt_option<double>(2., 3.);
    test_constness_generic_opt_option<long double>(1.L, -2.L);
    test_constness_generic_opt_option<std::uint8_t>(0, 255);
    test_constness_generic_opt_option<std::int64_t>(-1, 2);
    test_constness_generic_opt_option<std::byte>(std::byte{0}, std::byte{255});
    test_constness_generic_opt_option<some_struct>(some_struct{1, 2.f, 'a'}, some_struct{2, 3.f, 'b'});
    test_constness_generic_opt_option<member_payload>({false, 'r'}, {true, 't'});
    test_constness_generic_opt_option<std::array<bool, 0>>({}, {});
    test_constness_generic_opt_option<std::array<int, 2>>({{1, 2}}, {{3, 4}});
    test_constness_generic_opt_option<std::pair<int, bool>>({1, false}, {2, true});
    test_variant_option();
    // Use non-owning aliases to avoid libstdc++'s intentional unsigned wrap in reference counting.
    int values[] = {1, 2};
    const std::shared_ptr<int> no_owner;
    test_constness_generic_opt_option<std::shared_ptr<int>>({no_owner, &values[0]}, {no_owner, &values[1]});
    test_constness_generic_opt_option<std::string_view>("", "borrowed");
    test_constness_generic_opt_option<std::string>("abcdefg", "supersupermegalongstringthatwillnotbesso");
    test_constness_generic_opt_option<std::vector<int>>(std::vector{1, 2, 3, 4, 5}, std::vector{6, 7, 8, 9});
    test_constness_generic_opt_option<std::vector<std::string>>(std::vector<std::string>{"hello", "world"}, std::vector<std::string>{"the string"});

    for_each_fp_type([]<typename T, fp_kind Kind> {
#if OPTION_GCC && defined(__i386__) && !defined(__SSE2__)
        // GCC needs SSE2 for 16-bit FP conversions and returns on 32-bit x86.
        // The separate niche-trait tests only inspect the object representation.
        if constexpr (sizeof(T) > 2)
#endif
        {
#if !(OPTION_CLANG && (defined(__i386__) || (OPTION_X64 && __clang_major__ < 22)))
            // Clang can miscompile __bf16 value copies on x86 with strict FP.
            // The representation-only niche tests do not require those copies.
            if constexpr (Kind == fp_kind::bfloat16) {
                test_bfloat16<T>();
            }
#endif
            // Clang's strict FP backend can fail when comparing bfloat16 directly.
#if !OPTION_CLANG
            test_constness_generic_opt_option<T>(T{1}, T{-2});
#endif
        }
    });

    // both pointers refer into the same array so their ordering is defined
    test_constness_generic_opt_option<int*>(&values[0], &values[1]);
    test_constness_generic_opt_option<const int*>(&values[0], &values[1]);
    test_constness_generic_opt_option<int(*)()>(+[] { return 1; }, nullptr);

    test_constness_generic_opt_option<std::array<bool, 2>>({{true, false}}, {{false, true}});
    test_constness_generic_opt_option<std::array<float, 2>>({{1.f, 2.f}}, {{3.f, 4.f}});
    test_constness_generic_opt_option<niche_state>(niche_state::first, niche_state::second);
    test_constness_generic_opt_option<std::array<niche_state, 2>>({{niche_state::first, niche_state::reserved}}, {{niche_state::second, niche_state::first}});

    test_constness_generic_opt_option<opt::option<bool>>(opt::none, true);
    test_constness_generic_opt_option<opt::option<int>>(opt::none, 42);
    test_constness_generic_opt_option<opt::option<int, opt::niche<-1>>>(opt::none, 42);

    test_constness_generic_opt_option<bool, opt::must_niche>(true, false);
    test_constness_generic_opt_option<bool, opt::flag>(true, false);
    test_constness_generic_opt_option<int, opt::niche<-1>>(0, 1);
    test_constness_generic_opt_option<int, opt::min>((std::numeric_limits<int>::max)(), 0);
    test_constness_generic_opt_option<int, opt::max>((std::numeric_limits<int>::min)(), 0);
    test_constness_generic_opt_option<float, opt::qnan>(1.f, -2.f);
    test_constness_generic_opt_option<double, opt::snan>(1., -2.);
    test_constness_generic_opt_option<member_payload, opt::member<&member_payload::marker>>({false, 'a'}, {true, 'b'});
    test_constness_generic_opt_option<some_struct, opt::member<&some_struct::a>>({10, 20.f, 'x'}, {20, 30.f, 'y'});
    test_constness_generic_opt_option<some_struct, opt::member<&some_struct::b>>({11, 21.f, 'a'}, {21, 31.f, 'i'});
    test_constness_generic_opt_option<some_struct, opt::member<&some_struct::c>>({12, 22.f, 't'}, {22, 32.f, 'q'});

    test_special_opt_option();
    test_unique_ptr_opt_option();
}

OPTION_SUPPRESS_COMMON_WARNINGS_POP
