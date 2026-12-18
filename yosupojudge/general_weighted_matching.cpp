/*
  <General Weighted Matching>
    無向一般グラフの最大重みマッチングを求める．選んだ辺とその重みの和を出力する．

    [利用方法]
    頂点は 0 始まり．各辺を 1 回ずつ入力し，末尾の main() のように呼び出す．
    使用ライブラリ  graph/weighted-general-matching.cpp
    https://judge.yosupo.jp/problem/general_weighted_matching

    [関数の引数と返り値]
      main() → int  最大重みマッチングの辺数・重みと端点対を出力する．正常終了時は 0．
      weighted_general_matching_indices(int n, const vector<tuple<int, int, T>>& edges, bool max_cardinality = false) → vector<int>
        最大重みマッチングの辺番号列．max_cardinality が真なら辺数を最優先．
      weighted_general_matching(int n, const vector<tuple<int, int, T>>& edges, bool max_cardinality = false) → pair<T, vector<tuple<int, int, T>>>
        (重みの総和, 採用辺の列)．max_cardinality が真なら辺数を最優先．

    WeightedGeneralMatchingSolver
      WeightedGeneralMatchingSolver(int n_)  指定された頂点数で辺のないグラフを作る．
      set_weight(int u, int v, long long w) → void  辺 (u,v) の候補重み w を登録する．
      dist(const Edge& e) → long long  辺 e の双対制約の余裕．
      update_slack(int u, int x) → void  頂点 u から x へ張る辺で最小の余裕を更新する．
      set_slack(int x) → void  x に対する最小の余裕を与える頂点を探す．
      q_push(int x) → void  x に含まれる元の頂点を探索キューに積む．
      set_st(int x, int b) → void  x とその内側の所属先を b にする．
      get_pr(int b, int xr) → int  花 b で xr に到達する偶数長側の位置．必要なら順を反転する．
      set_match(int u, int v) → void  花の内部も展開して u の相手を v 側に設定する．
      augment(int u, int v) → void  u,v を結ぶ増加路上のマッチングを反転する．
      get_lca(int u, int v) → int  交互木上の u,v の共通祖先．別の木なら 0．
      add_blossom(int u, int lca, int v) → void  奇閉路を縮約して花を作る．
      expand_blossom(int b) → void  花を展開して探索状態を復元する．
      on_found_edge(const Edge& e) → bool  余裕 0 の辺を処理し，増加路が見つかったかを返す．
      matching() → bool  交互木を伸ばし双対変数を更新してマッチングを増やせたか．
      solve() → vector<int>  最適マッチングの相手を頂点順に並べた列．未対応は −1．
*/

/*
  <一般グラフの最大重みマッチング (Edmonds の重み付き花アルゴリズム, O(N^3))>
    - 二部グラフとは限らない無向グラフで，重みの和が最大のマッチングを 1 つ求め，その辺集合を返す
    - 主双対法: 頂点と花に双対変数を持ち，等号が成り立つ辺 (tight な辺) だけで交互森を育てる．
      増加路が見つかれば増加，奇閉路なら花として縮約，見つからなければ双対変数を動かす．
      奇頂点側の花の双対変数が 0 になったら花を展開する．
    - 各頂点への最小の余裕 (slack) を持つことで，1 回の増加あたり O(N^2)，全体で O(N^3)

    [実装/関数]
        辺は (u, v, w) の列 edges で与える (頂点は 0..n-1，w は整数)．
        - pair<T, vector<tuple<int,int,T>>> weighted_general_matching(int n, edges, bool max_cardinality = false)
            : (重みの和, マッチングの辺の列) を返す．辺は edges の要素をそのまま，edges の添字の昇順に並べる．
        - vector<int> weighted_general_matching_indices(int n, edges, bool max_cardinality = false)
            : 同じマッチングを edges での添字の昇順で返す．
        - max_cardinality = false : 重みの和が最大のマッチング (辺の本数は問わない)．
            重みが 0 以下の辺は使わない (使っても和は増えない)．
        - max_cardinality = true  : 辺の本数が最大のマッチングのうち，重みの和が最大のもの．
            負の重みも可．完全マッチングがあればその中で重み最大になる．
            最小重み完全マッチングは，重みの符号を反転して呼び，和の符号を戻す．

    [計算時間]
        - O(N^3)，メモリ O(N^2)  (辺の本数によらない．隣接行列を使う)
        - 手元 (GCC -O2) で N = 500 の完全グラフ・重み 1..10^6 が約 0.3 秒

    [備考]
        - 自己ループは無視する．多重辺は重みが最大の 1 本だけを考える (同じ重みなら添字が小さい方)．
        - 重みは整数に限る (内部で 2 倍して双対変数を整数に保つ)．
          通常は |w| <= 10^17，max_cardinality = true では (N/2+2)(wmax-wmin+1) <= 10^17 であること．
        - 全辺の重みが等しければ，重みなしの最大マッチング (general-matching.cpp) と同じ本数になる．
        - 二部グラフならハンガリアン法・最小費用流でもよい．N <= 20 程度なら bitmask DP が簡単．

    [参照]
        - J. Edmonds, "Maximum matching and a polyhedron with 0,1-vertices" (1965)
        - H. N. Gabow, "Implementation of algorithms for maximum matching on nonbipartite graphs" (1974)
        - https://uoj.ac/problem/81 で広く使われている O(N^3) 実装の構成に沿って書いた

    [verified at]
        - https://judge.yosupo.jp/problem/general_weighted_matching
          (提出と判定の記録: tests/weighted-general-matching-verification/RESULTS.txt)
        - ローカル: tests/weighted-general-matching-test.cpp (bitmask DP・ハンガリアン法・networkx と比較)

    [使用例]
        vector<tuple<int,int,long long>> edges = {{0,1,5},{1,2,4},{2,3,5},{0,3,1}};
        auto [weight, M] = weighted_general_matching(4, edges);       // weight = 10, M = {(0,1,5),(2,3,5)}
        auto [w2, P] = weighted_general_matching(4, edges, true);     // 本数最大 (2 本) の中で重み最大
*/

