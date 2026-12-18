# マトロイド

C++17 の GCC / Clang 用。まとめて使うときは `#include "matroid-all.cpp"` を書く。必要なファイルだけを個別に include してもよい。各ファイルの冒頭に引数、返り値、計算量を記載した。

## 使用例　色ごとの本数制限がある最小全域木

辺の番号と色の番号はともに 0 始まり。グラフマトロイドでは森林、分割マトロイドでは色ごとの上限を超えない辺集合が独立になる。両方で独立な辺を頂点数より 1 本少なく選べれば全域木になる。

```cpp
#include "matroid-all.cpp"
#include <iostream>

int main() {
    GraphMatroid forest(3, {{0,1}, {1,2}, {0,2}});
    PartitionMatroid colors(3, 2, {1,1}, {0,0,1});
    std::vector<long long> cost{4,2,3};

    auto z = matroid_intersection_solve(forest, colors, cost);
    if (auto tree = z.restore(2)) {
        for (int e = 0; e < 3; ++e)
            if ((*tree)[e]) std::cout << e << " "; // 1 2
        std::cout << (long long)*z.slope[2] << "\n"; // 費用 5
    }
}
```

重みは 64 bit までの整数を渡す。負の重みも使用可能。合計と距離には `MatroidWeight`（`__int128`）を使う。出力で `long long` に変換できるのは値がその範囲に収まる場合に限る。

## マトロイドの種類

| ファイルと型 | 要素 | 独立である条件 |
|---|---|---|
| [GraphMatroid](graph-matroid.cpp) | 無向辺 | 森林になる |
| [PartitionMatroid](partition-matroid.cpp) | グループ付き要素 | 各グループの上限を守る |
| [TransversalMatroid](transversal-matroid.cpp) | 二部グラフの左頂点 | 各頂点に異なる右頂点を割り当てられる |
| [BinaryLinearMatroid](binary-linear-matroid.cpp) | 整数またはビット列 | GF(2) 上で線形独立 |
| [LinearMatroid&lt;T&gt;](linear-matroid.cpp) | 体 T 上の行ベクトル | 線形独立 |
| [CographicMatroid](cographic-matroid.cpp) | 無向辺 | 取り除いても連結成分数が変わらない |
| [LaminarMatroid](laminar-matroid.cpp) | 木の節点に属する要素 | 各部分木の合計が容量以内 |
| [BicircularMatroid](bicircular-matroid.cpp) | 無向辺 | 各連結成分の閉路が高々 1 個 |
| [Gammoid](gammoid.cpp) | 始点候補 | 終点集合まで互いに頂点素な有向路を引ける |

### 共通の操作

- `m.size()` は台集合の要素数。頂点数やランクとは区別する。
- `m.set(I)` は長さ `m.size()` の `std::vector<bool>` を受け取る。**I が独立であることが前提**。初回の問い合わせの前にも呼ぶ。
- `m.circuit(e)` は未採用の e を追加できるなら空、できなければ e を含む唯一の極小従属集合を返す。返り値が `{e}` のとき e は単独でも選べない。
- 独立性が分からない集合には [matroid_independent(m,I) と matroid_rank(m,I)](matroid-common.cpp) を使う。マトロイドをコピーし、空集合から追加して判定する。

## 交差の目的と制約

[matroid-intersection.cpp](matroid-intersection.cpp) の 2 つのマトロイドは同じ要素番号を共有する。重みを省略すると全要素の重みを 0 とする。

| 目的 | 呼び出し |
|---|---|
| 最大個数を優先し、その中で最小重み | `MatroidIntersection(a,b,w)` または `z.selected` |
| ちょうど k 個を選ぶ | `matroid_intersection_exact(a,b,k,w,opt)` |
| 全個数の最適重みを求める | `auto z = matroid_intersection_solve(a,b,w,opt);` の `z.slope[k]` |
| ちょうど k 個の解を復元する | `z.restore(k)` |
| 個数自由で最適化する | `z.best_size()` と `z.best()` |
| 最大個数の証明を得る | `z.complete` を確認し、`z.certificate`、`z.rank1`、`z.rank2` を使う |
| 交換グラフを確認する | `auto g = matroid_exchange_graph(a,b,I,opt);` の `g.adj` と `g.dot()` |

```cpp
MatroidIntersectionOptions opt;
opt.maximize = true;       // 大きいほど良い重み。既定値 false は最小化
opt.required = {0};        // 採用を必須とする要素番号
opt.forbidden = {1};       // 採用を禁止する要素番号
auto z = matroid_intersection_solve(a, b, w, opt);
if (z.feasible) {
    auto largest = z.selected; // 最大個数の中で重み最大
    auto best = *z.best();     // 個数を自由にして重み最大
}
```

