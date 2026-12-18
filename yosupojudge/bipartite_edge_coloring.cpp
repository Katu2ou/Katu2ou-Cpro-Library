/*
  <Edge Coloring of Bipartite Graph>
    二部グラフの辺を，同じ頂点の辺が異なる色となるように彩色する．必要な色数は最大次数に等しい．

    [利用方法]
    EdgeColoringOfBipartiteGraph に左右の頂点を登録する．solve() は色数と入力順の色番号を返す．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/graph/edge_coloring_of_bipartite_graph/bipartite_edge_coloring.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/bipartite_edge_coloring

    [関数の引数と返り値]
      main() → int  必要な色数と各辺の色番号を出力する．正常終了時は 0．

    suisen::BipartiteMatching
      BipartiteMatching()  既定の初期状態を作る．
      BipartiteMatching(int n, int m)  左 n 頂点，右 m 頂点の二部グラフを作る．
      add_edge(int fr, int to) → void  左 fr と右 to を結ぶ．
      solve() → int  最大マッチングの辺数を返し対応を保存する．
      bfs()（solve 内） → bool  未対応頂点から層を作り，増加路の候補があるかを返す．
      dfs(auto dfs, const int r)（solve 内） → bool  右頂点 r から増加路をたどり対応を更新できたか．
      max_matching() → vector<pair<int, int>>  最大マッチングの (左頂点, 右頂点) の列．
      min_edge_cover() → vector<pair<int, int>>  最小辺被覆をなす辺の列．
      min_vertex_cover() → vector<int>  最小頂点被覆の頂点列．右頂点番号には左の頂点数を加える．
      max_independent_set() → vector<int>  最大独立集合の頂点列．右頂点は左頂点の後に続けて番号を付ける．
      left_size() → int  左側の頂点数．
      right_size() → int  右側の頂点数．
      size() → pair<int, int>  (左頂点数, 右頂点数)．
      right(int l) → int  左頂点 l と対応する右頂点．未対応なら ABSENT．
      left(int r) → int  右頂点 r と対応する左頂点．未対応なら ABSENT．
      graph() → auto  左から右への隣接リスト．
      reversed_graph() → vector<vector<int>>  右から左への隣接リスト．

    suisen::EdgeColoringOfBipartiteGraph
      EdgeColoringOfBipartiteGraph(int l = 0, int r = 0)  左 l 頂点，右 r 頂点を用意する．
      add_edge(int u, int v) → void  左 u と右 v を結ぶ辺を追加する．
      solve() → pair<int, vector<int>>  (必要色数, 辺の追加順の色番号列)．
      solve_regular(const int n, const int k, const vector<pair<int, int>>& edges, const int color_offset = 0) → vector<int>
        両側 n 頂点の k 正則グラフを color_offset から彩色した結果．
      dfs(auto dfs, int u, int id)（solve_regular 内） → void  頂点 u から未処理辺をたどり交互に辺を振り分ける．
      contract(const vector<int>& deg, const int k) → pair<int, vector<int>>
        次数 deg を基に上限 k まで頂点をまとめた (頂点数, 縮約先の列)．

    atcoder::dsu
      dsu()  既定の初期状態を作る．
      dsu(int n)  n 個の独立な集合を作る．
      merge(int a, int b) → int  a,b を含む集合を併合し代表を返す．
      same(int a, int b) → bool  a,b が同じ集合か．
      leader(int a) → int  a の属する集合の代表．探索した経路を圧縮する．
      size(int a) → int  a が属する集合の要素数．
      groups() → vector<vector<int>>  連結成分ごとの要素列．
      _leader(int a) → int  a の属する集合の代表．探索した経路を圧縮する．
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/graph/edge_coloring_of_bipartite_graph.hpp
#ifndef SUISEN_EDGE_COLORING_OF_BIPARTITE_GRAPH
#define SUISEN_EDGE_COLORING_OF_BIPARTITE_GRAPH

#include <algorithm>
#include <array>
#include <cassert>
#include <queue>
#include <utility>

// acl/atcoder/dsu

// acl/atcoder/dsu.hpp
#ifndef ATCODER_DSU_HPP
#define ATCODER_DSU_HPP 1

#include <algorithm>
#include <cassert>
#include <vector>

namespace atcoder {

// Implement (union by size) + (path compression)
// Reference:
// Zvi Galil and Giuseppe F. Italiano,
// Data structures and algorithms for disjoint set union problems
struct dsu {
  public:
    dsu() : _n(0) {}
    explicit dsu(int n) : _n(n), parent_or_size(n, -1) {}

    int merge(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        int x = leader(a), y = leader(b);
        if (x == y) return x;
        if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;
        return x;
    }

    bool same(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        return leader(a) == leader(b);
    }

    int leader(int a) {
        assert(0 <= a && a < _n);
        return _leader(a);
    }

    int size(int a) {
        assert(0 <= a && a < _n);
        return -parent_or_size[leader(a)];
    }

    std::vector<std::vector<int>> groups() {
        std::vector<int> leader_buf(_n), group_size(_n);
        for (int i = 0; i < _n; i++) {
            leader_buf[i] = leader(i);
            group_size[leader_buf[i]]++;
        }
        std::vector<std::vector<int>> result(_n);
        for (int i = 0; i < _n; i++) {
            result[i].reserve(group_size[i]);
        }
        for (int i = 0; i < _n; i++) {
            result[leader_buf[i]].push_back(i);
        }
        result.erase(
            std::remove_if(result.begin(), result.end(),
                           [&](const std::vector<int>& v) { return v.empty(); }),
            result.end());
        return result;
    }

  private:
    int _n;
    // root node: -1 * component size
    // otherwise: parent
    std::vector<int> parent_or_size;

    int _leader(int a) {
        if (parent_or_size[a] < 0) return a;
        return parent_or_size[a] = _leader(parent_or_size[a]);
    }
};

}  // namespace atcoder

#endif  // ATCODER_DSU_HPP

// suisen/library/graph/bipartite_matching.hpp
#ifndef SUISEN_BIPARTITE_MATCHING
#define SUISEN_BIPARTITE_MATCHING

#include <algorithm>
#include <cassert>
#include <deque>
#include <random>
#include <utility>
#include <vector>

namespace suisen {
    struct BipartiteMatching {
        static constexpr int ABSENT = -1;

        BipartiteMatching() = default;
        BipartiteMatching(int n, int m) : _n(n), _m(m), _to_r(_n, ABSENT), _to_l(_m, ABSENT), _g(n + m) {}

        void add_edge(int fr, int to) {
            _g[fr].push_back(to), _f = -1;
        }

        // template <bool shuffle = true>
        // int solve_heuristics() {
        //     if (_f >= 0) return _f;

        //     static std::mt19937 rng(std::random_device{}());
        //     if constexpr (shuffle) for (auto& adj : _g) std::shuffle(adj.begin(), adj.end(), rng);

        //     std::vector<int8_t> vis(_n, false);

        //     auto dfs = [&, this](auto dfs, int u) -> bool {
        //         if (std::exchange(vis[u], true)) return false;
        //         for (int v : _g[u]) if (_to_l[v] == ABSENT) return _to_r[u] = v, _to_l[v] = u, true;
        //         for (int v : _g[u]) if (dfs(dfs, _to_l[v])) return _to_r[u] = v, _to_l[v] = u, true;
        //         return false;
        //     };

        //     for (bool upd = true; std::exchange(upd, false);) {
        //         vis.assign(_n, false);
        //         for (int i = 0; i < _n; ++i) if (_to_r[i] == ABSENT) upd |= dfs(dfs, i);
        //     }

        //     return _f = _n - std::count(_to_r.begin(), _to_r.end(), ABSENT);
        // }

        int solve() {
            if (_f >= 0) return _f;
            const auto h = reversed_graph();

            std::vector<int> level(_n + _m), iter(_n + _m);
            std::deque<int> que;
            auto bfs = [&] {
                for (int i = 0; i < _n; ++i) {
                    if (_to_r[i] == ABSENT) level[i] = 0, que.push_back(i);
                    else level[i] = -1;
                }
                std::fill(level.begin() + _n, level.end(), -1);
                bool ok = false;
                while (not que.empty()) {
                    const int l = que.front();
                    que.pop_front();
                    for (int r : _g[l]) if (_to_r[l] != r and level[_n + r] < 0) {
                        const int nl = _to_l[r];
                        level[_n + r] = level[l] + 1;
                        if (nl == ABSENT) ok = true;
                        else if (level[nl] < 0) level[nl] = level[l] + 2, que.push_back(nl);
                    }
                }
                return ok;
            };
            auto dfs = [&](auto dfs, const int r) -> bool {
                const int level_v = level[_n + r];
                if (level_v < 0) return false;
                const int dr = h[r].size();
                for (int &i = iter[_n + r]; i < dr; ++i) {
                    const int l = h[r][i];
                    if (level_v <= level[l] or _to_l[r] == l or iter[l] > _m) continue;
                    if (int nr = _to_r[l]; nr == ABSENT) {
                        iter[l] = _m + 1, level[l] = _n + _m;
                        _to_r[l] = r, _to_l[r] = l;
                        return true;
                    } else if (iter[l] <= nr) {
                        iter[l] = nr + 1;
                        if (level[l] > level[_n + nr] and dfs(dfs, nr)) {
                            _to_r[l] = r, _to_l[r] = l;
                            return true;
                        }
                        iter[l] = _m + 1, level[l] = _n + _m;
                    }
                }
                return level[_n + r] = _n + _m, false;
            };
            for (_f = 0; bfs();) {
                std::fill(iter.begin(), iter.end(), 0);
                for (int j = 0; j < _m; ++j) if (_to_l[j] == ABSENT) _f += dfs(dfs, j);
            }
            return _f;
        }

        std::vector<std::pair<int, int>> max_matching() {
            if (_f < 0) solve();
            std::vector<std::pair<int, int>> res;
            res.reserve(_f);
            for (int i = 0; i < _n; ++i) if (_to_r[i] != ABSENT) res.emplace_back(i, _to_r[i]);
            return res;
        }

        std::vector<std::pair<int, int>> min_edge_cover() {
            auto res = max_matching();
            std::vector<bool> vl(_n, false), vr(_n, false);
            for (const auto& [u, v] : res) vl[u] = vr[v] = true;
            for (int u = 0; u < _n; ++u) for (int v : _g[u]) if (not (vl[u] and vr[v])) {
                vl[u] = vr[v] = true;
                res.emplace_back(u, v);
            }
            return res;
        }

        std::vector<int> min_vertex_cover() {
            if (_f < 0) solve();
            std::vector<std::vector<int>> g(_n + _m);
            std::vector<bool> cl(_n, true), cr(_m, false);
            for (int u = 0; u < _n; ++u) for (int v : _g[u]) {
                if (_to_r[u] == v) {
                    g[v + _n].push_back(u);
                    cl[u] = false;
                } else {
                    g[u].push_back(v + _n);
                }
            }
            std::vector<bool> vis(_n + _m, false);
            std::deque<int> dq;
            for (int i = 0; i < _n; ++i) if (cl[i]) {
                dq.push_back(i);
                vis[i] = true;
            }
            while (dq.size()) {
                int u = dq.front();
                dq.pop_front();
                for (int v : g[u]) {
                    if (vis[v]) continue;
                    vis[v] = true;
                    (v < _n ? cl[v] : cr[v - _n]) = true;
                    dq.push_back(v);
                }
            }
            std::vector<int> res;
            for (int i = 0; i < _n; ++i) if (not cl[i]) res.push_back(i);
            for (int i = 0; i < _m; ++i) if (cr[i]) res.push_back(_n + i);
            return res;
        }

        std::vector<int> max_independent_set() {
            std::vector<bool> use(_n + _m, true);
            for (int v : min_vertex_cover()) use[v] = false;
            std::vector<int> res;
            for (int i = 0; i < _n + _m; ++i) if (use[i]) res.push_back(i);
            return res;
        }

        int left_size() const { return _n; }
        int right_size() const { return _m; }
        std::pair<int, int> size() const { return { _n, _m }; }

        int right(int l) const { assert(_f >= 0); return _to_r[l]; }
        int left(int r) const { assert(_f >= 0); return _to_l[r]; }

        const auto graph() const { return _g; }

        std::vector<std::vector<int>> reversed_graph() const {
            std::vector<std::vector<int>> h(_m);
            for (int i = 0; i < _n; ++i) for (int j : _g[i]) h[j].push_back(i);
            return h;
        }

    private:
        int _n, _m;
        std::vector<int> _to_r, _to_l;
        std::vector<std::vector<int>> _g;
        int _f = 0;
    };

} // namespace suisen

#endif // SUISEN_BIPARTITE_MATCHING

namespace suisen {
    struct EdgeColoringOfBipartiteGraph {
        EdgeColoringOfBipartiteGraph(int l = 0, int r = 0) : l(l), r(r) {}
        void add_edge(int u, int v) {
            assert(0 <= u and u < l);
            assert(0 <= v and v < r);
            edges.emplace_back(u, v);
        }

        std::pair<int, std::vector<int>> solve() {
            if (edges.empty()) return {};
            std::vector<int> degl(l), degr(r);
            for (const auto& [u, v] : edges) {
                ++degl[u], ++degr[v];
            }
            const int k = std::max(
                *std::max_element(degl.begin(), degl.end()),
                *std::max_element(degr.begin(), degr.end())
            );
            auto [numl, idl] = contract(degl, k);
            auto [numr, idr] = contract(degr, k);
            const int n = std::max(numl, numr);
            degl.assign(n, 0);
            degr.assign(n, 0);
            std::vector<std::pair<int, int>> new_edges;

            new_edges.reserve(n * k);
            for (auto [u, v] : edges) {
                u = idl[u], v = idr[v];
                new_edges.emplace_back(u, v);
                ++degl[u], ++degr[v];
            }
            for (int i = 0, j = 0; i < n; ++i) {
                while (degl[i] < k) {
                    while (degr[j] == k) ++j;
                    new_edges.emplace_back(i, j);
                    ++degl[i], ++degr[j];
                }
            }
            std::vector<int> color = solve_regular(n, k, new_edges);
            color.resize(edges.size());
            return { k, color };
        }

    private:
        int l, r;
        std::vector<std::pair<int, int>> edges;

        template <typename T>
        using priority_queue_greater = std::priority_queue<T, std::vector<T>, std::greater<T>>;

        static std::vector<int> solve_regular(const int n, const int k, const std::vector<std::pair<int, int>>& edges, const int color_offset = 0) {
            assert(n * k == int(edges.size()));
            if (k == 0) {
                return {};
            } else if (k == 1) {
                return std::vector<int>(edges.size(), color_offset);
            } else if ((k & 1) == 0) {
                const int m = edges.size();
                const int hm = m / 2;
                std::vector<std::vector<std::pair<int, int>>> g(n + n);
                for (int i = 0; i < m; ++i) {
                    const auto [u, v] = edges[i];
                    g[u].emplace_back(n + v, i);
                    g[n + v].emplace_back(u, i);
                }
                std::vector<int> circuit;
                std::vector<int8_t> used(m, false), vis(n + n, false);
                std::vector<std::size_t> iter(n + n);
                for (int i = 0; i < n + n; ++i) if (not vis[i]) {
                    auto dfs = [&](auto dfs, int u, int id) -> void {
                        vis[u] = true;
                        for (std::size_t &i = iter[u]; i < g[u].size(); ++i) {
                            auto [v, nid] = g[u][i];
                            if (std::exchange(used[nid], true)) continue;
                            dfs(dfs, v, nid);
                        }
                        if (id >= 0) circuit.push_back(id);
                    };
                    dfs(dfs, i, -1);
                }
                std::array<std::vector<int>, 2> id;
                id[0].reserve(hm), id[1].reserve(hm);
                std::array<std::vector<std::pair<int, int>>, 2> nxt_edges;
                assert(int(circuit.size()) == m);
                for (int i = 0; i < m; ++i) {
                    nxt_edges[i & 1].push_back(edges[circuit[i]]);
                    id[i & 1].push_back(circuit[i]);
                }
                std::array<std::vector<int>, 2> rec_res;
                rec_res[0] = solve_regular(n, k / 2, nxt_edges[0], color_offset);
                rec_res[1] = solve_regular(n, k / 2, nxt_edges[1], color_offset + k / 2);
                std::vector<int> res(m);
                for (int p = 0; p < 2; ++p) {
                    for (int i = 0; i < hm; ++i) {
                        res[id[p][i]] = rec_res[p][i];
                    }
                }
                return res;
            } else {
                BipartiteMatching bimatch(n, n);
                for (const auto& [u, v] : edges) bimatch.add_edge(u, v);
                const int matching_size = bimatch.solve();
                assert(matching_size == n);
                std::vector<std::pair<int, int>> nxt_edges;
                const int m = edges.size();
                std::vector<int> res(m);
                std::vector<int> id(m - n);
                std::vector<int8_t> used(n, false);
                for (int i = 0; i < m; ++i) {
                    auto [u, v] = edges[i];
                    if (bimatch.right(u) == v and not std::exchange(used[u], true)) {
                        res[i] = color_offset;
                    } else {
                        id[nxt_edges.size()] = i;
                        nxt_edges.emplace_back(u, v);
                    }
                }
                std::vector<int> rec_res = solve_regular(n, k - 1, nxt_edges, color_offset + 1);
                assert(rec_res.size() == nxt_edges.size());
                for (int i = 0; i < m - n; ++i) res[id[i]] = rec_res[i];
                return res;
            }
        }

        static std::pair<int, std::vector<int>> contract(const std::vector<int>& deg, const int k) {
            const int n = deg.size();
            atcoder::dsu uf(n);
            priority_queue_greater<std::pair<int, int>> pq{};
            for (int i = 0; i < n; ++i) pq.emplace(deg[i], i);
            while (pq.size() >= 2) {
                auto [di, i] = pq.top();
                pq.pop();
                auto [dj, j] = pq.top();
                pq.pop();
                if (di + dj <= k) {
                    uf.merge(i, j);
                    pq.emplace(di + dj, uf.leader(i));
                } else break;
            }
            auto groups = uf.groups();
            const int m = groups.size();
            std::vector<int> cmp_id(n);
            for (int i = 0; i < m; ++i) for (int v : groups[i]) {
                cmp_id[v] = i;
            }
            return { m, cmp_id };
        }
    };
} // namespace suisen

#endif // SUISEN_EDGE_COLORING_OF_BIPARTITE_GRAPH

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int l, r, m;
    std::cin >> l >> r >> m;

    suisen::EdgeColoringOfBipartiteGraph g(l, r);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g.add_edge(u, v);
    }
    auto [k, c] = g.solve();
    std::cout << k << '\n';
    for (auto col : c) {
        std::cout << col << '\n';
    }
    return 0;
}