#include <algorithm>
#include <cassert>
#include <deque>
#include <limits>
#include <tuple>
#include <utility>
#include <vector>

struct WeightedGeneralMatchingSolver {
    // 頂点は内部で 1..n．n+1..nx は花．辺 (u, v) は常に元の頂点の組を持つ．
    struct Edge {
        int u = 0, v = 0;
        long long w = 0;  // 0 なら辺なし
    };
    static constexpr long long INF = std::numeric_limits<long long>::max() / 4;

    int n, nx;
    std::vector<std::vector<Edge>> g;
    std::vector<long long> lab;  // 双対変数の 2 倍 (頂点) / 花の双対変数の 2 倍
    std::vector<int> match, slack, st, pa, S, vis;  // S: 0 = 偶 (外), 1 = 奇 (内), -1 = ラベルなし
    std::vector<std::vector<int>> flower_from, flower;
    std::deque<int> q;
    int vis_t = 0;

    explicit WeightedGeneralMatchingSolver(int n_) : n(n_), nx(n_) {
        int size = 2 * n + 1;
        g.assign(size, std::vector<Edge>(size));
        for (int u = 1; u <= n; ++u)
            for (int v = 1; v <= n; ++v) g[u][v] = Edge{u, v, 0};
        lab.assign(size, 0);
        match.assign(size, 0), slack.assign(size, 0), st.assign(size, 0);
        pa.assign(size, 0), S.assign(size, -1), vis.assign(size, 0);
        flower_from.assign(size, std::vector<int>(n + 1, 0));
        flower.assign(size, {});
    }

    // 1-indexed．w > 0 の辺だけを持つ．多重辺は重い方を残す．
    void set_weight(int u, int v, long long w) {
        if (u != v && w > g[u][v].w) g[u][v].w = g[v][u].w = w;
    }

    // 辺の余裕 (双対の制約の左辺 - 右辺) の 2 倍．w > 0 の辺だけに使う．
    // 花の行には元の辺の写ししか入れないので，e.w は元の頂点対の重みに等しい．
    long long dist(const Edge& e) const { return lab[e.u] + lab[e.v] - e.w * 2; }

