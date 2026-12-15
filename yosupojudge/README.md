# Library Checker 解答集

[公式問題一覧](https://v3.api.judge.yosupo.jp/problems) の 256 問を収録しています。
匿名で 256 問に各 1 回提出し、**256 問で AC** を確認しました。AC になった提出のテストは合計 6,142 ケースです。
手元では全 256 問の公式サンプルを含む 3,366 ケースを検証しました。このうち 121 問は公式の全ケースを手元でも実行しています。

## 使い方

ファイル名は問題 URL の末尾にある ID に `.cpp` を付けたものです。どのファイルも単体でコンパイルできます。冒頭のコメントでアルゴリズムと使い方を確認でき、末尾付近の `main` が呼び出し例になっています。

```sh
g++ -std=c++17 -O2 convolution_mod.cpp -o /tmp/yosupo-convolution
printf '3 2\n1 2 3\n4 5\n' | /tmp/yosupo-convolution
```

この例の出力は `4 13 22 15` です。GCC の拡張機能を使う実装があります。大きな木やグラフで深い再帰を使う場合は、実行環境のスタック上限に注意してください。

## 検証記録

問題名は問題文、ファイル名はソース、判定は匿名提出の詳細にリンクしています。提出後に取得したソースの SHA-256 と提出時のハッシュを照合しています。

- [問題 ID と分野](verification/problems.json)
- [ローカル検証の記録](verification/local.json)
- [提出 ID、判定、実行時間、メモリ使用量、SHA-256](verification/online.json)
- [検証に使用した公式テストとチェッカー](https://github.com/yosupo06/library-checker-problems/tree/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3)

`verification/check.py` は公式問題リポジトリのパスと問題 ID を指定して実行します。問題 ID を省略すると全問が対象です。`--full` で生成ケースも含め、`--force` でキャッシュを無視できます。Python 3.12 と公式問題リポジトリの依存パッケージを使用します。

```sh
python3.12 verification/check.py /path/to/library-checker-problems convolution_mod --force
python3.12 verification/report.py --check
```

`verification/submit.py` は引数なしでは判定待ちの結果だけを更新します。提出記録のある問題は再送しません。通信エラーで提出の成否が不明な場合も記録を残します。

## 実装の出典

katu2ou の既存実装を利用したファイルには、元のライブラリ名を記しています。外部の実装を移植したファイルには、冒頭の「移植元」に参照先とライセンスを示しています。

- [suisen-cp/cp-library-cpp](https://github.com/suisen-cp/cp-library-cpp) と [AtCoder Library](https://github.com/atcoder/ac-library) は CC0-1.0 です。
- [hitonanode/cplib-cpp](https://github.com/hitonanode/cplib-cpp) は MIT License です。
- [Library Checker の公開実装](https://github.com/yosupo06/library-checker-problems/tree/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3) は Apache License 2.0 です。

† の 6 問は AC 後に冒頭の数式コメントの表記を直しました。[修正記録](verification/comment_edits.json) から提出時の表記を復元し、実装が提出時と一致することを確認しています。

## サンプル（3 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [A + B](https://judge.yosupo.jp/problem/aplusb) | [`aplusb.cpp`](aplusb.cpp) | [AC](https://judge.yosupo.jp/submission/424579) |
| [Many A + B](https://judge.yosupo.jp/problem/many_aplusb) | [`many_aplusb.cpp`](many_aplusb.cpp) | [AC](https://judge.yosupo.jp/submission/424589) |
| [Many A + B (128 bit)](https://judge.yosupo.jp/problem/many_aplusb_128bit) | [`many_aplusb_128bit.cpp`](many_aplusb_128bit.cpp) | [AC](https://judge.yosupo.jp/submission/424590) |

## データ構造（47 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Area of Union of Rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) | [`area_of_union_of_rectangles.cpp`](area_of_union_of_rectangles.cpp) | [AC](https://judge.yosupo.jp/submission/424716) |
| [Associative Array](https://judge.yosupo.jp/problem/associative_array) | [`associative_array.cpp`](associative_array.cpp) | [AC](https://judge.yosupo.jp/submission/424580) |
| [Deque](https://judge.yosupo.jp/problem/deque) | [`deque.cpp`](deque.cpp) | [AC](https://judge.yosupo.jp/submission/424586) |
| [Deque Operate All Composite](https://judge.yosupo.jp/problem/deque_operate_all_composite) | [`deque_operate_all_composite.cpp`](deque_operate_all_composite.cpp) | [AC](https://judge.yosupo.jp/submission/424627) |
| [Double-Ended Priority Queue](https://judge.yosupo.jp/problem/double_ended_priority_queue) | [`double_ended_priority_queue.cpp`](double_ended_priority_queue.cpp) | [AC](https://judge.yosupo.jp/submission/424587) |
| [Dynamic Point Rectangle Affine Rectangle Sum](https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum) | [`dynamic_point_set_rectangle_affine_rectangle_sum.cpp`](dynamic_point_set_rectangle_affine_rectangle_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424822) |
| [Dynamic Sequence Range Affine Range Sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) | [`dynamic_sequence_range_affine_range_sum.cpp`](dynamic_sequence_range_affine_range_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424801) |
| [Line Add Get Min](https://judge.yosupo.jp/problem/line_add_get_min) | [`line_add_get_min.cpp`](line_add_get_min.cpp) | [AC](https://judge.yosupo.jp/submission/424766) |
| [Majority Voting](https://judge.yosupo.jp/problem/majority_voting) | [`majority_voting.cpp`](majority_voting.cpp) | [AC](https://judge.yosupo.jp/submission/424705) |
| [Ordered Set](https://judge.yosupo.jp/problem/ordered_set) | [`ordered_set.cpp`](ordered_set.cpp) | [AC](https://judge.yosupo.jp/submission/424594) |
| [Persistent Queue](https://judge.yosupo.jp/problem/persistent_queue) | [`persistent_queue.cpp`](persistent_queue.cpp) | [AC](https://judge.yosupo.jp/submission/424774) |
| [Persistent Range Affine Range Sum](https://judge.yosupo.jp/problem/persistent_range_affine_range_sum) | [`persistent_range_affine_range_sum.cpp`](persistent_range_affine_range_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424737) |
| [Persistent Unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) | [`persistent_unionfind.cpp`](persistent_unionfind.cpp) | [AC](https://judge.yosupo.jp/submission/424775) |
| [Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) | [`point_add_range_sum.cpp`](point_add_range_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424595) |
| [Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) | [`point_add_rectangle_sum.cpp`](point_add_rectangle_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424786) |
| [Point Set Range Composite](https://judge.yosupo.jp/problem/point_set_range_composite) | [`point_set_range_composite.cpp`](point_set_range_composite.cpp) | [AC](https://judge.yosupo.jp/submission/424630) |
| [Point Set Range Composite (Large Array)](https://judge.yosupo.jp/problem/point_set_range_composite_large_array) | [`point_set_range_composite_large_array.cpp`](point_set_range_composite_large_array.cpp) | [AC](https://judge.yosupo.jp/submission/424631) |
| [Point Set Range Frequency](https://judge.yosupo.jp/problem/point_set_range_frequency) | [`point_set_range_frequency.cpp`](point_set_range_frequency.cpp) | [AC](https://judge.yosupo.jp/submission/424721) |
| [Point Set Range Sort Range Composite](https://judge.yosupo.jp/problem/point_set_range_sort_range_composite) | [`point_set_range_sort_range_composite.cpp`](point_set_range_sort_range_composite.cpp) | [AC](https://judge.yosupo.jp/submission/424789) |
| [Predecessor Problem](https://judge.yosupo.jp/problem/predecessor_problem) | [`predecessor_problem.cpp`](predecessor_problem.cpp) | [AC](https://judge.yosupo.jp/submission/424632) |
| [Queue Operate All Composite](https://judge.yosupo.jp/problem/queue_operate_all_composite) | [`queue_operate_all_composite.cpp`](queue_operate_all_composite.cpp) | [AC](https://judge.yosupo.jp/submission/424633) |
| [Range Add Range Min](https://judge.yosupo.jp/problem/range_add_range_min) | [`range_add_range_min.cpp`](range_add_range_min.cpp) | [AC](https://judge.yosupo.jp/submission/424634) |
| [Range Affine Point Get](https://judge.yosupo.jp/problem/range_affine_point_get) | [`range_affine_point_get.cpp`](range_affine_point_get.cpp) | [AC](https://judge.yosupo.jp/submission/424635) |
| [Range Affine Range Sum](https://judge.yosupo.jp/problem/range_affine_range_sum) | [`range_affine_range_sum.cpp`](range_affine_range_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424636) |
| [Range Affine Range Sum (Large Array)](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array) | [`range_affine_range_sum_large_array.cpp`](range_affine_range_sum_large_array.cpp) | [AC](https://judge.yosupo.jp/submission/424637) |
| [Range Chmin Chmax Add Range Sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) | [`range_chmin_chmax_add_range_sum.cpp`](range_chmin_chmax_add_range_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424596) |
| [Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) | [`range_kth_smallest.cpp`](range_kth_smallest.cpp) | [AC](https://judge.yosupo.jp/submission/424597) |
| [Range Linear Add Range Min](https://judge.yosupo.jp/problem/range_linear_add_range_min) | [`range_linear_add_range_min.cpp`](range_linear_add_range_min.cpp) | [AC](https://judge.yosupo.jp/submission/424749) |
| [Range Parallel Unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind) | [`range_parallel_unionfind.cpp`](range_parallel_unionfind.cpp) | [AC](https://judge.yosupo.jp/submission/424638) |
| [Range Reverse Range Sum](https://judge.yosupo.jp/problem/range_reverse_range_sum) | [`range_reverse_range_sum.cpp`](range_reverse_range_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424787) |
| [Range Set Range Composite](https://judge.yosupo.jp/problem/range_set_range_composite) | [`range_set_range_composite.cpp`](range_set_range_composite.cpp) | [AC](https://judge.yosupo.jp/submission/424788) |
| [Rectangle Add Point Get](https://judge.yosupo.jp/problem/rectangle_add_point_get) | [`rectangle_add_point_get.cpp`](rectangle_add_point_get.cpp) | [AC](https://judge.yosupo.jp/submission/424800) |
| [Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) | [`rectangle_sum.cpp`](rectangle_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424812) |
| [Segment Add Get Min](https://judge.yosupo.jp/problem/segment_add_get_min) | [`segment_add_get_min.cpp`](segment_add_get_min.cpp) | [AC](https://judge.yosupo.jp/submission/424802) |
| [Set Xor-Min](https://judge.yosupo.jp/problem/set_xor_min) | [`set_xor_min.cpp`](set_xor_min.cpp) | [AC](https://judge.yosupo.jp/submission/424600) |
| [Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) | [`static_range_count_distinct.cpp`](static_range_count_distinct.cpp) | [AC](https://judge.yosupo.jp/submission/424639) |
| [Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) | [`static_range_frequency.cpp`](static_range_frequency.cpp) | [AC](https://judge.yosupo.jp/submission/424601) |
| [Static Range Inversions Query](https://judge.yosupo.jp/problem/static_range_inversions_query) | [`static_range_inversions_query.cpp`](static_range_inversions_query.cpp) | [AC](https://judge.yosupo.jp/submission/424799) |
| [Static Range LIS Query](https://judge.yosupo.jp/problem/static_range_lis_query) | [`static_range_lis_query.cpp`](static_range_lis_query.cpp) | [AC](https://judge.yosupo.jp/submission/424750) |
| [Static Range Mode Query](https://judge.yosupo.jp/problem/static_range_mode_query) | [`static_range_mode_query.cpp`](static_range_mode_query.cpp) | [AC](https://judge.yosupo.jp/submission/424815) |
| [Static Range Sum](https://judge.yosupo.jp/problem/static_range_sum) | [`static_range_sum.cpp`](static_range_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424602) |
| [Static Range Sum with Upper Bound](https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound) | [`static_range_sum_with_upper_bound.cpp`](static_range_sum_with_upper_bound.cpp) | [AC](https://judge.yosupo.jp/submission/424640) |
| [Static Rectangle Add Rectangle Sum](https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum) | [`static_rectangle_add_rectangle_sum.cpp`](static_rectangle_add_rectangle_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424816) |
| [Static RMQ](https://judge.yosupo.jp/problem/staticrmq) | [`staticrmq.cpp`](staticrmq.cpp) | [AC](https://judge.yosupo.jp/submission/424603) |
| [Unionfind](https://judge.yosupo.jp/problem/unionfind) | [`unionfind.cpp`](unionfind.cpp) | [AC](https://judge.yosupo.jp/submission/424608) |
| [Unionfind with Potential](https://judge.yosupo.jp/problem/unionfind_with_potential) | [`unionfind_with_potential.cpp`](unionfind_with_potential.cpp) | [AC](https://judge.yosupo.jp/submission/424609) |
| [Unionfind with Potential (Non-Commutative Group)](https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group) | [`unionfind_with_potential_non_commutative_group.cpp`](unionfind_with_potential_non_commutative_group.cpp) | [AC](https://judge.yosupo.jp/submission/424718) |

## グラフ（39 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Assignment Problem](https://judge.yosupo.jp/problem/assignment) | [`assignment.cpp`](assignment.cpp) | [AC](https://judge.yosupo.jp/submission/424719) |
| [Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components) | [`biconnected_components.cpp`](biconnected_components.cpp) | [AC](https://judge.yosupo.jp/submission/424715) |
| [Edge Coloring of Bipartite Graph](https://judge.yosupo.jp/problem/bipartite_edge_coloring) | [`bipartite_edge_coloring.cpp`](bipartite_edge_coloring.cpp) | [AC](https://judge.yosupo.jp/submission/424818) |
| [Maximum Independent Set in a Bipartite Graph](https://judge.yosupo.jp/problem/bipartite_independent_set) | [`bipartite_independent_set.cpp`](bipartite_independent_set.cpp) | [AC](https://judge.yosupo.jp/submission/424581) |
| [Matching on Bipartite Graph](https://judge.yosupo.jp/problem/bipartitematching) | [`bipartitematching.cpp`](bipartitematching.cpp) | [AC](https://judge.yosupo.jp/submission/424582) |
| [Chordal Graph Recognition](https://judge.yosupo.jp/problem/chordal_graph_recognition) | [`chordal_graph_recognition.cpp`](chordal_graph_recognition.cpp) | [AC](https://judge.yosupo.jp/submission/424736) |
| [Chromatic Number](https://judge.yosupo.jp/problem/chromatic_number) | [`chromatic_number.cpp`](chromatic_number.cpp) | [AC](https://judge.yosupo.jp/submission/424585) |
| [Chromatic Polynomial](https://judge.yosupo.jp/problem/chromatic_polynomial) | [`chromatic_polynomial.cpp`](chromatic_polynomial.cpp) | [AC](https://judge.yosupo.jp/submission/424760) |
| [Connected Components of Complement Graph](https://judge.yosupo.jp/problem/connected_components_of_complement_graph) | [`connected_components_of_complement_graph.cpp`](connected_components_of_complement_graph.cpp) | [AC](https://judge.yosupo.jp/submission/424642) |
| [Counting $C _ 4$'s](https://judge.yosupo.jp/problem/counting_c4) | [`counting_c4.cpp`](counting_c4.cpp) | [AC](https://judge.yosupo.jp/submission/424720) |
| [Counting Eulerian Circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits) | [`counting_eulerian_circuits.cpp`](counting_eulerian_circuits.cpp) | [AC](https://judge.yosupo.jp/submission/424643) |
| [Counting Spanning Trees (Directed)](https://judge.yosupo.jp/problem/counting_spanning_tree_directed) | [`counting_spanning_tree_directed.cpp`](counting_spanning_tree_directed.cpp) | [AC](https://judge.yosupo.jp/submission/424644) |
| [Counting Spanning Trees (Undirected)](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected) | [`counting_spanning_tree_undirected.cpp`](counting_spanning_tree_undirected.cpp) | [AC](https://judge.yosupo.jp/submission/424658) |
| [Cycle Detection (Directed)](https://judge.yosupo.jp/problem/cycle_detection) | [`cycle_detection.cpp`](cycle_detection.cpp) | [AC](https://judge.yosupo.jp/submission/424626) |
| [Cycle Detection (Undirected)](https://judge.yosupo.jp/problem/cycle_detection_undirected) | [`cycle_detection_undirected.cpp`](cycle_detection_undirected.cpp) | [AC](https://judge.yosupo.jp/submission/424645) |
| [Directed MST](https://judge.yosupo.jp/problem/directedmst) | [`directedmst.cpp`](directedmst.cpp) | [AC](https://judge.yosupo.jp/submission/424740) |
| [Dominator Tree](https://judge.yosupo.jp/problem/dominatortree) | [`dominatortree.cpp`](dominatortree.cpp) | [AC](https://judge.yosupo.jp/submission/424741) |
| [Dynamic Graph Vertex Add Component Sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum) | [`dynamic_graph_vertex_add_component_sum.cpp`](dynamic_graph_vertex_add_component_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424777) |
| [Enumerate Cliques](https://judge.yosupo.jp/problem/enumerate_cliques) | [`enumerate_cliques.cpp`](enumerate_cliques.cpp) | [AC](https://judge.yosupo.jp/submission/424817) |
| [Enumerate Triangles](https://judge.yosupo.jp/problem/enumerate_triangles) | [`enumerate_triangles.cpp`](enumerate_triangles.cpp) | [AC](https://judge.yosupo.jp/submission/424819) |
| [Eulerian Trail (Directed)](https://judge.yosupo.jp/problem/eulerian_trail_directed) | [`eulerian_trail_directed.cpp`](eulerian_trail_directed.cpp) | [AC](https://judge.yosupo.jp/submission/424553) |
| [Eulerian Trail (Undirected)](https://judge.yosupo.jp/problem/eulerian_trail_undirected) | [`eulerian_trail_undirected.cpp`](eulerian_trail_undirected.cpp) | [AC](https://judge.yosupo.jp/submission/424554) |
| [Matching on General Graph](https://judge.yosupo.jp/problem/general_matching) | [`general_matching.cpp`](general_matching.cpp) | [AC](https://judge.yosupo.jp/submission/424558) |
| [General Weighted Matching](https://judge.yosupo.jp/problem/general_weighted_matching) | [`general_weighted_matching.cpp`](general_weighted_matching.cpp) | [AC](https://judge.yosupo.jp/submission/424559) |
| [Global Minimum Cut of Dynamic Star Augmented Graph](https://judge.yosupo.jp/problem/global_minimum_cut_of_dynamic_star_augmented_graph) | [`global_minimum_cut_of_dynamic_star_augmented_graph.cpp`](global_minimum_cut_of_dynamic_star_augmented_graph.cpp) | [AC](https://judge.yosupo.jp/submission/424743) |
| [Incremental Minimum Spanning Forest](https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest) | [`incremental_minimum_spanning_forest.cpp`](incremental_minimum_spanning_forest.cpp) | [AC](https://judge.yosupo.jp/submission/424744) |
| [Strongly Connected Components (Incremental)](https://judge.yosupo.jp/problem/incremental_scc) | [`incremental_scc.cpp`](incremental_scc.cpp) | [AC](https://judge.yosupo.jp/submission/424734) |
| [K-Shortest Walk](https://judge.yosupo.jp/problem/k_shortest_walk) | [`k_shortest_walk.cpp`](k_shortest_walk.cpp) | [AC](https://judge.yosupo.jp/submission/424727) |
| [Maximum Independent Set](https://judge.yosupo.jp/problem/maximum_independent_set) | [`maximum_independent_set.cpp`](maximum_independent_set.cpp) | [AC](https://judge.yosupo.jp/submission/424591) |
| [Minimum Cost b-flow](https://judge.yosupo.jp/problem/min_cost_b_flow) | [`min_cost_b_flow.cpp`](min_cost_b_flow.cpp) | [AC](https://judge.yosupo.jp/submission/424728) |
| [Minimum Diameter Spanning Tree](https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree) | [`minimum_diameter_spanning_tree.cpp`](minimum_diameter_spanning_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424745) |
| [Minimum Spanning Tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) | [`minimum_spanning_tree.cpp`](minimum_spanning_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424592) |
| [Minimum Steiner Tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) | [`minimum_steiner_tree.cpp`](minimum_steiner_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424803) |
| [Strongly Connected Components](https://judge.yosupo.jp/problem/scc) | [`scc.cpp`](scc.cpp) | [AC](https://judge.yosupo.jp/submission/424599) |
| [Shortest Path](https://judge.yosupo.jp/problem/shortest_path) | [`shortest_path.cpp`](shortest_path.cpp) | [AC](https://judge.yosupo.jp/submission/424649) |
| [st-Numbering](https://judge.yosupo.jp/problem/st_numbering) | [`st_numbering.cpp`](st_numbering.cpp) | [AC](https://judge.yosupo.jp/submission/424735) |
| [Three-Edge-Connected Components](https://judge.yosupo.jp/problem/three_edge_connected_components) | [`three_edge_connected_components.cpp`](three_edge_connected_components.cpp) | [AC](https://judge.yosupo.jp/submission/424742) |
| [Tree Decomposition (Width 2)](https://judge.yosupo.jp/problem/tree_decomposition_width_2) | [`tree_decomposition_width_2.cpp`](tree_decomposition_width_2.cpp) | [AC](https://judge.yosupo.jp/submission/424776) |
| [Two-Edge-Connected Components](https://judge.yosupo.jp/problem/two_edge_connected_components) | [`two_edge_connected_components.cpp`](two_edge_connected_components.cpp) | [AC](https://judge.yosupo.jp/submission/424652) |

## 木（20 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Cartesian Tree](https://judge.yosupo.jp/problem/cartesian_tree) | [`cartesian_tree.cpp`](cartesian_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424583) |
| [Common Interval Decomposition Tree](https://judge.yosupo.jp/problem/common_interval_decomposition_tree) | [`common_interval_decomposition_tree.cpp`](common_interval_decomposition_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424765) |
| [Dynamic Tree Subtree Add Subtree Sum](https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum) | [`dynamic_tree_subtree_add_subtree_sum.cpp`](dynamic_tree_subtree_add_subtree_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424725) |
| [Dynamic Tree Vertex Add Path Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) | [`dynamic_tree_vertex_add_path_sum.cpp`](dynamic_tree_vertex_add_path_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424785) |
| [Dynamic Tree Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_subtree_sum) | [`dynamic_tree_vertex_add_subtree_sum.cpp`](dynamic_tree_vertex_add_subtree_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424724) |
| [Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) | [`dynamic_tree_vertex_set_path_composite.cpp`](dynamic_tree_vertex_set_path_composite.cpp) | [AC](https://judge.yosupo.jp/submission/424797) |
| [Frequency Table of Tree Distance](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance) | [`frequency_table_of_tree_distance.cpp`](frequency_table_of_tree_distance.cpp) | [AC](https://judge.yosupo.jp/submission/424796) |
| [Jump on Tree](https://judge.yosupo.jp/problem/jump_on_tree) | [`jump_on_tree.cpp`](jump_on_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424646) |
| [Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) | [`lca.cpp`](lca.cpp) | [AC](https://judge.yosupo.jp/submission/424647) |
| [Point Set Tree Path Composite Sum](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum) | [`point_set_tree_path_composite_sum.cpp`](point_set_tree_path_composite_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424752) |
| [Point Set Tree Path Composite Sum (Fixed Root)](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root) | [`point_set_tree_path_composite_sum_fixed_root.cpp`](point_set_tree_path_composite_sum_fixed_root.cpp) | [AC](https://judge.yosupo.jp/submission/424764) |
| [Rooted Tree Isomorphism Classification](https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification) | [`rooted_tree_isomorphism_classification.cpp`](rooted_tree_isomorphism_classification.cpp) | [AC](https://judge.yosupo.jp/submission/424648) |
| [Rooted Tree Topological Order with Minimum Inversions](https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions) | [`rooted_tree_topological_order_with_minimum_inversions.cpp`](rooted_tree_topological_order_with_minimum_inversions.cpp) | [AC](https://judge.yosupo.jp/submission/424598) |
| [Tree Diameter](https://judge.yosupo.jp/problem/tree_diameter) | [`tree_diameter.cpp`](tree_diameter.cpp) | [AC](https://judge.yosupo.jp/submission/424651) |
| [Tree Path Composite Sum](https://judge.yosupo.jp/problem/tree_path_composite_sum) | [`tree_path_composite_sum.cpp`](tree_path_composite_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424723) |
| [Vertex Add Path Sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) | [`vertex_add_path_sum.cpp`](vertex_add_path_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424654) |
| [Vertex Add Range Contour Sum on Tree](https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree) | [`vertex_add_range_contour_sum_on_tree.cpp`](vertex_add_range_contour_sum_on_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424759) |
| [Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) | [`vertex_add_subtree_sum.cpp`](vertex_add_subtree_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424656) |
| [Vertex Get Range Contour Add on Tree](https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree) | [`vertex_get_range_contour_add_on_tree.cpp`](vertex_get_range_contour_add_on_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424761) |
| [Vertex Set Path Composite](https://judge.yosupo.jp/problem/vertex_set_path_composite) | [`vertex_set_path_composite.cpp`](vertex_set_path_composite.cpp) | [AC](https://judge.yosupo.jp/submission/424798) |

## 文字列（12 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Aho Corasick](https://judge.yosupo.jp/problem/aho_corasick) | [`aho_corasick.cpp`](aho_corasick.cpp) | [AC](https://judge.yosupo.jp/submission/424706) |
| [Eertree](https://judge.yosupo.jp/problem/eertree) | [`eertree.cpp`](eertree.cpp) | [AC](https://judge.yosupo.jp/submission/424709) |
| [Enumerate Palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes) | [`enumerate_palindromes.cpp`](enumerate_palindromes.cpp) | [AC](https://judge.yosupo.jp/submission/424588) |
| [Longest Common Substring](https://judge.yosupo.jp/problem/longest_common_substring) | [`longest_common_substring.cpp`](longest_common_substring.cpp) | [AC](https://judge.yosupo.jp/submission/424722) † |
| [Lyndon Factorization](https://judge.yosupo.jp/problem/lyndon_factorization) | [`lyndon_factorization.cpp`](lyndon_factorization.cpp) | [AC](https://judge.yosupo.jp/submission/424768) |
| [Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) | [`number_of_substrings.cpp`](number_of_substrings.cpp) | [AC](https://judge.yosupo.jp/submission/424593) |
| [Palindromes in Deque](https://judge.yosupo.jp/problem/palindromes_in_deque) | [`palindromes_in_deque.cpp`](palindromes_in_deque.cpp) | [AC](https://judge.yosupo.jp/submission/424748) |
| [Prefix-Substring LCS](https://judge.yosupo.jp/problem/prefix_substring_lcs) | [`prefix_substring_lcs.cpp`](prefix_substring_lcs.cpp) | [AC](https://judge.yosupo.jp/submission/424707) † |
| [Run Enumerate](https://judge.yosupo.jp/problem/runenumerate) | [`runenumerate.cpp`](runenumerate.cpp) | [AC](https://judge.yosupo.jp/submission/424804) |
| [Suffix Array](https://judge.yosupo.jp/problem/suffixarray) | [`suffixarray.cpp`](suffixarray.cpp) | [AC](https://judge.yosupo.jp/submission/424604) |
| [Wildcard Pattern Matching](https://judge.yosupo.jp/problem/wildcard_pattern_matching) | [`wildcard_pattern_matching.cpp`](wildcard_pattern_matching.cpp) | [AC](https://judge.yosupo.jp/submission/424731) † |
| [Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm) | [`zalgorithm.cpp`](zalgorithm.cpp) | [AC](https://judge.yosupo.jp/submission/424610) |

## 幾何（10 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [All Furthest Neighbors of a Convex Polygon](https://judge.yosupo.jp/problem/all_furthest_neighbors) | [`all_furthest_neighbors.cpp`](all_furthest_neighbors.cpp) | [AC](https://judge.yosupo.jp/submission/424697) |
| [Closest Pair of Points](https://judge.yosupo.jp/problem/closest_pair) | [`closest_pair.cpp`](closest_pair.cpp) | [AC](https://judge.yosupo.jp/submission/424699) |
| [Convex Layers](https://judge.yosupo.jp/problem/convex_layers) | [`convex_layers.cpp`](convex_layers.cpp) | [AC](https://judge.yosupo.jp/submission/424820) |
| [Count Points in Triangles](https://judge.yosupo.jp/problem/count_points_in_triangle) | [`count_points_in_triangle.cpp`](count_points_in_triangle.cpp) | [AC](https://judge.yosupo.jp/submission/424704) |
| [Euclidean MST](https://judge.yosupo.jp/problem/euclidean_mst) | [`euclidean_mst.cpp`](euclidean_mst.cpp) | [AC](https://judge.yosupo.jp/submission/424747) |
| [Furthest Pair of Points](https://judge.yosupo.jp/problem/furthest_pair) | [`furthest_pair.cpp`](furthest_pair.cpp) | [AC](https://judge.yosupo.jp/submission/424701) |
| [Manhattan MST](https://judge.yosupo.jp/problem/manhattanmst) | [`manhattanmst.cpp`](manhattanmst.cpp) | [AC](https://judge.yosupo.jp/submission/424821) |
| [Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle) | [`minimum_enclosing_circle.cpp`](minimum_enclosing_circle.cpp) | [AC](https://judge.yosupo.jp/submission/424729) |
| [Sort Points by Argument](https://judge.yosupo.jp/problem/sort_points_by_argument) | [`sort_points_by_argument.cpp`](sort_points_by_argument.cpp) | [AC](https://judge.yosupo.jp/submission/424702) |
| [Static Convex Hull](https://judge.yosupo.jp/problem/static_convex_hull) | [`static_convex_hull.cpp`](static_convex_hull.cpp) | [AC](https://judge.yosupo.jp/submission/424703) |

## 整数論（26 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Bernoulli Number](https://judge.yosupo.jp/problem/bernoulli_number) | [`bernoulli_number.cpp`](bernoulli_number.cpp) | [AC](https://judge.yosupo.jp/submission/424542) |
| [Counting Primes](https://judge.yosupo.jp/problem/counting_primes) | [`counting_primes.cpp`](counting_primes.cpp) | [AC](https://judge.yosupo.jp/submission/424671) |
| [Counting Square-free Integers](https://judge.yosupo.jp/problem/counting_squarefrees) | [`counting_squarefrees.cpp`](counting_squarefrees.cpp) | [AC](https://judge.yosupo.jp/submission/424767) |
| [Dirichlet Convolution and Prefix Sums](https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums) | [`dirichlet_convolution_and_prefix_sums.cpp`](dirichlet_convolution_and_prefix_sums.cpp) | [AC](https://judge.yosupo.jp/submission/424823) |
| [Dirichlet Inverse and Prefix Sums](https://judge.yosupo.jp/problem/dirichlet_inverse_and_prefix_sums) | [`dirichlet_inverse_and_prefix_sums.cpp`](dirichlet_inverse_and_prefix_sums.cpp) | [AC](https://judge.yosupo.jp/submission/424753) |
| [Discrete Logarithm (Fixed Mod)](https://judge.yosupo.jp/problem/discrete_logarithm_fixed_mod) | [`discrete_logarithm_fixed_mod.cpp`](discrete_logarithm_fixed_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424746) |
| [Discrete Logarithm](https://judge.yosupo.jp/problem/discrete_logarithm_mod) | [`discrete_logarithm_mod.cpp`](discrete_logarithm_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424673) |
| [Enumerate Primes](https://judge.yosupo.jp/problem/enumerate_primes) | [`enumerate_primes.cpp`](enumerate_primes.cpp) | [AC](https://judge.yosupo.jp/submission/424674) |
| [Enumerate Quotients](https://judge.yosupo.jp/problem/enumerate_quotients) | [`enumerate_quotients.cpp`](enumerate_quotients.cpp) | [AC](https://judge.yosupo.jp/submission/424676) |
| [Factorize](https://judge.yosupo.jp/problem/factorize) | [`factorize.cpp`](factorize.cpp) | [AC](https://judge.yosupo.jp/submission/424677) |
| [Gcd of Gaussian Integers](https://judge.yosupo.jp/problem/gcd_of_gaussian_integers) | [`gcd_of_gaussian_integers.cpp`](gcd_of_gaussian_integers.cpp) | [AC](https://judge.yosupo.jp/submission/424679) |
| [Kth Root (Integer)](https://judge.yosupo.jp/problem/kth_root_integer) | [`kth_root_integer.cpp`](kth_root_integer.cpp) | [AC](https://judge.yosupo.jp/submission/424680) |
| [Kth Root (Mod)](https://judge.yosupo.jp/problem/kth_root_mod) | [`kth_root_mod.cpp`](kth_root_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424757) |
| [Min of Mod of Linear](https://judge.yosupo.jp/problem/min_of_mod_of_linear) | [`min_of_mod_of_linear.cpp`](min_of_mod_of_linear.cpp) | [AC](https://judge.yosupo.jp/submission/424681) |
| [Nim Product ($\mathbb{F}_{2^{64}}$)](https://judge.yosupo.jp/problem/nim_product_64) | [`nim_product_64.cpp`](nim_product_64.cpp) | [AC](https://judge.yosupo.jp/submission/424726) |
| [Primality Test](https://judge.yosupo.jp/problem/primality_test) | [`primality_test.cpp`](primality_test.cpp) | [AC](https://judge.yosupo.jp/submission/424683) |
| [Primitive Root](https://judge.yosupo.jp/problem/primitive_root) | [`primitive_root.cpp`](primitive_root.cpp) | [AC](https://judge.yosupo.jp/submission/424684) |
| [Rational Approximation](https://judge.yosupo.jp/problem/rational_approximation) | [`rational_approximation.cpp`](rational_approximation.cpp) | [AC](https://judge.yosupo.jp/submission/424685) |
| [Sqrt Mod](https://judge.yosupo.jp/problem/sqrt_mod) | [`sqrt_mod.cpp`](sqrt_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424577) |
| [Stern–Brocot Tree](https://judge.yosupo.jp/problem/stern_brocot_tree) | [`stern_brocot_tree.cpp`](stern_brocot_tree.cpp) | [AC](https://judge.yosupo.jp/submission/424791) |
| [Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear) | [`sum_of_floor_of_linear.cpp`](sum_of_floor_of_linear.cpp) | [AC](https://judge.yosupo.jp/submission/424606) |
| [Sum of Multiplicative Function](https://judge.yosupo.jp/problem/sum_of_multiplicative_function) | [`sum_of_multiplicative_function.cpp`](sum_of_multiplicative_function.cpp) | [AC](https://judge.yosupo.jp/submission/424754) |
| [Sum of Multiplicative Function(Large)](https://judge.yosupo.jp/problem/sum_of_multiplicative_function_large) | [`sum_of_multiplicative_function_large.cpp`](sum_of_multiplicative_function_large.cpp) | [AC](https://judge.yosupo.jp/submission/424824) |
| [Sum of Totient Function](https://judge.yosupo.jp/problem/sum_of_totient_function) | [`sum_of_totient_function.cpp`](sum_of_totient_function.cpp) | [AC](https://judge.yosupo.jp/submission/424686) † |
| [Tetration Mod](https://judge.yosupo.jp/problem/tetration_mod) | [`tetration_mod.cpp`](tetration_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424790) |
| [Represent A Number As Two Square Sum](https://judge.yosupo.jp/problem/two_square_sum) | [`two_square_sum.cpp`](two_square_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424687) |

## 多倍長整数（6 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Addition of Big Integers](https://judge.yosupo.jp/problem/addition_of_big_integers) | [`addition_of_big_integers.cpp`](addition_of_big_integers.cpp) | [AC](https://judge.yosupo.jp/submission/424688) |
| [Addition of Hex Big Integers](https://judge.yosupo.jp/problem/addition_of_hex_big_integers) | [`addition_of_hex_big_integers.cpp`](addition_of_hex_big_integers.cpp) | [AC](https://judge.yosupo.jp/submission/424689) |
| [Division of Big Integers](https://judge.yosupo.jp/problem/division_of_big_integers) | [`division_of_big_integers.cpp`](division_of_big_integers.cpp) | [AC](https://judge.yosupo.jp/submission/424690) |
| [Division of Hex Big Integers](https://judge.yosupo.jp/problem/division_of_hex_big_integers) | [`division_of_hex_big_integers.cpp`](division_of_hex_big_integers.cpp) | [AC](https://judge.yosupo.jp/submission/424691) |
| [Multiplication of Big Integers](https://judge.yosupo.jp/problem/multiplication_of_big_integers) | [`multiplication_of_big_integers.cpp`](multiplication_of_big_integers.cpp) | [AC](https://judge.yosupo.jp/submission/424693) |
| [Multiplication of Hex Big Integers](https://judge.yosupo.jp/problem/multiplication_of_hex_big_integers) | [`multiplication_of_hex_big_integers.cpp`](multiplication_of_hex_big_integers.cpp) | [AC](https://judge.yosupo.jp/submission/424694) |

## 畳み込み（16 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Bitwise And Convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) | [`bitwise_and_convolution.cpp`](bitwise_and_convolution.cpp) | [AC](https://judge.yosupo.jp/submission/424710) |
| [Bitwise Xor Convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) | [`bitwise_xor_convolution.cpp`](bitwise_xor_convolution.cpp) | [AC](https://judge.yosupo.jp/submission/424712) |
| [Convolution ($\mathbb{F}_{2^{64}}$)](https://judge.yosupo.jp/problem/convolution_F_2_64) | [`convolution_F_2_64.cpp`](convolution_F_2_64.cpp) | [AC](https://judge.yosupo.jp/submission/424755) |
| [Convolution](https://judge.yosupo.jp/problem/convolution_mod) | [`convolution_mod.cpp`](convolution_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424548) |
| [Convolution (Mod 1,000,000,007)](https://judge.yosupo.jp/problem/convolution_mod_1000000007) | [`convolution_mod_1000000007.cpp`](convolution_mod_1000000007.cpp) | [AC](https://judge.yosupo.jp/submission/424549) |
| [Convolution (Mod 2^64)](https://judge.yosupo.jp/problem/convolution_mod_2_64) | [`convolution_mod_2_64.cpp`](convolution_mod_2_64.cpp) | [AC](https://judge.yosupo.jp/submission/424805) |
| [Convolution (Large)](https://judge.yosupo.jp/problem/convolution_mod_large) | [`convolution_mod_large.cpp`](convolution_mod_large.cpp) | [AC](https://judge.yosupo.jp/submission/424810) |
| [Gcd Convolution](https://judge.yosupo.jp/problem/gcd_convolution) | [`gcd_convolution.cpp`](gcd_convolution.cpp) | [AC](https://judge.yosupo.jp/submission/424713) |
| [Lcm Convolution](https://judge.yosupo.jp/problem/lcm_convolution) | [`lcm_convolution.cpp`](lcm_convolution.cpp) | [AC](https://judge.yosupo.jp/submission/424714) |
| [Min Plus Convolution (Concave and Arbitrary)](https://judge.yosupo.jp/problem/min_plus_convolution_concave_arbitrary) | [`min_plus_convolution_concave_arbitrary.cpp`](min_plus_convolution_concave_arbitrary.cpp) | [AC](https://judge.yosupo.jp/submission/424773) |
| [Min Plus Convolution (Convex and Arbitrary)](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) | [`min_plus_convolution_convex_arbitrary.cpp`](min_plus_convolution_convex_arbitrary.cpp) | [AC](https://judge.yosupo.jp/submission/424783) |
| [Min Plus Convolution (Convex and Convex)](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex) | [`min_plus_convolution_convex_convex.cpp`](min_plus_convolution_convex_convex.cpp) | [AC](https://judge.yosupo.jp/submission/424784) |
| [Convolution on the Multiplicative Monoid of $\mathbb{Z} / 2^N\mathbb{Z}$](https://judge.yosupo.jp/problem/mul_mod2n_convolution) | [`mul_mod2n_convolution.cpp`](mul_mod2n_convolution.cpp) | [AC](https://judge.yosupo.jp/submission/424792) |
| [Convolution on the Multiplicative Monoid of $\mathbb{Z} / P\mathbb{Z}$](https://judge.yosupo.jp/problem/mul_modp_convolution) | [`mul_modp_convolution.cpp`](mul_modp_convolution.cpp) | [AC](https://judge.yosupo.jp/submission/424794) |
| [Multidimensional Convolution (Truncated)](https://judge.yosupo.jp/problem/multivariate_convolution) | [`multivariate_convolution.cpp`](multivariate_convolution.cpp) | [AC](https://judge.yosupo.jp/submission/424795) |
| [Multidimensional Convolution (Circular)](https://judge.yosupo.jp/problem/multivariate_convolution_cyclic) | [`multivariate_convolution_cyclic.cpp`](multivariate_convolution_cyclic.cpp) | [AC](https://judge.yosupo.jp/submission/424793) |

## 多項式と形式的冪級数（28 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Composition of Formal Power Series](https://judge.yosupo.jp/problem/composition_of_formal_power_series) | [`composition_of_formal_power_series.cpp`](composition_of_formal_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424544) |
| [Composition of Formal Power Series (Large)](https://judge.yosupo.jp/problem/composition_of_formal_power_series_large) | [`composition_of_formal_power_series_large.cpp`](composition_of_formal_power_series_large.cpp) | [AC](https://judge.yosupo.jp/submission/424545) |
| [Compositional Inverse of Formal Power Series](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series) | [`compositional_inverse_of_formal_power_series.cpp`](compositional_inverse_of_formal_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424546) |
| [Compositional Inverse of Formal Power Series (Large)](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large) | [`compositional_inverse_of_formal_power_series_large.cpp`](compositional_inverse_of_formal_power_series_large.cpp) | [AC](https://judge.yosupo.jp/submission/424547) |
| [Conversion from Monomial Basis to Newton Basis](https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis) | [`conversion_from_monomial_basis_to_newton_basis.cpp`](conversion_from_monomial_basis_to_newton_basis.cpp) | [AC](https://judge.yosupo.jp/submission/424733) |
| [Division of Polynomials](https://judge.yosupo.jp/problem/division_of_polynomials) | [`division_of_polynomials.cpp`](division_of_polynomials.cpp) | [AC](https://judge.yosupo.jp/submission/424551) |
| [Exp of Formal Power Series](https://judge.yosupo.jp/problem/exp_of_formal_power_series) | [`exp_of_formal_power_series.cpp`](exp_of_formal_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424555) |
| [Exp of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/exp_of_formal_power_series_sparse) | [`exp_of_formal_power_series_sparse.cpp`](exp_of_formal_power_series_sparse.cpp) | [AC](https://judge.yosupo.jp/submission/424556) |
| [Factorization of Polynomial (Mod)](https://judge.yosupo.jp/problem/factorization_of_polynomials) | [`factorization_of_polynomials.cpp`](factorization_of_polynomials.cpp) | [AC](https://judge.yosupo.jp/submission/424758) |
| [Inv of Formal Power Series](https://judge.yosupo.jp/problem/inv_of_formal_power_series) | [`inv_of_formal_power_series.cpp`](inv_of_formal_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424560) |
| [Inv of Bivariate Formal Power Series](https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d) | [`inv_of_formal_power_series_2d.cpp`](inv_of_formal_power_series_2d.cpp) | [AC](https://judge.yosupo.jp/submission/424732) |
| [Inv of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/inv_of_formal_power_series_sparse) | [`inv_of_formal_power_series_sparse.cpp`](inv_of_formal_power_series_sparse.cpp) | [AC](https://judge.yosupo.jp/submission/424561) |
| [Inv of Polynomials](https://judge.yosupo.jp/problem/inv_of_polynomials) | [`inv_of_polynomials.cpp`](inv_of_polynomials.cpp) | [AC](https://judge.yosupo.jp/submission/424562) |
| [Log of Formal Power Series](https://judge.yosupo.jp/problem/log_of_formal_power_series) | [`log_of_formal_power_series.cpp`](log_of_formal_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424563) |
| [Log of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse) | [`log_of_formal_power_series_sparse.cpp`](log_of_formal_power_series_sparse.cpp) | [AC](https://judge.yosupo.jp/submission/424564) |
| [Multipoint Evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation) | [`multipoint_evaluation.cpp`](multipoint_evaluation.cpp) | [AC](https://judge.yosupo.jp/submission/424566) |
| [Multipoint Evaluation (Geometric Sequence)](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence) | [`multipoint_evaluation_on_geometric_sequence.cpp`](multipoint_evaluation_on_geometric_sequence.cpp) | [AC](https://judge.yosupo.jp/submission/424615) |
| [Polynomial Interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) | [`polynomial_interpolation.cpp`](polynomial_interpolation.cpp) | [AC](https://judge.yosupo.jp/submission/424567) |
| [Polynomial Interpolation (Geometric Sequence)](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence) | [`polynomial_interpolation_on_geometric_sequence.cpp`](polynomial_interpolation_on_geometric_sequence.cpp) | [AC](https://judge.yosupo.jp/submission/424617) |
| [Polynomial Root Finding (Mod 998244353)](https://judge.yosupo.jp/problem/polynomial_root_finding) | [`polynomial_root_finding.cpp`](polynomial_root_finding.cpp) | [AC](https://judge.yosupo.jp/submission/424698) |
| [Polynomial Taylor Shift](https://judge.yosupo.jp/problem/polynomial_taylor_shift) | [`polynomial_taylor_shift.cpp`](polynomial_taylor_shift.cpp) | [AC](https://judge.yosupo.jp/submission/424618) |
| [Pow of Formal Power Series](https://judge.yosupo.jp/problem/pow_of_formal_power_series) | [`pow_of_formal_power_series.cpp`](pow_of_formal_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424568) |
| [Pow of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/pow_of_formal_power_series_sparse) | [`pow_of_formal_power_series_sparse.cpp`](pow_of_formal_power_series_sparse.cpp) | [AC](https://judge.yosupo.jp/submission/424569) |
| [Prefix Sum of Polynomial](https://judge.yosupo.jp/problem/prefix_sum_of_polynomial) | [`prefix_sum_of_polynomial.cpp`](prefix_sum_of_polynomial.cpp) | [AC](https://judge.yosupo.jp/submission/424570) |
| [Product of Polynomial Sequence](https://judge.yosupo.jp/problem/product_of_polynomial_sequence) | [`product_of_polynomial_sequence.cpp`](product_of_polynomial_sequence.cpp) | [AC](https://judge.yosupo.jp/submission/424620) |
| [Shift of Sampling Points of Polynomial](https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial) | [`shift_of_sampling_points_of_polynomial.cpp`](shift_of_sampling_points_of_polynomial.cpp) | [AC](https://judge.yosupo.jp/submission/424572) |
| [Sqrt of Formal Power Series](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series) | [`sqrt_of_formal_power_series.cpp`](sqrt_of_formal_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424578) |
| [Sqrt of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series_sparse) | [`sqrt_of_formal_power_series_sparse.cpp`](sqrt_of_formal_power_series_sparse.cpp) | [AC](https://judge.yosupo.jp/submission/424573) |

## 集合冪級数（5 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Exp of Set Power Series](https://judge.yosupo.jp/problem/exp_of_set_power_series) | [`exp_of_set_power_series.cpp`](exp_of_set_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424807) |
| [Log of Set Power Series](https://judge.yosupo.jp/problem/log_of_set_power_series) | [`log_of_set_power_series.cpp`](log_of_set_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424808) |
| [Polynomial Composite Set Power Series](https://judge.yosupo.jp/problem/polynomial_composite_set_power_series) | [`polynomial_composite_set_power_series.cpp`](polynomial_composite_set_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424809) |
| [Power Projection of Set Power Series](https://judge.yosupo.jp/problem/power_projection_of_set_power_series) | [`power_projection_of_set_power_series.cpp`](power_projection_of_set_power_series.cpp) | [AC](https://judge.yosupo.jp/submission/424762) |
| [Subset Convolution](https://judge.yosupo.jp/problem/subset_convolution) | [`subset_convolution.cpp`](subset_convolution.cpp) | [AC](https://judge.yosupo.jp/submission/424806) |

## 線形代数（18 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Adjugate Matrix](https://judge.yosupo.jp/problem/adjugate_matrix) | [`adjugate_matrix.cpp`](adjugate_matrix.cpp) | [AC](https://judge.yosupo.jp/submission/424641) |
| [Characteristic Polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial) | [`characteristic_polynomial.cpp`](characteristic_polynomial.cpp) | [AC](https://judge.yosupo.jp/submission/424769) |
| [Hafnian of Matrix](https://judge.yosupo.jp/problem/hafnian_of_matrix) | [`hafnian_of_matrix.cpp`](hafnian_of_matrix.cpp) | [AC](https://judge.yosupo.jp/submission/424771) |
| [Intersection of $\mathbb{F}_{2}$ vector spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces) | [`intersection_of_f2_vector_spaces.cpp`](intersection_of_f2_vector_spaces.cpp) | [AC](https://judge.yosupo.jp/submission/424770) |
| [Inverse Matrix](https://judge.yosupo.jp/problem/inverse_matrix) | [`inverse_matrix.cpp`](inverse_matrix.cpp) | [AC](https://judge.yosupo.jp/submission/424659) † |
| [Inverse Matrix (Mod 2)](https://judge.yosupo.jp/problem/inverse_matrix_mod_2) | [`inverse_matrix_mod_2.cpp`](inverse_matrix_mod_2.cpp) | [AC](https://judge.yosupo.jp/submission/424660) † |
| [Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det) | [`matrix_det.cpp`](matrix_det.cpp) | [AC](https://judge.yosupo.jp/submission/424661) |
| [Determinant of Matrix (Arbitrary Mod)](https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod) | [`matrix_det_arbitrary_mod.cpp`](matrix_det_arbitrary_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424662) |
| [Determinant of Matrix (Mod 2)](https://judge.yosupo.jp/problem/matrix_det_mod_2) | [`matrix_det_mod_2.cpp`](matrix_det_mod_2.cpp) | [AC](https://judge.yosupo.jp/submission/424663) |
| [Matrix Product](https://judge.yosupo.jp/problem/matrix_product) | [`matrix_product.cpp`](matrix_product.cpp) | [AC](https://judge.yosupo.jp/submission/424664) |
| [Matrix Product (Mod 2)](https://judge.yosupo.jp/problem/matrix_product_mod_2) | [`matrix_product_mod_2.cpp`](matrix_product_mod_2.cpp) | [AC](https://judge.yosupo.jp/submission/424665) |
| [Rank of Matrix](https://judge.yosupo.jp/problem/matrix_rank) | [`matrix_rank.cpp`](matrix_rank.cpp) | [AC](https://judge.yosupo.jp/submission/424666) |
| [Rank of Matrix (Mod 2)](https://judge.yosupo.jp/problem/matrix_rank_mod_2) | [`matrix_rank_mod_2.cpp`](matrix_rank_mod_2.cpp) | [AC](https://judge.yosupo.jp/submission/424667) |
| [Pfaffian of Matrix](https://judge.yosupo.jp/problem/pfaffian_of_matrix) | [`pfaffian_of_matrix.cpp`](pfaffian_of_matrix.cpp) | [AC](https://judge.yosupo.jp/submission/424772) |
| [Pow of Matrix](https://judge.yosupo.jp/problem/pow_of_matrix) | [`pow_of_matrix.cpp`](pow_of_matrix.cpp) | [AC](https://judge.yosupo.jp/submission/424668) |
| [Determinant of Sparse Matrix](https://judge.yosupo.jp/problem/sparse_matrix_det) | [`sparse_matrix_det.cpp`](sparse_matrix_det.cpp) | [AC](https://judge.yosupo.jp/submission/424782) |
| [System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) | [`system_of_linear_equations.cpp`](system_of_linear_equations.cpp) | [AC](https://judge.yosupo.jp/submission/424669) |
| [System of Linear Equations (Mod 2)](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) | [`system_of_linear_equations_mod_2.cpp`](system_of_linear_equations_mod_2.cpp) | [AC](https://judge.yosupo.jp/submission/424670) |

## 数え上げ（18 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Bell Number](https://judge.yosupo.jp/problem/bell_number) | [`bell_number.cpp`](bell_number.cpp) | [AC](https://judge.yosupo.jp/submission/424611) |
| [Binomial Coefficient](https://judge.yosupo.jp/problem/binomial_coefficient) | [`binomial_coefficient.cpp`](binomial_coefficient.cpp) | [AC](https://judge.yosupo.jp/submission/424763) |
| [Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) | [`binomial_coefficient_prime_mod.cpp`](binomial_coefficient_prime_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424543) |
| [Factorial](https://judge.yosupo.jp/problem/factorial) | [`factorial.cpp`](factorial.cpp) | [AC](https://judge.yosupo.jp/submission/424557) |
| [Many Factorials](https://judge.yosupo.jp/problem/many_factorials) | [`many_factorials.cpp`](many_factorials.cpp) | [AC](https://judge.yosupo.jp/submission/424739) |
| [Montmort Number](https://judge.yosupo.jp/problem/montmort_number_mod) | [`montmort_number_mod.cpp`](montmort_number_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424565) |
| [Number of Increasing Sequences Between Two Sequences](https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences) | [`number_of_increasing_sequences_between_two_sequences.cpp`](number_of_increasing_sequences_between_two_sequences.cpp) | [AC](https://judge.yosupo.jp/submission/424730) |
| [Number of Subsequences ](https://judge.yosupo.jp/problem/number_of_subsequences) | [`number_of_subsequences.cpp`](number_of_subsequences.cpp) | [AC](https://judge.yosupo.jp/submission/424629) |
| [Partition Function](https://judge.yosupo.jp/problem/partition_function) | [`partition_function.cpp`](partition_function.cpp) | [AC](https://judge.yosupo.jp/submission/424616) |
| [Prefix Sum of Binomial Coefficient](https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient) | [`prefix_sum_of_binomial_coefficient.cpp`](prefix_sum_of_binomial_coefficient.cpp) | [AC](https://judge.yosupo.jp/submission/424738) |
| [$q$-Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod) | [`q_binomial_coefficient_prime_mod.cpp`](q_binomial_coefficient_prime_mod.cpp) | [AC](https://judge.yosupo.jp/submission/424756) |
| [$\#_p$ Subset Sum](https://judge.yosupo.jp/problem/sharp_p_subset_sum) | [`sharp_p_subset_sum.cpp`](sharp_p_subset_sum.cpp) | [AC](https://judge.yosupo.jp/submission/424621) |
| [Stirling Number of the First Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind) | [`stirling_number_of_the_first_kind.cpp`](stirling_number_of_the_first_kind.cpp) | [AC](https://judge.yosupo.jp/submission/424622) |
| [Stirling Number of the First Kind (Fixed K)](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_fixed_k) | [`stirling_number_of_the_first_kind_fixed_k.cpp`](stirling_number_of_the_first_kind_fixed_k.cpp) | [AC](https://judge.yosupo.jp/submission/424623) |
| [Stirling Number of the First Kind (Small p, Large n)](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_small_p_large_n) | [`stirling_number_of_the_first_kind_small_p_large_n.cpp`](stirling_number_of_the_first_kind_small_p_large_n.cpp) | [AC](https://judge.yosupo.jp/submission/424780) |
| [Stirling Number of the Second Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind) | [`stirling_number_of_the_second_kind.cpp`](stirling_number_of_the_second_kind.cpp) | [AC](https://judge.yosupo.jp/submission/424624) |
| [Stirling Number of the Second Kind (Fixed K)](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k) | [`stirling_number_of_the_second_kind_fixed_k.cpp`](stirling_number_of_the_second_kind_fixed_k.cpp) | [AC](https://judge.yosupo.jp/submission/424625) |
| [Stirling Number of the Second Kind (Small p, Large n)](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n) | [`stirling_number_of_the_second_kind_small_p_large_n.cpp`](stirling_number_of_the_second_kind_small_p_large_n.cpp) | [AC](https://judge.yosupo.jp/submission/424781) |

## その他（8 問）

| 問題 | コード | 匿名提出 |
| --- | --- | --- |
| [Consecutive Terms of Linear Recurrent Sequence](https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence) | [`consecutive_terms_of_linear_recurrent_sequence.cpp`](consecutive_terms_of_linear_recurrent_sequence.cpp) | [AC](https://judge.yosupo.jp/submission/424612) |
| [Find Linear Recurrence](https://judge.yosupo.jp/problem/find_linear_recurrence) | [`find_linear_recurrence.cpp`](find_linear_recurrence.cpp) | [AC](https://judge.yosupo.jp/submission/424613) |
| [Kth term of Linearly Recurrent Sequence](https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence) | [`kth_term_of_linearly_recurrent_sequence.cpp`](kth_term_of_linearly_recurrent_sequence.cpp) | [AC](https://judge.yosupo.jp/submission/424614) |
| [Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) | [`longest_increasing_subsequence.cpp`](longest_increasing_subsequence.cpp) | [AC](https://judge.yosupo.jp/submission/424628) |
| [Permutation Group Order](https://judge.yosupo.jp/problem/permutation_group_order) | [`permutation_group_order.cpp`](permutation_group_order.cpp) | [AC](https://judge.yosupo.jp/submission/424751) |
| [$\sum_{i=0}^{n-1} r^i i^d$](https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial) | [`sum_of_exponential_times_polynomial.cpp`](sum_of_exponential_times_polynomial.cpp) | [AC](https://judge.yosupo.jp/submission/424779) |
| [$\sum_{i=0}^{\infty} r^i i^d$](https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit) | [`sum_of_exponential_times_polynomial_limit.cpp`](sum_of_exponential_times_polynomial_limit.cpp) | [AC](https://judge.yosupo.jp/submission/424778) |
| [2 Sat](https://judge.yosupo.jp/problem/two_sat) | [`two_sat.cpp`](two_sat.cpp) | [AC](https://judge.yosupo.jp/submission/424607) |
