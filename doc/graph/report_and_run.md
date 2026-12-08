---
title: 全点対最短経路 (Report-and-Run)
documentation_of: //include/gwen/graph/report_and_run.hpp
---

# 全点対最短経路 (Report-and-Run)

負の辺重みを含むグラフの全点対最短距離を求めます。論文 v1 の第 2 節と第 4.1 節に基づき、Johnson 法による再重み付けと、重み 0 の辺を使った次数削減を行います。次数削減後の頂点数を $K$ とし、$K^2 \geq N^3$ の場合は元の頂点上で Floyd–Warshall 法を使います。 [Report-and-Run: A Simple Optimal Algorithm for All-Pairs Shortest Paths in Sparse Graphs](https://arxiv.org/abs/2612.03886)

## **report_and_run**

```cpp
template <graph G>
    requires std::signed_integral<typename G::weight_type> && (sizeof(typename G::weight_type) <= sizeof(i64))
std::optional<std::vector<std::vector<typename G::weight_type>>> report_and_run(const G& g);
```

グラフに負閉路があれば `std::nullopt` を返します。それ以外の場合、`dist[u][v]` が頂点 $u$ から $v$ への最短距離となる行列を返します。到達不能時の値は `std::numeric_limits<G::weight_type>::max()` です。空グラフに対しては、値を持つ空行列を返します。無向グラフの各辺は両方向にたどれます。

**制約**

- `g` は `graph` コンセプトを満たす構築済みグラフであること。
- 隣接辺から宛先 `v` と重み `w` を取得できること。
- 辺重みの型は 64 ビット以下の符号付き整数型であること。
- 有限の最短距離は、重み型の最小値以上かつ最大値未満であること。

**計算量**

- 時間・空間ともに最悪 $O((N+M)^2)$。$N$ は頂点数、$M$ は辺数です。無向辺は両方向を数えます。
- $M=O(N)$ の疎グラフでは、時間・空間ともに $O(N^2)$。
- Floyd–Warshall 法を使う場合は、空間 $O(N^2+M)$。時間は負辺があれば Johnson 法の前処理を含めて $O(N^3+NM)$、負辺がなければ $O(N^3+M)$。
