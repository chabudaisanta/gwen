---
title: 強連結成分と縮約
documentation_of: //include/gwen/graph/scc.hpp
---

# 強連結成分と縮約

有向グラフを強連結成分に分解し、各成分を頂点とする縮約 DAG を作ります。

## **StronglyConnectedComponents**

~~~cpp
StronglyConnectedComponents(const GraphBase<EdgeType, true>& g)
~~~

Kosaraju 法で強連結成分を求めます。成分 ID は 0 始まりで、縮約 DAG のすべての辺は小さい ID から大きい ID へ向きます。

**制約**

- `EdgeType` は `gwen::edge` を満たすこと。
- `g` は構築済みであること。

**計算量**

- 頂点数を $V$、辺数を $E$ として、時間・領域ともに $O(V + E)$。

## **component_id**

~~~cpp
i32 scc.component_id(i32 v) const
~~~

頂点 `v` が属する成分の ID を返します。

**制約**

- $0 \le v < V$

**計算量**

- $O(1)$

## **components**

~~~cpp
const std::vector<std::vector<i32>>& scc.components() const
~~~

成分 ID の順に、各成分に属する頂点の一覧を返します。同じ成分内での頂点順は未規定です。

**制約**

- 返された参照は取得元の `scc` が生存している間に使用すること。

**計算量**

- $O(1)$

## **condensation**

~~~cpp
const DirectedGraph<i32>& scc.condensation() const
~~~

構築済みの縮約 DAG を返します。頂点番号は成分 ID です。元のグラフに異なる成分を結ぶ辺があれば、その成分対に同じ向きの辺を 1 本追加します。縮約後の辺の重みはすべて 1 です。

**制約**

- 返された参照は取得元の `scc` が生存している間に使用すること。

**計算量**

- $O(1)$
