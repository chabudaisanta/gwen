---
title: 最大流 (max_flow.hpp)
documentation_of: //include/gwen/graph/max_flow.hpp
---

# 最大流

有向グラフの最大流を求める `Dinic<Cap>` と `PushRelabel<Cap>` を提供します。どちらも残余グラフを保持し、共通の API で利用できます。Dinic 法の経路探索は反復処理で行い、Push–Relabel 法は超過流のある頂点を FIFO で処理します。

## **Dinic** / **PushRelabel**

```cpp
Dinic<Cap> g(i32 n);
PushRelabel<Cap> g(i32 n);
```

頂点を `0` から `n - 1` まで持つ空のグラフを作ります。

**制約**

- `n >= 0`
- `Cap` は `bool` を除く cv 修飾のない整数型

**計算量**

- $O(n)$

## **add_edge**

```cpp
i32 g.add_edge(i32 from, i32 to, Cap capacity);
```

有向辺を追加して ID を返します。ID は追加順に `0` から割り当てられます。自己ループ、平行辺、逆向きの辺を追加できます。

**制約**

- `0 <= from, to < n`
- `capacity >= 0`
- 追加後の辺数と、各頂点の残余グラフでの出次数は `i32` に収まる

**計算量**

- 償却 $O(1)$

## **max_flow**

```cpp
Cap g.max_flow(i32 source, i32 sink);
```

現在の残余グラフで始点から終点に流せる最大流量を返し、各辺の流量を更新します。続けて同じ端点で呼ぶと、辺の追加によって新たに流せる量を求められます。

**制約**

- `0 <= source, sink < n` かつ `source != sink`
- 同じグラフへの呼び出しでは端点の組を固定する
- 追加で流せる量は `Cap` に収まる
- `PushRelabel` では、呼び出し開始時の始点の出残余容量の合計が `Cap` に収まる。自己ループは合計から除く

**計算量**

$V$ を頂点数、$E$ を追加した辺数とします。両方式の空間計算量は $O(V+E)$ です。

- `Dinic` は $O(V+V^2 E)$
- `PushRelabel` は $O(V^3+VE)$

## **min_cut**

```cpp
std::vector<bool> g.min_cut(i32 source) const;
```

正の容量を持つ残余辺を通って始点から到達できる頂点を `true` で返します。最大流の直後に同じ始点を渡すと、最小カットの始点側を得られます。

**制約**

- `0 <= source < n`

**計算量**

- $O(V+E)$

## **get_edge**

```cpp
Edge g.get_edge(i32 id) const;
```

辺の始点 `from`、終点 `to`、元の容量 `capacity`、現在の流量 `flow` を返します。

**制約**

- `id` は `add_edge` が返した ID

**計算量**

- $O(1)$

## 使用例

```cpp
#include "gwen/graph/max_flow.hpp"

gwen::Dinic<gwen::i64> g(3);
const gwen::i32 edge = g.add_edge(0, 1, 4);
g.add_edge(1, 2, 3);
const auto flow = g.max_flow(0, 2);  // 3
const auto cut = g.min_cut(0);       // {true, true, false}
const auto used = g.get_edge(edge);  // used.flow == 3
```
