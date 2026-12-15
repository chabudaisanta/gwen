---
title: ビット集合のゼータ変換・メビウス変換
documentation_of: //include/gwen/math/subset_transform.hpp
---

各添字を集合のビットマスクとして扱い、配列 `a` をその場で更新します。以下では配列の長さを $N$ とします。すべての関数で $N$ は正の 2 の冪です。$N = 1$ の場合、唯一の要素はそのままです。

## **subset_zeta**

```cpp
template <typename T>
void subset_zeta(std::vector<T>& a)
```

各集合 $S$ について、元の配列の $T \subseteq S$ に対応する要素を加算します。

**制約**

- $N$ は正の 2 の冪です。
- `T` の左辺値に対する `+=` が定義され、可換かつ結合的な加法を行います。

**計算量**

- $O(N \log N)$ 回の演算と $O(1)$ の補助領域。

## **superset_zeta**

```cpp
template <typename T>
void superset_zeta(std::vector<T>& a)
```

各集合 $S$ について、元の配列の $T \supseteq S$ に対応する要素を加算します。

**制約**

- $N$ は正の 2 の冪です。
- `T` の左辺値に対する `+=` が定義され、可換かつ結合的な加法を行います。

**計算量**

- $O(N \log N)$ 回の演算と $O(1)$ の補助領域。

## **subset_mobius**

```cpp
template <typename T>
void subset_mobius(std::vector<T>& a)
```

`subset_zeta` の逆変換です。

**制約**

- $N$ は正の 2 の冪です。
- `T` の左辺値に対する `-=` が定義され、ゼータ変換で使った加法の逆演算を行います。

**計算量**

- $O(N \log N)$ 回の演算と $O(1)$ の補助領域。

## **superset_mobius**

```cpp
template <typename T>
void superset_mobius(std::vector<T>& a)
```

`superset_zeta` の逆変換です。

**制約**

- $N$ は正の 2 の冪です。
- `T` の左辺値に対する `-=` が定義され、ゼータ変換で使った加法の逆演算を行います。

**計算量**

- $O(N \log N)$ 回の演算と $O(1)$ の補助領域。

## **subset_zeta_with**

```cpp
template <monoid M>
void subset_zeta_with(std::vector<typename M::S>& a)
```

各集合 $S$ について、元の配列の $T \subseteq S$ に対応する要素を `M::op` で集約します。

**制約**

- $N$ は正の 2 の冪です。
- `M::op` は可換モノイドの二項演算です。
- `M::op` が `const` 左辺値の要素を受け取れない場合、要素をコピーできることが必要です。

**計算量**

- $O(N \log N)$ 回の演算と $O(1)$ の補助領域。

## **superset_zeta_with**

```cpp
template <monoid M>
void superset_zeta_with(std::vector<typename M::S>& a)
```

各集合 $S$ について、元の配列の $T \supseteq S$ に対応する要素を `M::op` で集約します。

**制約**

- $N$ は正の 2 の冪です。
- `M::op` は可換モノイドの二項演算です。
- `M::op` が `const` 左辺値の要素を受け取れない場合、要素をコピーできることが必要です。

**計算量**

- $O(N \log N)$ 回の演算と $O(1)$ の補助領域。

## **subset_mobius_with**

```cpp
template <abel A>
void subset_mobius_with(std::vector<typename A::S>& a)
```

同じ演算を指定した `subset_zeta_with` の逆変換です。`A::op` と `A::inv` を使います。

**制約**

- $N$ は正の 2 の冪です。
- `A` はアーベル群の公理を満たします。
- `A::op` または `A::inv` が `const` 左辺値の要素を受け取れない場合、要素をコピーできることが必要です。

**計算量**

- $O(N \log N)$ 回の演算と $O(1)$ の補助領域。

## **superset_mobius_with**

```cpp
template <abel A>
void superset_mobius_with(std::vector<typename A::S>& a)
```

同じ演算を指定した `superset_zeta_with` の逆変換です。`A::op` と `A::inv` を使います。

**制約**

- $N$ は正の 2 の冪です。
- `A` はアーベル群の公理を満たします。
- `A::op` または `A::inv` が `const` 左辺値の要素を受け取れない場合、要素をコピーできることが必要です。

**計算量**

- $O(N \log N)$ 回の演算と $O(1)$ の補助領域。
