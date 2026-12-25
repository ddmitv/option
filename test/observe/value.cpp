
#include <tests.hpp>
#include <opt/option.hpp>

// https://github.com/llvm/llvm-project/blob/main/libcxx/test/std/utilities/optional/optional.object/optional.object.observe/value.pass.cpp

namespace {

struct X {
    [[maybe_unused]] X() = default;
    constexpr int test() const& { return 3; }
    constexpr int test() & { return 4; }
    constexpr int test() const&& { return 5; }
    constexpr int test() && { return 6; }
};

template <typename T>
constexpr void test_contract() {
    using O = opt::option<T>;

    static_assert(std::is_same_v<decltype(std::declval<O&>().value()), T&>);
    static_assert(std::is_same_v<decltype(std::declval<const O&>().value()), const T&>);
    static_assert(std::is_same_v<decltype(std::declval<O&&>().value()), T&&>);
    static_assert(std::is_same_v<decltype(std::declval<const O&&>().value()), const T&&>);

    static_assert(!noexcept(std::declval<O&>().value()));
    static_assert(!noexcept(std::declval<const O&>().value()));
    static_assert(!noexcept(std::declval<O&&>().value()));
    static_assert(!noexcept(std::declval<const O&&>().value()));
}

constexpr bool test() {
    test_contract<int>();
    test_contract<float>();
    test_contract<double>();
    test_contract<X>();

    test_contract<const int>();
    test_contract<const float>();
    test_contract<const double>();
    test_contract<const X>();

    {
        opt::option<X> opt(X{});

        check(static_cast<const opt::option<X>&>(opt).value().test() == 3);
        check(opt.value().test() == 4);
        check(static_cast<const opt::option<X>&&>(opt).value().test() == 5);
        check(static_cast<opt::option<X>&&>(opt).value().test() == 6);
    }
    return true;
}

}

void observe_methods_test_suite() {
    static_assert(test());
    test();

    SUPPRESS_WCONSUMED(
    {
        opt::option<X> o;
        check_throw((void)o.value(), opt::bad_access);
        check_throw((void)static_cast<const opt::option<X>&>(o).value(), opt::bad_access);
        check_throw((void)static_cast<const opt::option<X>&&>(o).value(), opt::bad_access);
        check_throw((void)static_cast<opt::option<X>&&>(o).value(), opt::bad_access);
    }
    {
        opt::option<X> o(X{});
        check_no_throw((void)o.value());
        check_no_throw((void)static_cast<const opt::option<X>&>(o).value());
        check_no_throw((void)static_cast<opt::option<X>&&>(o).value());
        check_no_throw((void)static_cast<const opt::option<X>&&>(o).value());
    }
    )
}
