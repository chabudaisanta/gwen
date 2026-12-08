#pragma once

#include <algorithm>
#include <cassert>
#include <vector>

#include "gwen/mod/mod.hpp"
#include "gwen/types.hpp"

namespace gwen {

/**
 * @brief 実行時に指定した法で二項係数を計算するクラス
 * @details 法を素数冪に分解し、それぞれで求めた剰余を中国剰余定理で合成します。
 */
class ArbitraryModBinomial {
    struct PrimePower {
        i32 prime;
        i32 exponent;
        i32 modulus;
        i64 crt_weight;
        std::vector<i32> factorial;
        std::vector<i32> inverse_factorial;

        PrimePower(i32 p, i32 e, i32 m, i32 mod, i32 precompute_limit)
            : prime(p),
              exponent(e),
              modulus(m),
              crt_weight(static_cast<i64>(mod / m) * inv_mod(mod / m, m)),
              factorial(std::min(precompute_limit, m - 1) + 1),
              inverse_factorial(factorial.size()) {
            const i32 last = static_cast<i32>(factorial.size()) - 1;
            factorial[0] = 1;
            for (i32 i = 1; i <= last; ++i) {
                factorial[i] = factorial[i - 1];
                if (i % prime != 0) factorial[i] = static_cast<i64>(factorial[i]) * i % modulus;
            }
            inverse_factorial[last] = inv_mod(factorial[last], modulus);
            for (i32 i = last; i > 0; --i) {
                inverse_factorial[i - 1] = inverse_factorial[i];
                if (i % prime != 0) {
                    inverse_factorial[i - 1] = static_cast<i64>(inverse_factorial[i]) * i % modulus;
                }
            }
        }

        i64 comb(i64 n, i64 k) const {
            assert(factorial.size() == static_cast<usize>(modulus) || n < static_cast<i64>(factorial.size()));
            i64 r = n - k;
            i64 result = 1;
            i32 valuation = 0;
            i32 digit = 0;
            bool negate = false;
            while (n > 0) {
                result = result * factorial[n % modulus] % modulus;
                result = result * inverse_factorial[k % modulus] % modulus;
                result = result * inverse_factorial[r % modulus] % modulus;
                n /= prime;
                k /= prime;
                r /= prime;

                // 桁の繰り上がりを数え、素数冪の完全ブロックに対応する符号も求める。
                const i32 carry = static_cast<i32>(n - k - r);
                valuation += carry;
                if (valuation >= exponent) return 0;
                ++digit;
                if (digit >= exponent && carry != 0) negate = !negate;
            }
            // 8 以上の 2 冪では、完全ブロックの単元の積が 1 になる。
            if (negate && (prime != 2 || exponent < 3)) result = modulus - result;
            return result * pow_mod(prime, valuation, modulus) % modulus;
        }
    };

    i32 mod_;
    std::vector<PrimePower> factors_;

public:
    /**
     * @brief 法を固定し、各素数冪の階乗と逆元を前計算します。
     * @param mod 二項係数を計算する法
     * @param precompute_limit 各テーブルで前計算する添字の上限
     * @pre `1 <= mod < 2^30` かつ `0 <= precompute_limit`
     */
    explicit ArbitraryModBinomial(i32 mod, i32 precompute_limit = 20'000'000) : mod_(mod) {
        assert(1 <= mod && mod < (i32{1} << 30));
        assert(precompute_limit >= 0);

        i32 remaining = mod;
        for (i32 p = 2; static_cast<i64>(p) * p <= remaining; ++p) {
            if (remaining % p != 0) continue;
            i32 exponent = 0;
            i32 modulus = 1;
            do {
                remaining /= p;
                ++exponent;
                modulus *= p;
            } while (remaining % p == 0);
            factors_.emplace_back(p, exponent, modulus, mod, precompute_limit);
        }
        if (remaining > 1) factors_.emplace_back(remaining, 1, remaining, mod, precompute_limit);
    }

    /**
     * @brief 二項係数をコンストラクタで指定した法で割った余りを返します。
     * @param n 総数
     * @param k 選ぶ数
     * @pre `0 <= k <= n` のとき、全ての素数冪についてテーブルが揃っているか、
     *      `n <= precompute_limit` を満たすこと。
     * @return `0 <= k <= n` なら二項係数の剰余、それ以外なら 0。法が 1 の場合は常に 0。
     */
    i32 comb(i64 n, i64 k) const {
        if (k < 0 || k > n) return 0;
        i64 result = 0;
        for (const auto& factor : factors_) {
            result = (result + factor.comb(n, k) * factor.crt_weight) % mod_;
        }
        return static_cast<i32>(result);
    }
};

}  // namespace gwen