- 必須要素の従属、必須と禁止の重複、必須数が `opt.limit` を超える場合は `feasible=false`。このとき `selected` は使わない。
- `slope` の長さは n+1。添字 k は必須分を含む総数。重みも必須分を含む。未到達の個数には値が入らない。`restore` と `best` は解がない場合に `std::nullopt` を返す。
- `opt.limit` を指定するとその個数で計算を打ち切る。`-1` が既定で、最大個数まで求める。`best()` は計算済みの範囲で最適化し、同点なら小さい個数を選ぶ。
- 最大性の証明には必須集合 F を縮約し、禁止要素を除いた集合 U を使う。X を `certificate` の集合とすると、どの共通独立集合も採用できる自由要素は X 内で高々 `rank1` 個、残りで高々 `rank2` 個。両ランクの和に必須数を足すと `max_size` に等しい。
- `g.dot()` は Graphviz の DOT 文字列。選択済み要素は四角、未選択は楕円、始点 S と終点 T はひし形。I には必須・禁止条件を満たす共通独立集合を渡す。

### 計算量と実装の選択

重み付き交差では重みを両マトロイドに分け、非負の交換コストを保ちながら Dijkstra 法で増加路を求める。最短路の中で辺数が最小のものを選ぶ。重みなしでは貪欲法と BFS を使う。旧 API の単発増大関数だけは前回のポテンシャルを持たないので、重み付きで Bellman–Ford 法を使う。

必須要素がない場合、台集合の大きさ n、最大共通独立集合サイズ r、各 set の時間 S、各 circuit の時間 C とすると、汎用版の時間は O((r+1)(S+n(C+r+B)))。B は重みなしで 1、重み付きで距離のビット数（最大 128）。交換グラフを明示するので空間は各マトロイドに加えて O(n(r+1))。全解は増加路の差分で保存する。

両方が `PartitionMatroid` なら左右のグループを頂点とする二部グラフに自動的に圧縮する。グループ数の合計を g として、必須判定後の時間は O((r+1)(n+gB))。各要素が辺となり、各グループの容量が選択できる辺数の上限となる。型を `AnyMatroid` で包んだ場合は汎用版を使う。

## 単一マトロイドの最適化と派生操作

| ファイル | 主な使い方 |
|---|---|
| [貪欲法](matroid-greedy.cpp) | `matroid_greedy(m,w,true,k)` で最大重みの k 要素、`matroid_basis(m,w,false)` で最小重み基 |
| [双対](dual-matroid.cpp) | `DualMatroid d(m);` で補集合が基を含むかを扱う |
| [切り詰め](matroid-truncation.cpp) | `TruncatedMatroid t(m,k);` で個数の上限を追加 |
| [縮約](matroid-contraction.cpp) | `ContractedMatroid c(m,{1,4});` で {1,4} を縮約。残りの要素は昇順に振り直す |
| [マトロイド和](matroid-union.cpp) | `MatroidUnion u(m,k);` で k 個の独立集合に分けられる集合を扱う |
| [マトロイド分割](matroid-partition.cpp) | `matroid_partition(m,k)` で k 組への最大割り当て。`minimum_matroid_partition(m)` は全要素を覆う最少分割 |

```cpp
GraphMatroid forest(3, {{0,1},{1,2},{0,2}});
auto z = matroid_partition(forest, 2);
assert(z.full);                // 三角形の 3 辺を 2 つの森林に分けられる
int group = z.part[0];         // 辺 0 の割り当て先
auto best = minimum_matroid_partition(forest);
assert(best && best->groups == 2);
```

異種の成分を使う場合は `matroid_partition(std::vector<AnyMatroid>{a,b})` のように書く。分割先ごとにマトロイドをコピーするため、組数が多い場合のメモリ使用量に注意する。

## 検証

`matroid/` から `python3 tests/verify.py` で全探索と回帰テストを実行できる。検証内容と追加コマンドは [tests/RESULTS.txt](tests/RESULTS.txt) に記載した。

## 参考資料

- [重み付きマトロイド交差の重み分割と最短路法（第 4.3 節）](https://www.or.uni-bonn.de/~held/combo/1415/lecturenotes/CombOpt.pdf)
- [マトロイド交差とマトロイド和（MIT 講義資料）](https://math.mit.edu/~goemans/18453S17/matroid-intersect-notes.pdf)
- [従来の交差実装が参照していた cplib-cpp](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_intersection.hpp.html)
