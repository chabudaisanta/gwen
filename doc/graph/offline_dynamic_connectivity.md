---
title: オフライン動的連結性
documentation_of: //include/gwen/graph/offline_dynamic_connectivity.hpp
---

# オフライン動的連結性

無向グラフに対する辺の追加・削除と、2 頂点間の連結判定を一括処理します。操作を時系列順に登録すると、`solve()` が各判定時点での結果を返します。自己ループと多重辺を扱えます。

## **コンストラクタ**

```cpp
explicit OfflineDynamicConnectivity(i32 n)
```

頂点番号 $0, \ldots, n-1$ の、辺のないグラフを作ります。

**制約**

- $0 \le n$

**計算量**

- $O(1)$

## **add_edge**

```cpp
void add_edge(i32 u, i32 v)
```

頂点 `u` と `v` を結ぶ辺を 1 本追加する操作を登録します。すでに同じ端点を持つ辺がある場合は、その本数が 1 増えます。

**制約**

- $0 \le u, v < n$

**計算量**

- 償却 $O(1)$

## **remove_edge**

```cpp
void remove_edge(i32 u, i32 v)
```

頂点 `u` と `v` を結ぶ辺を 1 本削除する操作を登録します。追加時と逆の順序で端点を指定できます。

**制約**

- $0 \le u, v < n$
- この操作の直前に `u` と `v` を結ぶ辺が 1 本以上存在すること。

**計算量**

- 償却 $O(1)$

## **query_same**

```cpp
void query_same(i32 u, i32 v)
```

この時点で `u` と `v` が同じ連結成分に属するかを判定する操作を登録します。`u == v` のとき、判定結果は `true` です。

**制約**

- $0 \le u, v < n$

**計算量**

- 償却 $O(1)$

## **solve**

```cpp
std::vector<bool> solve() const
```

登録済みの操作を処理し、連結判定の結果を登録順で返します。判定が 0 件の場合は空の配列を返します。`solve()` を呼んだ後も操作を追加でき、再実行すると追加分を含むすべての判定結果が返ります。

**制約**

- 登録したすべての操作が、それぞれの制約を満たすこと。

**計算量**

- $Q$ を登録した操作の総数として、時間 $O(n + Q \log(Q+2) \log(n+2))$、空間 $O(n + Q \log(Q+2))$

## 使用例

```cpp
#include "gwen/graph/offline_dynamic_connectivity.hpp"

int main() {
    gwen::OfflineDynamicConnectivity dc(3);
    dc.add_edge(0, 1);
    dc.add_edge(1, 2);
    dc.query_same(0, 2);
    dc.remove_edge(1, 2);
    dc.query_same(0, 2);
    const auto answers = dc.solve();  // {true, false}
}
```
