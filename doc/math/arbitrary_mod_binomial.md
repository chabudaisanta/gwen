---
title: 任意 mod 二項係数 (arbitrary_mod_binomial.hpp)
documentation_of: //include/gwen/math/arbitrary_mod_binomial.hpp
---

# 任意 mod 二項係数 (arbitrary_mod_binomial.hpp)

実行時に指定した法 $m$ に対して、二項係数 $\binom{n}{k} \bmod m$ を計算します。法を素数冪に分解し、それぞれで計算した剰余を中国剰余定理で合成します。法とテーブルはインスタンスごとに保持します。

## **ArbitraryModBinomial**

```cpp
explicit ArbitraryModBinomial(i32 mod, i32 precompute_limit = 20'000'000)
```

$m$ の素数冪因子を $m_i=p_i^{q_i}$ とします。各 $m_i$ について、$p_i$ の倍数を除いた階乗とその逆元を添字 $B_i = \min(\text{precompute\_limit}, m_i-1)$ まで前計算します。

**制約**

- $1 \le m < 2^{30}$
- $0 \le \text{precompute\_limit}$

**計算量**

- 時間 $O\bigl(\sqrt m + \sum_i (B_i + 1 + \log m_i)\bigr)$
- 空間 $O\bigl(1 + \sum_i (B_i + 1)\bigr)$

## **comb**

```cpp
i32 binomial.comb(i64 n, i64 k) const
```

$\binom{n}{k} \bmod m$ を $0$ 以上 $m$ 未満の整数で返します。$k < 0$、$k > n$、$m = 1$ のいずれかでは $0$ を返します。

**制約**

- $0 \le k \le n$ のクエリでは、全ての素数冪について $B_i = m_i - 1$ を満たすか、$n \le \text{precompute\_limit}$ を満たすこと。例えば $m \le 10^7$ なら、既定の前計算上限で `i64` の非負範囲を扱えます。

**計算量**

- 時間 $O\bigl(1 + \sum_i (1 + \log_{p_i}(n+1))\bigr)$
- 追加空間 $O(1)$

## 使用例

```cpp
#include "gwen/math/arbitrary_mod_binomial.hpp"

const gwen::ArbitraryModBinomial binomial(12);
const auto residue = binomial.comb(8, 3);  // 56 mod 12 = 8
```

## 参考

- [Nyaan's Library の任意 mod 二項係数](https://nyaannyaan.github.io/library/modulo/arbitrary-mod-binomial.hpp.html)
