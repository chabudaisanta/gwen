---
title: トポロジカルソート
documentation_of: //include/gwen/graph/topological_sort.hpp
---

# トポロジカルソート

## **topological_sort**

~~~cpp
std::optional<std::vector<i32>> topological_sort(const GraphBase<EdgeType, true>& g)
~~~

深さ優先探索で、すべての辺について始点が終点より先に現れる頂点順序を 1 つ返します。順序が複数ある場合、返す順序は未規定です。閉路がある場合は `std::nullopt` を返します。頂点数が 0 の場合は空のベクタを返します。

**制約**

- `EdgeType` は `gwen::edge` を満たすこと。
- `g` は構築済みの有向グラフであること。自己ループと並行辺を含んでもよい。

**計算量**

- 頂点数を $V$、辺数を $E$ として、時間 $O(V + E)$、補助領域 $O(V)$。
