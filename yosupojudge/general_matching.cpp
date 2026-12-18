/*
  <Matching on General Graph>
    無向一般グラフの最大マッチングを求める．辺数を最大化し，選んだ辺を端点の組で返す．

    [利用方法]
    頂点は 0 始まり．各辺を 1 回ずつ入力し，末尾の main() のように呼び出す．
    使用ライブラリ  graph/general-matching.cpp
    https://judge.yosupo.jp/problem/general_matching

    [関数の引数と返り値]
      main() → int  最大マッチングの辺数と端点対を出力する．正常終了時は 0．
      general_matching_mate(int n, const vector<pair<int, int>>& edges) → vector<int>
        頂点ごとの最大マッチングの相手．未対応は −1．
      general_matching_indices(int n, const vector<pair<int, int>>& edges) → vector<int>
        n 頂点の最大マッチングに使う edges の添字列．
      general_matching(int n, const vector<pair<int, int>>& edges) → vector<pair<int, int>>
        最大マッチングの端点対の列．

    GeneralMatchingSolver
      GeneralMatchingSolver(int n_)  指定された頂点数で辺のないグラフを作る．
      add_edge(int u, int v) → void  無向辺 (u,v) を追加する．
      lca(int a, int b) → int  交互木上で a,b の属する花の共通基点．
      mark_path(int v, int b, int child) → void  v から基点 b までを花に含め親を付け替える．
      find_path(int root) → int  root から増加路を探し，終点または失敗時に −1 を返す．
      solve() → void  増加路を反転し，最大マッチングの相手を mate に保存する．
*/

/*
  <一般グラフの最大マッチング (Edmonds の花アルゴリズム)>
    - 二部グラフとは限らない無向グラフについて，最大マッチング (端点を共有しない辺の集合のうち，
      辺の本数が最大のもの) を 1 つ求め，その辺集合を返す
    - 奇数長の閉路 (花, blossom) を 1 点に縮約しながら，BFS で増加路を探す

    [実装/関数]
        - vector<pair<int,int>> general_matching(int n, const vector<pair<int,int>>& edges)
            : 頂点 0..n-1，辺集合 edges の無向グラフの最大マッチングを返す．
              返す各辺は edges に与えた (u, v) をそのままの向きで並べたもの (edges の添字の昇順)．
              返り値の size() が最大マッチングの大きさ．
        - vector<int> general_matching_indices(int n, const vector<pair<int,int>>& edges)
            : 同じ最大マッチングを，edges での添字の昇順の列として返す．
              重みや元の辺番号を使いたいときはこちら．
        - vector<int> general_matching_mate(int n, const vector<pair<int,int>>& edges)
            : mate[v] = v とマッチした頂点 (マッチしていなければ -1) を返す．

    [計算時間]
        - O(N^3 + NM)  (N = 頂点数, M = 辺数)
        - 手元 (GCC -O2) では N = 500 の完全グラフ (M = 124750) で 0.02 秒以下
          (貪欲な初期マッチングを外しても 0.02 秒程度)

    [備考]
        - 自己ループ (u == v) は無視する．多重辺があってもよい (返すのはそのうち 1 本)．
        - 二部グラフなら Hopcroft-Karp (O(M√N)) の方が速い．
        - 最大「重み」マッチングではない (辺の本数を最大化する)．
        - 自由頂点から増加路が見つからなければ，以後の増加でも見つからない (Edmonds) ので，
          各頂点から 1 回ずつ探せば十分である．

    [参照]
        - J. Edmonds, "Paths, trees, and flowers" (1965)
        - https://cp-algorithms.com/graph/Edmonds_matching.html

    [verified at]
        - https://judge.yosupo.jp/problem/general_matching
          (提出と判定の記録: tests/general-matching-verification/RESULTS.txt)
        - ローカル: tests/general-matching-test.cpp (厳密解・Tutte 行列の階数と比較)

    [使用例]
        vector<pair<int,int>> edges = {{0,1},{1,2},{2,0},{2,3},{3,4}};
        auto M = general_matching(5, edges);  // 例: {(0,1), (2,3)} などの 2 本
        for (auto [u, v] : M) cout << u << " " << v << "\n";
*/

#include <numeric>
#include <utility>
#include <vector>

