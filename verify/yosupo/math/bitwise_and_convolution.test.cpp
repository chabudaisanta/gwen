#define PROBLEM "https://judge.yosupo.jp/problem/bitwise_and_convolution"

#include <iostream>
#include <vector>

#include "gwen/math/subset_transform.hpp"
#include "gwen/types.hpp"

#define USE_ACL_MODINT 0
#if USE_ACL_MODINT
#include <atcoder/modint>
using mint = atcoder::modint998244353;
#else
#include "gwen/mod/modint.hpp"
using mint = gwen::modint998244353;
#endif

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    gwen::i32 n;
    std::cin >> n;
    const gwen::usize size = gwen::usize{1} << n;
    std::vector<mint> a(size), b(size);
    for (auto* values : {&a, &b}) {
        for (auto& value : *values) {
            gwen::i32 input;
            std::cin >> input;
            value = input;
        }
    }

    gwen::superset_zeta(a);
    gwen::superset_zeta(b);
    for (gwen::usize i = 0; i < size; ++i) a[i] *= b[i];
    gwen::superset_mobius(a);

    for (gwen::usize i = 0; i < size; ++i) {
        std::cout << a[i].val() << (i + 1 == size ? '\n' : ' ');
    }
}
