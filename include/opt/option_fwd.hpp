// Copyright 2025 Dima Dmitriev.
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#pragma once

namespace opt::inline v1 {

template<class T, class Traits>
class option;

namespace impl {
    struct none_secret_tag {
        explicit none_secret_tag() = default;
    };
}

// https://eel.is/c++draft/optional#nullopt
struct none_t {
    constexpr explicit none_t(impl::none_secret_tag) {}
};
inline constexpr none_t none{impl::none_secret_tag{}};

template<class>
struct is_option { static constexpr bool value = false; };
template<class T, class Traits>
struct is_option<option<T, Traits>> { static constexpr bool value = true; };

template<class>
inline constexpr bool is_option_v = false;
template<class T, class Traits>
inline constexpr bool is_option_v<option<T, Traits>> = true;

struct standard {};
struct flag {};
struct must_niche {};

template<auto Value>
struct niche {};

template<auto Member>
struct member {};

struct max {};
struct min {};
struct qnan {};
struct snan {};

template<typename T, typename Policy>
struct niche_traits;

using niche_index = std::uintmax_t;

}