    void update_slack(int u, int x) {
        if (!slack[x] || dist(g[u][x]) < dist(g[slack[x]][x])) slack[x] = u;
    }
    void set_slack(int x) {
        // g[x][u] は g[u][x] と同じ辺の逆向き (行を順に読む方が速い)
        slack[x] = 0;
        long long best = 0;
        for (int u = 1; u <= n; ++u) {
            if (g[x][u].w <= 0 || st[u] == x || S[st[u]] != 0) continue;
            long long d = dist(g[x][u]);
            if (!slack[x] || d < best) slack[x] = u, best = d;
        }
    }
    void q_push(int x) {
        if (x <= n) q.push_back(x);
        else for (int c : flower[x]) q_push(c);
    }
    void set_st(int x, int b) {
        st[x] = b;
        if (x > n) for (int c : flower[x]) set_st(c, b);
    }
    // 花 b の中で xr が偶数番目に来るよう向きを揃え，その位置を返す
    int get_pr(int b, int xr) {
        int pr = int(std::find(flower[b].begin(), flower[b].end(), xr) - flower[b].begin());
        if (pr % 2 == 1) {
            std::reverse(flower[b].begin() + 1, flower[b].end());
            return int(flower[b].size()) - pr;
        }
        return pr;
    }
    void set_match(int u, int v) {
        match[u] = g[u][v].v;
        if (u <= n) return;
        Edge e = g[u][v];
        int xr = flower_from[u][e.u], pr = get_pr(u, xr);
        for (int i = 0; i < pr; ++i) set_match(flower[u][i], flower[u][i ^ 1]);
        set_match(xr, v);
        std::rotate(flower[u].begin(), flower[u].begin() + pr, flower[u].end());
    }
    void augment(int u, int v) {
        while (true) {
            int xnv = st[match[u]];
            set_match(u, v);
            if (!xnv) return;
            set_match(xnv, st[pa[xnv]]);
            u = st[pa[xnv]], v = xnv;
        }
    }
    int get_lca(int u, int v) {
        for (++vis_t; u || v; std::swap(u, v)) {
            if (u == 0) continue;
            if (vis[u] == vis_t) return u;
            vis[u] = vis_t;
            u = st[match[u]];
            if (u) u = st[pa[u]];
        }
        return 0;
    }
    void add_blossom(int u, int lca, int v) {
        int b = n + 1;
        while (b <= nx && st[b]) ++b;
        if (b > nx) ++nx;
        lab[b] = 0, S[b] = 0;
        match[b] = match[lca];
        flower[b].assign(1, lca);
        for (int x = u, y; x != lca; x = st[pa[y]])
            flower[b].push_back(x), flower[b].push_back(y = st[match[x]]), q_push(y);
        std::reverse(flower[b].begin() + 1, flower[b].end());
        for (int x = v, y; x != lca; x = st[pa[y]])
            flower[b].push_back(x), flower[b].push_back(y = st[match[x]]), q_push(y);
        set_st(b, b);
        for (int x = 1; x <= nx; ++x) g[b][x].w = g[x][b].w = 0;
        for (int x = 1; x <= n; ++x) flower_from[b][x] = 0;
        for (int xs : flower[b]) {
            for (int x = 1; x <= nx; ++x)
                if (g[xs][x].w > 0 && (g[b][x].w == 0 || dist(g[xs][x]) < dist(g[b][x])))
                    g[b][x] = g[xs][x], g[x][b] = g[x][xs];
            for (int x = 1; x <= n; ++x)
                if (flower_from[xs][x]) flower_from[b][x] = xs;
        }
        set_slack(b);
    }
    void expand_blossom(int b) {  // S[b] == 1 で双対変数が 0 になった花
        for (int c : flower[b]) set_st(c, c);
        int xr = flower_from[b][g[b][pa[b]].u], pr = get_pr(b, xr);
        for (int i = 0; i < pr; i += 2) {
            int xs = flower[b][i], xns = flower[b][i + 1];
            pa[xs] = g[xns][xs].u;
            S[xs] = 1, S[xns] = 0;
            slack[xs] = 0, set_slack(xns);
            q_push(xns);
        }
        S[xr] = 1, pa[xr] = pa[b];
        for (int i = pr + 1; i < int(flower[b].size()); ++i) {
            int xs = flower[b][i];
            S[xs] = -1, set_slack(xs);
        }
        st[b] = 0;
    }
    bool on_found_edge(const Edge& e) {
        int u = st[e.u], v = st[e.v];
        if (S[v] == -1) {
            pa[v] = e.u, S[v] = 1;
            int nu = st[match[v]];
            slack[v] = slack[nu] = 0;
            S[nu] = 0, q_push(nu);
        } else if (S[v] == 0) {
            int lca = get_lca(u, v);
            if (!lca) return augment(u, v), augment(v, u), true;
            add_blossom(u, lca, v);
        }
        return false;
    }
    // 1 回増加できれば true．最大重みに達したら false．
    bool matching() {
        for (int x = 1; x <= nx; ++x) S[x] = -1, slack[x] = 0;
        q.clear();
        for (int x = 1; x <= nx; ++x)
            if (st[x] == x && !match[x]) pa[x] = 0, S[x] = 0, q_push(x);
        if (q.empty()) return false;
        while (true) {
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                if (S[st[u]] == 1) continue;
                for (int v = 1; v <= n; ++v) {
                    if (g[u][v].w > 0 && st[u] != st[v]) {
                        if (dist(g[u][v]) == 0) {
                            if (on_found_edge(g[u][v])) return true;
                        } else update_slack(u, st[v]);
                    }
                }
            }
            long long d = INF;
            for (int b = n + 1; b <= nx; ++b)
                if (st[b] == b && S[b] == 1) d = std::min(d, lab[b] / 2);
            for (int x = 1; x <= nx; ++x) {
                if (st[x] != x || !slack[x]) continue;
                if (S[x] == -1) d = std::min(d, dist(g[slack[x]][x]));
                else if (S[x] == 0) d = std::min(d, dist(g[slack[x]][x]) / 2);
            }
            for (int u = 1; u <= n; ++u) {
                if (S[st[u]] == 0) {
                    if (lab[u] <= d) return false;  // 自由頂点の双対変数が 0 に達する
                    lab[u] -= d;
                } else if (S[st[u]] == 1) lab[u] += d;
            }
            for (int b = n + 1; b <= nx; ++b) {
                if (st[b] != b) continue;
                if (S[b] == 0) lab[b] += d * 2;
                else if (S[b] == 1) lab[b] -= d * 2;
            }
            q.clear();
            for (int x = 1; x <= nx; ++x)
                if (st[x] == x && slack[x] && st[slack[x]] != x && dist(g[slack[x]][x]) == 0)
                    if (on_found_edge(g[slack[x]][x])) return true;
            for (int b = n + 1; b <= nx; ++b)
                if (st[b] == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);
        }
    }
    // 戻り値: mate (0-indexed, いなければ -1)
    std::vector<int> solve() {
        long long w_max = 0;
        for (int u = 0; u <= n; ++u) st[u] = u;
        for (int u = 1; u <= n; ++u) {
            flower_from[u][u] = u;
            for (int v = 1; v <= n; ++v) w_max = std::max(w_max, g[u][v].w);
        }
        for (int u = 1; u <= n; ++u) lab[u] = w_max;
        while (matching()) {}
        std::vector<int> mate(n, -1);
        for (int u = 1; u <= n; ++u)
            if (match[u]) mate[u - 1] = match[u] - 1;
        return mate;
    }
};

