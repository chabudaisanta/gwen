---
title: 全点対最短経路 (Pruned Report-and-Run)
documentation_of: //include/gwen/graph/report_and_run.hpp
---

# 全点対最短経路 (Pruned Report-and-Run)

負の辺重みを含むグラフの全点対最短距離を求めます。Pruned Report-and-Run は、最短経路の最初と最後の辺を使い、各候補の通知先を絞ります。負辺がある場合は Johnson 法で再重み付けします。 [後続論文（第 4 節・系 8）](https://arxiv.org/abs/2612.10885) · [先行論文（Report-and-Run）](https://arxiv.org/abs/2612.03886)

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

- 最悪時間は $O(N(N+M))$、空間は $O(N^2+M)$。$N$ は頂点数、$M$ は辺数です。無向辺は両方向を数えます。
- $M=O(N)$ の疎グラフでは、時間・空間ともに $O(N^2)$。
