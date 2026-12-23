---
layout: default
title: gwen Library Documentation
---

# gwen C++ Library

[![chaby](https://img.shields.io/endpoint?url=https%3A%2F%2Fatcoder-badges.now.sh%2Fapi%2Fatcoder%2Fjson%2Fchaby)](https://atcoder.jp/users/chaby)
[![chaby9](https://img.shields.io/endpoint?url=https%3A%2F%2Fatcoder-badges.now.sh%2Fapi%2Fcodeforces%2Fjson%2Fchaby9)](https://codeforces.com/profile/chaby9)

Chaby(https://x.com/chbdi)の競技プログラミング用 C++23 ライブラリのドキュメントサイトです。

## ドキュメント一覧

### 統合テンプレート
- [統合テンプレート (template.hpp)](include/gwen/template.hpp)

### 基本機能 (Core)
- [マクロ (macro.hpp)](include/gwen/core/macro.hpp)
- [定数 (constants.hpp)](include/gwen/core/constants.hpp)
- [グリッド探索 (grid.hpp)](include/gwen/core/grid.hpp)
- [ユーティリティ (utils.hpp)](include/gwen/core/utils.hpp)
- [ビット操作 (bit.hpp)](include/gwen/core/bit.hpp)
- [型エイリアス (types.hpp)](include/gwen/types.hpp)
- [エラー出力マクロ(dump.hpp)](include/gwen/dump.hpp)
- [時間計測・制限時間管理 (timer.hpp)](include/gwen/utils/timer.hpp)
- [XorShift乱数 (xorshift.hpp)](include/gwen/utils/xorshift.hpp)
- [座標圧縮 (compress.hpp)](include/gwen/utils/compress.hpp)
- [ノードプール (node_pool.hpp)](include/gwen/utils/node_pool.hpp)

### 数学 (Math)
- [ビット集合のゼータ変換・メビウス変換 (subset_transform.hpp)](include/gwen/math/subset_transform.hpp)
- [素数・素因数分解・約数・メビウス関数 (prime.hpp)](include/gwen/math/prime.hpp)
- [順列・組合せ (combination.hpp)](include/gwen/math/combination.hpp)
- [任意 mod 二項係数 (arbitrary_mod_binomial.hpp)](include/gwen/math/arbitrary_mod_binomial.hpp)
- [行列 (matrix.hpp)](include/gwen/math/matrix.hpp)
- [形式的冪級数 (formal_power_series.hpp)](include/gwen/math/formal_power_series.hpp)
- [998244353用内部NTT (internal/ntt998.hpp)](include/gwen/math/internal/ntt998.hpp)
- [XOR基底 (xor_basis.hpp)](include/gwen/math/xor_basis.hpp)
- [整数演算 (integer.hpp)](include/gwen/math/integer.hpp)
- [Stern-Brocot 木 (stern_brocot_tree.hpp)](include/gwen/math/stern_brocot_tree.hpp)
- [基本数学 (basic.hpp)](include/gwen/math/basic.hpp)

### 剰余演算 (Mod)
- [モジュラ演算基盤 (mod.hpp)](include/gwen/mod/mod.hpp)
- [ModInt (modint.hpp)](include/gwen/mod/modint.hpp)
- [ModInt61 (mod61.hpp)](include/gwen/mod/mod61.hpp)

### 開発資料
- [開発手順](doc/DEVELOPMENT.md)
- [作業フロー](doc/WORKFLOW.md)
- [コーディング規約](doc/RULES.md)
- [Verify運用](doc/COMPETITIVE_VERIFIER.md)
- [dump実装規約](doc/DUMP_RULES.md)

### 入出力 (IO)
- [std::vector入出力 (vector.hpp)](include/gwen/io/vector.hpp)
- [Yes/No 出力 (yesno.hpp)](include/gwen/io/yesno.hpp)

### アルゴリズム (Algo)
- [インデックスソート (idxsort.hpp)](include/gwen/algo/idxsort.hpp)
- [ランレングス圧縮 (runlength.hpp)](include/gwen/algo/runlength.hpp)
- [カウンティングソート (counting_sort.hpp)](include/gwen/algo/counting_sort.hpp)
- [最長増加部分列 (lis.hpp)](include/gwen/algo/lis.hpp)
- [過半数要素 (majority_vote.hpp)](include/gwen/algo/majority_vote.hpp)
- [Manacher (manacher.hpp)](include/gwen/algo/manacher.hpp)

### ハッシュ (Hash)
- [ローリングハッシュ (rolling_hash.hpp)](include/gwen/hash/rolling_hash.hpp)

### 代数構造 (Algebra)
- [モノイド (monoid.hpp)](include/gwen/alge/monoid.hpp)
- [アーベル群 (abel.hpp)](include/gwen/alge/abel.hpp)
- [半環 (semiring.hpp)](include/gwen/alge/semiring.hpp)
- [環 (ring.hpp)](include/gwen/alge/ring.hpp)
- [体 (field.hpp)](include/gwen/alge/field.hpp)
- [作用付きモノイド (acted_monoid.hpp)](include/gwen/alge/acted_monoid.hpp)
- [区間アフィン変換・区間和モノイド (range_affine_range_sum_monoid.hpp)](include/gwen/alge/range_affine_range_sum_monoid.hpp)
- [区間加算・区間和モノイド (range_add_range_sum_monoid.hpp)](include/gwen/alge/range_add_range_sum_monoid.hpp)
- [区間加算・区間最小値モノイド (range_add_range_min_monoid.hpp)](include/gwen/alge/range_add_range_min_monoid.hpp)
- [区間加算・区間最大値モノイド (range_add_range_max_monoid.hpp)](include/gwen/alge/range_add_range_max_monoid.hpp)

### 平衡二分探索木 (BBST)
- [ImplicitTreap (implicit_treap.hpp)](include/gwen/bbst/implicit_treap.hpp)
- [ProdImplicitTreap (prod_implicit_treap.hpp)](include/gwen/bbst/prod_implicit_treap.hpp)
- [LazyImplicitTreap (lazy_implicit_treap.hpp)](include/gwen/bbst/lazy_implicit_treap.hpp)
- [SortedTreap (sorted_treap.hpp)](include/gwen/bbst/sorted_treap.hpp)
- [ProdSortedTreap (prod_sorted_treap.hpp)](include/gwen/bbst/prod_sorted_treap.hpp)
- [LazySortedTreap (lazy_sorted_treap.hpp)](include/gwen/bbst/lazy_sorted_treap.hpp)

### データ構造 (Data Structures)
- [累積和 (prefix_sum.hpp)](include/gwen/ds/prefix_sum.hpp)
- [Fenwick Tree (fenwick_tree.hpp)](include/gwen/ds/fenwick_tree.hpp)
- [Segment Tree (segment_tree.hpp)](include/gwen/ds/segment_tree.hpp)
- [Sparse Table (sparse_table.hpp)](include/gwen/ds/sparse_table.hpp)
- [Disjoint Sparse Table (disjoint_sparse_table.hpp)](include/gwen/ds/disjoint_sparse_table.hpp)
- [Lazy Segment Tree (lazy_segment_tree.hpp)](include/gwen/ds/lazy_segment_tree.hpp)
- [Dynamic Segment Tree (dynamic_segment_tree.hpp)](include/gwen/ds/dynamic_segment_tree.hpp)
- [Lazy Dynamic Segment Tree (lazy_dynamic_segment_tree.hpp)](include/gwen/ds/lazy_dynamic_segment_tree.hpp)
- [Wavelet Matrix (wavelet_matrix.hpp)](include/gwen/ds/wavelet_matrix.hpp)
- [Bit Vector (bit_vector.hpp)](include/gwen/ds/bit_vector.hpp)
- [Trie木 (trie.hpp)](include/gwen/ds/trie.hpp)
- [FastSet (fast_set.hpp)](include/gwen/ds/fast_set.hpp)
- [区間集合 (interval_set.hpp)](include/gwen/ds/interval_set.hpp)
- [Deque (deque.hpp)](include/gwen/ds/deque.hpp)
- [TransformableMatrix (transformable_matrix.hpp)](include/gwen/ds/transformable_matrix.hpp)

### グラフ (Graph)
- [オフライン動的連結性 (offline_dynamic_connectivity.hpp)](include/gwen/graph/offline_dynamic_connectivity.hpp)
- [最大流 (max_flow.hpp)](include/gwen/graph/max_flow.hpp)
- [燃やす埋める・纏める (project_selection.hpp)](include/gwen/graph/project_selection.hpp)
- [グラフ基盤 (graph.hpp)](include/gwen/graph/graph.hpp)
- [CSR形式 (csr.hpp)](include/gwen/graph/csr.hpp)
- [エッジ (edge.hpp)](include/gwen/graph/edge.hpp)
- [単一始点最短経路 (dijkstra.hpp)](include/gwen/graph/dijkstra.hpp)
- [負辺付き単一始点最短経路 (bellman_ford.hpp)](include/gwen/graph/bellman_ford.hpp)
- [全点対最短経路 (report_and_run.hpp)](include/gwen/graph/report_and_run.hpp)
- [Lowlink・関節点・橋・頂点二重連結成分 (lowlink.hpp)](include/gwen/graph/lowlink.hpp)
- [強連結成分と縮約 (scc.hpp)](include/gwen/graph/scc.hpp)
- [トポロジカルソート (topological_sort.hpp)](include/gwen/graph/topological_sort.hpp)
- [HL分解 (hld.hpp)](include/gwen/graph/hld.hpp)
- [全方位木 DP (rerooting.hpp)](include/gwen/graph/rerooting.hpp)
- [重み付きUnion-Find (weighted_dsu.hpp)](include/gwen/graph/weighted_dsu.hpp)
- [森のLCA・ダブリング (forest.hpp)](include/gwen/graph/forest.hpp)
- [木のLCA・ダブリング (tree_lca.hpp)](include/gwen/graph/tree_lca.hpp)
- [木の直径・中心 (tree_diameter.hpp)](include/gwen/graph/tree_diameter.hpp)

### クエリ (Query)
- [Range Add Update Sum (range_add_update_sum.hpp)](include/gwen/query/range_add_update_sum.hpp)
- [Range Add Range Sum (range_add_range_sum.hpp)](include/gwen/query/range_add_range_sum.hpp)
- [Range Add Range Min (range_add_range_min.hpp)](include/gwen/query/range_add_range_min.hpp)
- [Range Add Range Max (range_add_range_max.hpp)](include/gwen/query/range_add_range_max.hpp)
- [Range Min (range_min.hpp)](include/gwen/query/range_min.hpp)
- [Range Max (range_max.hpp)](include/gwen/query/range_max.hpp)
- [Mo's Algorithm (mo.hpp)](include/gwen/query/mo.hpp)
- [SWAG (swag.hpp)](include/gwen/query/swag.hpp)

### 幾何 (Geometry)
- [幾何モジュール (Point) (point.hpp)](include/gwen/geo/point.hpp)
- [直線 (line.hpp)](include/gwen/geo/line.hpp)
- [線分 (segment.hpp)](include/gwen/geo/segment.hpp)
- [円と円の交点 (circle.hpp)](include/gwen/geo/circle.hpp)
- [凸包 (convex_polygon.hpp)](include/gwen/geo/convex_polygon.hpp)

### オートマトン (Automaton)
- [オートマトン (automaton.hpp)](include/gwen/automaton/automaton.hpp)
- [オートマトンファクトリ (factory.hpp)](include/gwen/automaton/factory.hpp)
- [Aho-Corasick (aho_corasick.hpp)](include/gwen/automaton/aho_corasick.hpp)
- [桁dp (digit_dp.hpp)](include/gwen/automaton/digit_dp.hpp)
- [重み付きオートマトン (weighted_automaton.hpp)](include/gwen/automaton/weighted_automaton.hpp)
- [重み付きオートマトンファクトリ (weighted_automaton_factory.hpp)](include/gwen/automaton/weighted_automaton_factory.hpp)
- [重み付き桁DP (weighted_digit_dp.hpp)](include/gwen/automaton/weighted_digit_dp.hpp)

### 開発用資料
- [リポジトリ全体README(README.md)](README.md)
- [作業手順 (WORKFLOW.md)](doc/WORKFLOW.md)
- [開発手順書 (DEVELOPMENT.md)](doc/DEVELOPMENT.md)
- [CI/CDとドキュメントの仕組み (COMPETITIVE_VERIFIER.md)](doc/COMPETITIVE_VERIFIER.md)
- [コーディング規則およびドキュメント作成規則(RULES.md)](doc/RULES.md)
- [testlib.hの使用方法(test/third_party/README.md)](test/third_party/README.md)
- [テスト用ユーティリティの使用方法(test/utils/README.md)](test/utils/README.md)
- [スクリプト使用方法(scripts/README.md)](scripts/README.md)
- [モジュールへのdump適用ルール(DUMP_RULES.md)](doc/DUMP_RULES.md)

---
*GitHubリポジトリ: [chabudaisanta/gwen](https://github.com/chabudaisanta/gwen)*
