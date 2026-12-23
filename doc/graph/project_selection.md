---
title: 燃やす埋める・纏める (project_selection.hpp)
documentation_of: //include/gwen/graph/project_selection.hpp
---

# 燃やす埋める・纏める

各変数の値を `0` または `1` に決め、費用の合計を最小化します。選択肢に応じた単項費用、二変数の費用、グループ単位の損失と報酬、選択の強制を組み合わせられます。最小カットの始点側を `1` として割り当てを復元します。

[燃やす埋める纏める](https://kanpurin.hatenablog.com/entry/moyasu-umeru)

## **ProjectSelection**

```cpp
ProjectSelection<Cost, MaxFlow = Dinic<Cost>> problem(i32 n);
```

添字が `0` から `n - 1` の二値変数で問題を作ります。バックエンドには `PushRelabel<Cost>` も指定できます。

**制約**

- `n >= 0`
- `Cost` は cv 修飾のない符号付き整数型
- 構築するグラフの頂点数、辺数、各頂点の残余グラフでの出次数は `i32` に収まる

**計算量**

- $O(1)$

## **add_unary_cost**

```cpp
void problem.add_unary_cost(i32 i, Cost cost_zero, Cost cost_one);
```

変数 `i` の値に応じて費用を加えます。負の費用は報酬として使えます。同じ変数への複数回の追加は加算されます。

**制約**

- `0 <= i < n`
- 二つの費用の差の絶対値と、定数項の更新結果は `Cost` に収まる

**計算量**

- 償却 $O(1)$

## **add_pairwise_cost**

```cpp
void problem.add_pairwise_cost(i32 i, i32 j, const std::array<std::array<Cost, 2>, 2>& cost);
```

変数 `i` が `x`、`j` が `y` のとき `cost[x][y]` を加えます。`i == j` のときは対角成分が単項費用になります。

**制約**

- `0 <= i, j < n`
- `i != j` なら `cost[0][0] + cost[1][1] <= cost[0][1] + cost[1][0]`
- $a,b,c,d$ を `cost[0][0]`、`cost[0][1]`、`cost[1][0]`、`cost[1][1]` とする。各絶対値 $|d-b|$、$|b-a|$、および差 $c-a$ と容量 $(c-a)-(d-b)$、定数項の各更新結果は `Cost` に収まる

**計算量**

- 償却 $O(1)$

## **add_any_penalty**

```cpp
void problem.add_any_penalty(std::span<const i32> group, bool value, Cost penalty);
```

`group` に `value` を取る変数が一つでもあれば `penalty` を加えます。空グループの費用は `0` です。

**制約**

- `group` の各添字は `0` 以上 `n` 未満
- `penalty >= 0`

**計算量**

- 償却 $O(1+|group|)$

## **add_all_reward**

```cpp
void problem.add_all_reward(std::span<const i32> group, bool value, Cost reward);
```

`group` の全変数が `value` なら `reward` を費用から引きます。空グループの報酬は常に得られます。

**制約**

- `group` の各添字は `0` 以上 `n` 未満
- `reward >= 0`
- 定数項の更新結果は `Cost` に収まる

**計算量**

- 償却 $O(1+|group|)$

## **add_implication**

```cpp
void problem.add_implication(i32 from, i32 to);
```

`from` が `1` なら `to` も `1` にする制約を追加します。

**制約**

- `0 <= from, to < n`

**計算量**

- 償却 $O(1)$

## **fix**

```cpp
void problem.fix(i32 i, bool value);
```

変数 `i` を `value` に固定します。

**制約**

- `0 <= i < n`

**計算量**

- 償却 $O(1)$

## **solve**

```cpp
std::optional<Result> problem.solve() const;
```

`Result::cost` は最小費用、`Result::values[i]` は変数 `i` の最適な値です。条件を満たす割り当てが存在しない場合は `std::nullopt` を返します。呼び出すたびに現在の費用と制約からグラフを構築します。

**制約**

- 費用を表す辺の容量合計と、定数項に最小カットの容量を加えた最終結果は `Cost` に収まる
- 強制辺を作る場合は、費用を表す辺の容量合計に `1` を足した値も `Cost` に収まる

**計算量**

- グラフの構築、強制条件の矛盾の判定、割り当ての復元に $O(V+E)$ 時間
- 最大流の計算時間はバックエンドに従う。$V$ と $E$ は補助頂点と補助辺を含む
- 空間 $O(V+E)$

## 使用例

```cpp
#include <array>

#include "gwen/graph/project_selection.hpp"

gwen::ProjectSelection<gwen::i64> problem(2);
problem.add_unary_cost(0, 0, 3);
problem.add_unary_cost(1, 0, 2);
const std::array<gwen::i32, 2> group{0, 1};
problem.add_all_reward(group, true, 8);
const auto result = problem.solve();
// result->cost == -3、result->values == {true, true}
```
