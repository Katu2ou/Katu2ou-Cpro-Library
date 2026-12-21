# ABC の過去問向けライブラリ 28 種と検証記録

各ファイル冒頭に引数，返り値，計算量と前提条件を記載した．C++17，頂点・添字は 0 始まり，区間は原則として半開区間を使う．
「比較テスト」から小さい入力での使用例を参照できる．

| ライブラリ | 主な用途 | 比較テスト |
|---|---|---|
| [Level Ancestor](../../tree/level-ancestor.cpp) | `ancestor(v,k)` と `jump(u,v,k)` | [tree.cpp](tree.cpp) |
| [Heavy Light Decomposition](../../tree/heavy-light-decomposition.cpp) | `path(u,v,edge)` の各 `[l,r)` に進行方向を付ける | [tree.cpp](tree.cpp) |
| [Auxiliary Tree](../../tree/auxiliary-tree.cpp) | 指定頂点と LCA を残し，圧縮した辺の長さも返す | [tree.cpp](tree.cpp) |
| [重心分解](../../tree/centroid-decomposition.cpp) | 元の木の頂点を削除する直前にコールバックを呼ぶ | [tree.cpp](tree.cpp) |
| [DSU on Tree](../../tree/dsu-on-tree.cpp) | 各部分木の集計を追加・削除・回答の 3 関数で記述する | [tree.cpp](tree.cpp) |
| [木上の Mo](../../tree/mo-on-tree.cpp) | 頂点・辺のパス集合をオフラインで処理する | [tree.cpp](tree.cpp) |
| [Static Top Tree](../../tree/static-top-tree.cpp) | 固定木の頂点や辺の値を更新し，木 DP の結果を再計算する | [tree.cpp](tree.cpp) |
| [動的セグメント木](../../data-structure/dynamic-segment-tree.cpp) | 未登録の 64 bit 座標を更新して区間積を得る | [data.cpp](data.cpp) |
| [Sparse Table](../../data-structure/sparse-table.cpp) | 冪等な区間積を定数時間で得る | [data.cpp](data.cpp) |
| [XOR 基底](../../data-structure/xor-basis.cpp) | メンバー判定，最小・最大，異なる値の順位，マージ | [data.cpp](data.cpp) |
| [双対セグメント木](../../data-structure/dual-segment-tree.cpp) | 非可換な区間作用と一点取得・代入 | [data.cpp](data.cpp) |
| [Block Cut Tree](../../graph/block-cut-tree.cpp) | 頂点二重連結成分，関節点，頂点削除後の連結成分数 | [graph.cpp](graph.cpp) |
| [Borůvka 法](../../graph/boruvka.cpp) | 明示的な辺リストまたは外向き最小辺探索による最小全域森 | [graph.cpp](graph.cpp) |
| [Manhattan MST](../../geometry/manhattan-mst.cpp) | 候補辺生成と最小全域木の復元 | [graph.cpp](graph.cpp) |
| [最小シュタイナー木](../../graph/minimum-steiner-tree.cpp) | 最適辺集合の復元，追加端点ごとの費用 | [graph.cpp](graph.cpp) |
| [BEST 定理](../../graph/best-theorem.cpp) | 有向オイラー閉路を巡回シフトを除いて数える | [graph.cpp](graph.cpp) |
| [Aho–Corasick](../../string/aho-corasick.cpp) | 複数語の検索，失敗リンク，禁止語 DP | [string.cpp](string.cpp) |
| [Suffix Automaton](../../string/suffix-automaton.cpp) | 末尾追加，異なる部分文字列数，出現回数，最長共通部分文字列 | [string.cpp](string.cpp) |
| [KMP](../../string/kmp.cpp) | 代表的な用途は全出現位置，接頭辞と接尾辞の重なり，最短周期 | [string.cpp](string.cpp) |
| [Subset Convolution](../../convolution/subset-convolution.cpp) | 部分集合を 2 つに分割した積の和 | [algebra.cpp](algebra.cpp) |
| [集合形式的冪級数](../../fps-polynomial/set-power-series.cpp) | 四則演算，逆元，exp，log，整数乗，多項式合成 | [algebra.cpp](algebra.cpp) |
| [汎用半環行列](../../matrix/semiring-matrix.cpp) | min-max や min-plus などの行列積，累乗，行列とベクトルの積 | [algebra.cpp](algebra.cpp) |
| [等比数列上の多点評価](../../fps-polynomial/multipoint-evaluation-geometric.cpp) | `f(a r^i)` を Chirp Z-transform でまとめて求める | [algebra.cpp](algebra.cpp) |
| [Monotone Minima](../../convex/monotone-minima.cpp) | 最左最小列の単調性を用いる分割統治 | [monge.cpp](monge.cpp) |
| [SMAWK](../../convex/smawk.cpp) | 全単調行列の全行最小値の位置を線形時間で求める | [monge.cpp](monge.cpp) |
| [モノイド版 floor_sum](../../math/floor-sum-monoid.cpp) | 格子点を通る階段状の経路に沿って順序を保って積を取る | [math.cpp](math.cpp) |
| [Stern–Brocot 木](../../math/stern-brocot-tree.cpp) | 有理数の経路，祖先，部分木境界，分子・分母の制限付き近似 | [math.cpp](math.cpp) |
| [Min_25 篩](../../math/min-25-sieve.cpp) | 素数上の累積和，素数冪の値からの乗法的関数の累積和 | [math.cpp](math.cpp) |

## 組み合わせて使う場合

