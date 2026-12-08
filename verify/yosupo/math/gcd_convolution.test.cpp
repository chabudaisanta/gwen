#define PROBLEM "https://judge.yosupo.jp/problem/gcd_convolution"

#include <iostream>
#include <vector>

#include "gwen/math/prime.hpp"
#include "gwen/types.hpp"

#define USE_ACL_MODINT 0
#if USE_ACL_MODINT
#include <atcoder/modint>
using mint = atcoder::modint998244353;
#else
#include "gwen/mod/modint.hpp"
using mint = gwen::modint998244353;
#endif

using namespace gwen;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    i32 n;
    std::cin >> n;
    std::vector<i32> a(n + 1), b(n + 1);
    for (i32 i = 1; i <= n; ++i) std::cin >> a[i];
    for (i32 i = 1; i <= n; ++i) std::cin >> b[i];

    // 各 k について、両方の添字が k の倍数である項の和を求める。
    std::vector<mint> multiple_products(n + 1);
    for (i32 k = 1; k <= n; ++k) {
        mint sum_a = 0, sum_b = 0;
        for (i32 multiple = k; multiple <= n; multiple += k) {
            sum_a += a[multiple];
            sum_b += b[multiple];
        }
        multiple_products[k] = sum_a * sum_b;
    }

    // メビウス反転で、添字の最大公約数が k である項の和を取り出す。
    const auto mu = mobius_table(n);
    for (i32 k = 1; k <= n; ++k) {
        mint result = 0;
        const i32 max_divisor = n / k;
        for (i32 d = 1; d <= max_divisor; ++d) {
            result += mint(mu[d]) * multiple_products[k * d];
        }
        std::cout << result.val() << (k == n ? '\n' : ' ');
    }
}
