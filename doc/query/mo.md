---
title: Mo's Algorithm (Mo法)
documentation_of: //include/gwen/query/mo.hpp
---

## 概要

オフラインの区間クエリを処理する Mo 法です。クエリの処理順は、ヒルベルト順と左端のブロック順から選べます。結果の配列はクエリの登録順で返します。

## コンストラクタ

```cpp
explicit Mo(i32 n)
explicit Mo(i32 n, i32 block_size)
```

対象となる配列の要素数 $n$ で初期化します。引数が $n$ だけの場合はヒルベルト順で処理します。

`Mo mo(n, block_size);` とすると、左端 `l` のブロック番号 `l / block_size` の昇順で処理します。呼び出し側の処理とブロック分けをそろえるには、同じ幅を指定します。同じブロック内では、右端 `r` を偶数ブロックで昇順、奇数ブロックで降順に並べます。ブロック番号と右端が同じクエリ同士の処理順は未規定です。

**制約**

- $0 \le n \le 10^8$
- 2 引数の場合は $1 \le \mathrm{block\_size}$

**計算量**

- $O(1)$

## メソッド

### add_query

```cpp
void add_query(i32 l, i32 r)
```

クエリとして区間 $[l, r)$ を追加します。

**制約**

- $0 \le l \le r \le n$

**計算量**

- ヒルベルト順では償却 $O(\log(n+2))$
- ブロック順では償却 $O(1)$

---

### solve (左右共通の処理の場合)

```cpp
template <
    std::invocable<i32> Add,
    std::invocable<i32> Del,
    std::invocable<i32> Calc>
auto solve(Add add, Del del, Calc calc)
```

追加されたすべてのクエリを処理し、結果の配列を返します。
区間の拡張時と縮小時に左右で共通の処理を行える場合（例：区間和や区間内の要素の出現回数など）はこちらのオーバーロードが便利です。

- `add(idx)` : インデックス `idx` の要素を区間に追加する処理を記述します。
- `del(idx)` : インデックス `idx` の要素を区間から削除する処理を記述します。
- `calc(query_id)` : 現在の区間の状態をもとに、`query_id` 番目のクエリの答えを返す処理を記述します。

**制約**

- コールバック関数 `Add`, `Del`, `Calc` が `std::invocable` の制約を満たすこと。

**計算量**

- [左右で異なる処理の場合](#solve-左右で異なる処理の場合)と同じです。

---

### solve (左右で異なる処理の場合)

```cpp
template <
    std::invocable<i32, i32> IL,
    std::invocable<i32, i32> DL,
    std::invocable<i32, i32> IR,
    std::invocable<i32, i32> DR,
    std::invocable<i32> GR>
auto solve(IL increment_l, DL decrement_l, IR increment_r, DR decrement_r, GR get_res)
```

区間の拡張・縮小方向（左端か右端か）によって処理が異なる場合に使用する汎用バージョンです。
（例：区間転倒数のように、左に追加するか右に追加するかで処理が変わる場合）

- `increment_l(l, r)` : 左端 `l` をインクリメント (区間を縮小) する際に呼ばれる関数。**縮小前の区間** $[l, r)$ が渡されます。
- `decrement_l(l, r)` : 左端 `l` をデクリメント (区間を拡張) する際に呼ばれる関数。**拡張後の区間** $[l, r)$ が渡されます。
- `increment_r(l, r)` : 右端 `r` をインクリメント (区間を拡張) する際に呼ばれる関数。**拡張前の区間** $[l, r)$ が渡されます。
- `decrement_r(l, r)` : 右端 `r` をデクリメント (区間を縮小) する際に呼ばれる関数。**縮小後の区間** $[l, r)$ が渡されます。
- `get_res(query_id)` : 現在の区間の状態をもとに、`query_id` 番目のクエリの答えを返す処理を記述します。

**制約**

- コールバック関数群がすべて適切に定義されていること。

**計算量**

- $Q$ をクエリ数とすると、ソートに $O(Q\log(Q+1))$ かかり、`get_res` を $Q$ 回呼び出します。
- 左右の端点を 1 要素動かすたびに、対応するコールバックを 1 回呼び出します。ヒルベルト順での移動回数は $O((n+Q)\sqrt{n})$ です。
- ブロック順では、$B$ をブロック幅として、端点の移動回数は $O(Q\min(B,n) + n\min(Q,\lfloor n/B\rfloor+1))$ です。
