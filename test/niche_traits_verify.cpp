#include <opt/option.hpp>

namespace {

struct non_trivially_destructible {
    explicit non_trivially_destructible(int) noexcept;
    ~non_trivially_destructible();
};

struct throwing_sentinel {
    explicit throwing_sentinel(int) noexcept(false);
};

[[maybe_unused]] void test() {
    // error: opt::option<T, opt::must_niche> requires at least one available niche
    (void)sizeof(opt::niche_traits<int, opt::must_niche>);
    // error: opt::niche<Value> requires a trivially destructible T
    (void)sizeof(opt::niche_traits<non_trivially_destructible, opt::niche<-1>>);
    // error: opt::niche<Value> requires a nothrow-constructible sentinel
    (void)sizeof(opt::niche_traits<throwing_sentinel, opt::niche<-1>>);
}

}
