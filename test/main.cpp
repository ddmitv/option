// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#include <cstdio>
#include <cstdlib>

#include "tests.hpp"

void on_check_failed(const char* message, const char* filename, unsigned int line, const char* function) {
    std::fprintf(stderr, "check failed: (%s)\n", message);
    std::fprintf(stderr, "  in function: %s\n", function);
    std::fprintf(stderr, "  at %s:%u\n", filename, line);
    std::fflush(stderr);
}

#define run_test_suite(suite) \
    void suite(); \
    std::puts("> " #suite); \
    std::fflush(stdout); \
    suite()

int main() {
    run_test_suite(main_test_suite);
    run_test_suite(lifetime_test_suite);
    run_test_suite(niche_test_suite);
    run_test_suite(niche_traits_test_suite);
    run_test_suite(none_test_suite);
    run_test_suite(comp_with_none_test_suite);
    run_test_suite(comp_with_t_test_suite);
    run_test_suite(relops_test_suite);
    run_test_suite(default_none_ctor_test_suite);
    run_test_suite(from_u_ctor_test_suite);
    run_test_suite(deduction_guides_test_suite);
    run_test_suite(option_iterator_test_suite);
    run_test_suite(observe_methods_test_suite);
    run_test_suite(conv_copy_ctor_test_suite);
    run_test_suite(copy_ctor_test_suite);
    run_test_suite(conv_move_ctor_test_suite);
    run_test_suite(in_place_ctor_test_suite);
    run_test_suite(move_ctor_test_suite);
    run_test_suite(from_u_assign_test_suite);
    run_test_suite(conv_copy_assign_test_suite);
    run_test_suite(copy_assign_test_suite);
    run_test_suite(conv_move_assign_test_suite);
    run_test_suite(move_assign_test_suite);
    run_test_suite(none_assign_test_suite);
    run_test_suite(emplace_test_suite);
    run_test_suite(reset_test_suite);
    run_test_suite(dtor_test_suite);
    run_test_suite(value_or_test_suite);
    run_test_suite(swap_test_suite);
    run_test_suite(op_arrow_test_suite);
    run_test_suite(has_value_test_suite);
    run_test_suite(dereference_test_suite);

    std::puts("Tests successfully completed");
}