struct GeneralMatchingSolver {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<int> mate, par, base, que, seen;
    std::vector<char> used, blossom;
    int stamp = 0;

    GeneralMatchingSolver(int n_) : n(n_), adj(n_), mate(n_, -1), seen(n_, 0) {}

    void add_edge(int u, int v) {
        if (u == v) return;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // 交互木の中で a と b の花の共通の祖先 (の底) を求める
    int lca(int a, int b) {
        ++stamp;
        while (true) {
            a = base[a];
            seen[a] = stamp;
            if (mate[a] == -1) break;  // 根に着いた
            a = par[mate[a]];
        }
        while (true) {
            b = base[b];
            if (seen[b] == stamp) return b;
            b = par[mate[b]];
        }
    }

    // v から花の底 b までの道の頂点に印を付け，par を花の向きに付け替える
    void mark_path(int v, int b, int child) {
        while (base[v] != b) {
            blossom[base[v]] = blossom[base[mate[v]]] = 1;
            par[v] = child;
            child = mate[v];
            v = par[mate[v]];
        }
    }

    // root を根とする交互木を BFS で育て，増加路の終点 (自由頂点) を返す．無ければ -1
    int find_path(int root) {
        used.assign(n, 0);
        par.assign(n, -1);
        base.resize(n);
        std::iota(base.begin(), base.end(), 0);
        que.assign(1, root);
        used[root] = 1;
        for (size_t head = 0; head < que.size(); ++head) {
            int v = que[head];
            for (int to : adj[v]) {
                if (base[v] == base[to] || mate[v] == to) continue;
                if (to == root || (mate[to] != -1 && par[mate[to]] != -1)) {
                    // to も偶頂点: 奇閉路ができたので縮約する
                    int cur = lca(v, to);
                    blossom.assign(n, 0);
                    mark_path(v, cur, to);
                    mark_path(to, cur, v);
                    for (int i = 0; i < n; ++i) {
                        if (!blossom[base[i]]) continue;
                        base[i] = cur;
                        if (!used[i]) used[i] = 1, que.push_back(i);
                    }
                } else if (par[to] == -1) {
                    par[to] = v;
                    if (mate[to] == -1) return to;
                    used[mate[to]] = 1;
                    que.push_back(mate[to]);
                }
            }
        }
        return -1;
    }

    void solve() {
        // 貪欲に初期マッチングを作っておく (結果は変わらず，探索回数が減る)
        for (int v = 0; v < n; ++v) {
            if (mate[v] != -1) continue;
            for (int to : adj[v]) {
                if (mate[to] == -1) { mate[v] = to, mate[to] = v; break; }
            }
        }
        for (int root = 0; root < n; ++root) {
            if (mate[root] != -1) continue;
            int v = find_path(root);
            while (v != -1) {  // 増加路に沿ってマッチングを反転する
                int pv = par[v], next = mate[pv];
                mate[v] = pv, mate[pv] = v;
                v = next;
            }
        }
    }
};

std::vector<int> general_matching_mate(int n, const std::vector<std::pair<int, int>>& edges) {
    GeneralMatchingSolver solver(n);
    for (auto [u, v] : edges) solver.add_edge(u, v);
    solver.solve();
    return solver.mate;
}

std::vector<int> general_matching_indices(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<int> mate = general_matching_mate(n, edges), taken(n, 0), result;
    for (int i = 0; i < (int)edges.size(); ++i) {
        auto [u, v] = edges[i];
        if (u != v && mate[u] == v && !taken[u]) {  // 多重辺は最初の 1 本だけ採用
            taken[u] = taken[v] = 1;
            result.push_back(i);
        }
    }
    return result;
}

std::vector<std::pair<int, int>> general_matching(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<std::pair<int, int>> result;
    for (int i : general_matching_indices(n, edges)) result.push_back(edges[i]);
    return result;
}

#include <cstdio>
int main() {
    int n, m;
    if (std::scanf("%d %d", &n, &m) != 2) return 0;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::scanf("%d %d", &u, &v);
    auto matching = general_matching(n, edges);
    std::printf("%d\n", (int)matching.size());
    for (auto [u, v] : matching) std::printf("%d %d\n", u, v);
}