- 重軽分解は `LevelAncestor` を継承する．重軽分解のオブジェクトをそのまま補助木，DSU on Tree，木上の Mo に渡せる．木上の Mo が保持する参照の寿命に注意する．
- 木の経路処理・Static Top Tree は `tree/level-ancestor.cpp`，Manhattan MST は `graph/boruvka.cpp`，集合形式的冪級数は `convolution/subset-convolution.cpp` を相対パスで読み込む．手作業で提出コードに展開する際は依存先も含める．
- 等比数列上の多点評価は `<atcoder/convolution>` を読み込む．数論の一部の中間計算には GCC・Clang の 128 bit 整数を使う．

## テストの実行方法

`katu2ou` 直下で実行する．ビルド先は一時フォルダ．ACL の配置先は既定で `~/ac-library`，環境変数 `ACL` でも指定できる．

```sh
python3 tests/abc-library/verify.py
CXX=clang++ CXXFLAGS='-std=c++17 -Wall -Wextra -Wshadow -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer' python3 tests/abc-library/verify.py
```

公式データも含める場合は [library-checker-problems の検証に使った版](https://github.com/yosupo06/library-checker-problems/tree/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3) の展開先を指定する．未生成のケースは同梱のジェネレータを使うため Python 3.11 以上を使う．

```sh
python3.12 tests/abc-library/verify.py /path/to/library-checker-problems
```

## 検証結果（2026-12-21）

GCC 14.2.0 と Apple Clang 17（AddressSanitizer・UndefinedBehaviorSanitizer）で比較テスト 7 本を通過した．
28 ファイルは GCC で単独の構文検査を行い，C++17 と C++20 で `template/template.cpp` と全ファイルの二重 include を組み合わせてコンパイル・実行した．

- 木はランダム木・鎖・星など計 240 本で親リンクや部分木の走査と比較した．重心分解と Static Top Tree は 20 万頂点の鎖でも検査した．
- データ構造は配列，文字列連結，部分集合 XOR の全列挙と比較した．64 bit の最上位ビットと符号付き座標の両端も含む．
- グラフは小規模な 1,000 ケースで頂点除去，辺集合全列挙，Kruskal 法などと比較した．Manhattan MST は別に 500 ケースで完全グラフと比較した．
- 文字列は 700 ケースで部分文字列と出現位置を直接列挙した．空文字や重複パターンも含む．
- 代数は部分集合の直接列挙，反復 DP，Horner 法と比較した．数論は直接因数分解，分数の列挙，文字列連結での経路比較などを行った．
- Monotone Minima と SMAWK は 3,000 ケースで各行の全探索と比較した．同値の最左列，空行・空列，最大化も含む．

### Library Checker 公式データ 21 問・508 件

[入出力アダプタ](checker.cpp) を GCC でビルドし，ローカルで全件通過した．オンライン提出は行っていない．
全件で入力の SHA-256 を公式 `hash.json` と照合した．答えが一意の問題では出力も同様に照合し，複数解を許す問題では公式解の出力ハッシュを確認し，公式 checker で採用辺や成分の内容を検査した．

| 問題 | 通過数 | 判定方法 |
|---|---:|---|
| [jump_on_tree](https://judge.yosupo.jp/problem/jump_on_tree) | 21/21 | 出力ハッシュ |
| [point_set_tree_path_composite_sum_fixed_root](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root) | 26/26 | 出力ハッシュ |
| [staticrmq](https://judge.yosupo.jp/problem/staticrmq) | 27/27 | 出力ハッシュ |
| [range_affine_point_get](https://judge.yosupo.jp/problem/range_affine_point_get) | 19/19 | 出力ハッシュ |
| [counting_eulerian_circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits) | 16/16 | 出力ハッシュ |
| [number_of_substrings](https://judge.yosupo.jp/problem/number_of_substrings) | 24/24 | 出力ハッシュ |
| [stern_brocot_tree](https://judge.yosupo.jp/problem/stern_brocot_tree) | 18/18 | 出力ハッシュ |
| [sum_of_multiplicative_function](https://judge.yosupo.jp/problem/sum_of_multiplicative_function) | 30/30 | 出力ハッシュ |
| [multipoint_evaluation_on_geometric_sequence](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence) | 25/25 | 出力ハッシュ |
| [subset_convolution](https://judge.yosupo.jp/problem/subset_convolution) | 11/11 | 出力ハッシュ |
| [exp_of_set_power_series](https://judge.yosupo.jp/problem/exp_of_set_power_series) | 13/13 | 出力ハッシュ |
| [log_of_set_power_series](https://judge.yosupo.jp/problem/log_of_set_power_series) | 12/12 | 出力ハッシュ |
| [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) | 41/41 | 出力ハッシュ |
| [aho_corasick](https://judge.yosupo.jp/problem/aho_corasick) | 72/72 | 出力ハッシュ |
| [point_add_range_sum](https://judge.yosupo.jp/problem/point_add_range_sum) | 21/21 | 出力ハッシュ |
| [sum_of_floor_of_linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear) | 11/11 | 出力ハッシュ |
| [rational_approximation](https://judge.yosupo.jp/problem/rational_approximation) | 28/28 | 出力ハッシュ |
| [minimum_steiner_tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) | 24/24 | 公式 checker |
| [minimum_spanning_tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) | 31/31 | 公式 checker |
| [biconnected_components](https://judge.yosupo.jp/problem/biconnected_components) | 22/22 | 公式 checker |
| [manhattanmst](https://judge.yosupo.jp/problem/manhattanmst) | 16/16 | 公式 checker |