template <class T>
std::vector<int> weighted_general_matching_indices(int n, const std::vector<std::tuple<int, int, T>>& edges,
                                                   bool max_cardinality = false) {
    int m = int(edges.size());
    // 各頂点対で使う辺 (重み最大，同じなら添字最小)
    std::vector<std::vector<int>> best(n, std::vector<int>(n, -1));
    long long wmin = 0, wmax = 0;
    bool any = false;
    for (int i = 0; i < m; ++i) {
        auto [u, v, w] = edges[i];
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (u == v) continue;
        int& b = best[u][v];
        if (b == -1 || std::get<2>(edges[b]) < w) b = best[v][u] = i;
        long long x = (long long)w;
        if (!any) wmin = wmax = x, any = true;
        wmin = std::min(wmin, x), wmax = std::max(wmax, x);
    }
    // 本数を優先する場合: 重みを 1..R にずらし，さらに 1 本あたり C (> どの本数での重みの和) を足す
    long long range = wmax - wmin + 1, bonus = 0;
    if (max_cardinality && any) {
        assert((long double)(n / 2 + 2) * (long double)range <= 1e17L);
        bonus = (long long)(n / 2) * range + 1;
    }
    WeightedGeneralMatchingSolver solver(n);
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v) {
            int i = best[u][v];
            if (i < 0) continue;
            long long w = (long long)std::get<2>(edges[i]);
            solver.set_weight(u + 1, v + 1, max_cardinality ? w - wmin + 1 + bonus : w);
        }
    std::vector<int> mate = solver.solve(), result;
    for (int u = 0; u < n; ++u)
        if (mate[u] > u) result.push_back(best[u][mate[u]]);
    std::sort(result.begin(), result.end());
    return result;
}

template <class T>
std::pair<T, std::vector<std::tuple<int, int, T>>> weighted_general_matching(
    int n, const std::vector<std::tuple<int, int, T>>& edges, bool max_cardinality = false) {
    std::pair<T, std::vector<std::tuple<int, int, T>>> result{T(0), {}};
    for (int i : weighted_general_matching_indices(n, edges, max_cardinality)) {
        result.first += std::get<2>(edges[i]);
        result.second.push_back(edges[i]);
    }
    return result;
}

#include <cstdio>
int main() {
    int n, m;
    if (std::scanf("%d %d", &n, &m) != 2) return 0;
    std::vector<std::tuple<int, int, long long>> edges(m);
    for (auto& [u, v, w] : edges) std::scanf("%d %d %lld", &u, &v, &w);
    auto [weight, matching] = weighted_general_matching(n, edges);
    std::printf("%d %lld\n", (int)matching.size(), weight);
    for (auto [u, v, w] : matching) std::printf("%d %d\n", u, v);
}
