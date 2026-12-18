/*
  <Tree Decomposition (Width 2)>
    幅が 2 以下の木分解を構築する．存在しなければ失敗を返す．

    [利用方法]
    TreeDecompositionTW2 に辺を追加して分解し，袋ごとの頂点集合と木の辺を出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/graph/tree_decomposition_tw2/tree_decomposition_width_2.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/tree_decomposition_width_2

    [関数の引数と返り値]
      main() → int  幅 2 以下の木分解を出力する．存在しなければ −1．正常終了時は 0．

    suisen::TreeDecompositionTW2
      TreeDecompositionTW2(const int n = 0, const vector<pair<int, int>>& edges = {})
        頂点数と辺列または隣接リストから分解対象のグラフを作る．
      TreeDecompositionTW2(const vector<vector<int>>& g)  頂点数と辺列または隣接リストから分解対象のグラフを作る．
      add_edge(int u, int v) → void  無向辺 (u,v) を加える．
      decomp() → optional<vector<DecompNode>>  幅 2 以下の木分解．不可能なら nullopt．
      push_if_removable(int i)（decomp 内） → void  除去可能なら i を候補に積む．
      nice_decomp() → optional<vector<DecompNodeRooted>>  幅 2 以下の標準形の根付き木分解．不可能なら nullopt．
      fix_deg(int& z)（nice_decomp 内） → void  節点 z の子の数を標準形に直す．
      fix_path(int u, int v)（nice_decomp 内） → void  隣接する袋 u,v の差を 1 頂点ずつにする．
      assert_nice(const vector<DecompNodeRooted>& nodes, int root) → void
        根 root と袋列 nodes が標準形の条件を満たすか検査する．
      dfs(auto dfs, int u)（assert_nice 内） → void  u 以下を巡回して木分解の条件を調べる．
      remove_edge(vector<vector<pair<int, int>>>& g, int u, int idx_uv) → int
        g 上の u の指定辺を除いて相手側の情報を返す．
      remove_multiedges(vector<vector<pair<int, int>>>& g, int u, int idx_uv) → void  指定辺の多重辺を取り除く．
      is_unnecessary(int idx_uv)（remove_multiedges 内） → auto  指定した辺を省けるか．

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
#include <limits>
#include <tuple>

// suisen/library/graph/tree_decomposition_tw2.hpp
#ifndef SUISEN_TREE_DECOMP_TW2
#define SUISEN_TREE_DECOMP_TW2

#include <algorithm>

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

#include <cassert>
#include <deque>
#include <optional>
#include <utility>
#include <vector>

namespace suisen {
    struct DecompNode {
        std::vector<int> bag;
        std::vector<int> adj;
    };
    struct DecompNodeRooted {
        std::vector<int> bag;
        int par;
        std::vector<int> ch;
    };

    struct TreeDecompositionTW2 {
        TreeDecompositionTW2(const int n = 0, const std::vector<std::pair<int, int>>& edges = {}) : _n(n), _edges(edges) {}
        TreeDecompositionTW2(const std::vector<std::vector<int>>& g) : TreeDecompositionTW2(g.size()) {
            for (int i = 0; i < _n; ++i) for (int j : g[i]) if (i < j) add_edge(i, j);
        }

        void add_edge(int u, int v) {
            _edges.emplace_back(u, v);
        }

        std::optional<std::vector<DecompNode>> decomp() const {
            std::vector<std::vector<std::pair<int, int>>> g(_n);
            for (auto [u, v] : _edges) if (u != v) {
                if (u > v) std::swap(u, v);
                const int du = g[u].size(), dv = g[v].size();
                g[u].emplace_back(v, dv);
                g[v].emplace_back(u, du);
            }

            std::vector<int8_t> seen(_n, false);
            std::deque<int> dq;
            auto push_if_removable = [&](int i) {
                if (g[i].size() > 2 or std::exchange(seen[i], true)) return;
                if (g[i].size() == 2) dq.push_back(i);
                else dq.push_front(i);
            };
            for (int i = 0; i < _n; ++i) push_if_removable(i);

            std::vector<int> roots;
            std::vector<std::pair<int, int>> edges;
            edges.reserve(_n - 1);
            std::vector<std::vector<int>> bag(_n);
            std::vector<std::vector<int>> link(_n);

            atcoder::dsu uf(_n);
            for (int id = 0; id < _n; ++id) {
                if (dq.empty()) return std::nullopt;
                int u = dq.front();
                dq.pop_front();
                if (g[u].size() == 0) {
                    bag[id] = { u };
                    roots.push_back(id);
                } else if (g[u].size() == 1) {
                    int v = remove_edge(g, u, 0);
                    push_if_removable(v);
                    bag[id] = { u, v };
                    link[v].push_back(id);
                } else {
                    int v = remove_edge(g, u, 0);
                    int w = remove_edge(g, u, 0);
                    if (v > w) std::swap(v, w);
                    bag[id] = { u, v, w };
                    const int dv = g[v].size(), dw = g[w].size();
                    g[v].emplace_back(w, dw);
                    g[w].emplace_back(v, dv);
                    remove_multiedges(g, v, dv);
                    remove_multiedges(g, w, dw);
                    push_if_removable(v);
                    push_if_removable(w);
                    link[v].push_back(id);
                    link[w].push_back(id);
                }
                std::reverse(link[u].begin(), link[u].end());
                for (int id2 : link[u]) if (not uf.same(id, id2)) {
                    edges.emplace_back(id, id2);
                    uf.merge(id, id2);
                }
                g[u].clear(), g[u].shrink_to_fit(), link[u].clear(), link[u].shrink_to_fit();
            }
            const int root_num = roots.size();
            for (int i = 0; i < root_num - 1; ++i) {
                edges.emplace_back(roots[i], roots[i + 1]);
            }
            std::vector<DecompNode> res(_n);
            for (int i = 0; i < _n; ++i) {
                res[i].bag = std::move(bag[i]);
                std::sort(res[i].bag.begin(), res[i].bag.end());
            }
            for (auto& [i, j] : edges) {
                res[i].adj.push_back(j);
                res[j].adj.push_back(i);
            }
            return res;
        }
        std::optional<std::vector<DecompNodeRooted>> nice_decomp() const {
            auto opt_decomp = decomp();
            if (not opt_decomp.has_value()) return std::nullopt;
            std::vector<DecompNodeRooted> res(_n);
            for (int i = 0; i < _n; ++i) {
                res[i].bag = std::move((*opt_decomp)[i].bag);
            }

            const int root = 0;

            std::vector<std::vector<std::pair<int, int>>> adj_idx(_n);
            for (int i = 0; i < _n; ++i) for (int j : (*opt_decomp)[i].adj) if (i < j) {
                int u = i, v = j;
                auto fix_deg = [&](int& z) {
                    if ((z == root) + adj_idx[z].size() != 3) return;
                    const int n = res.size();
                    const int idx_zw = 0;
                    const auto [w, idx_wz] = adj_idx[z][idx_zw];
                    auto& node = res.emplace_back();
                    node.bag = res[z].bag;
                    adj_idx.push_back({ { z, idx_zw }, { w, idx_wz } });
                    adj_idx[z][idx_zw] = { n, 0 };
                    adj_idx[w][idx_wz] = { n, 1 };
                    z = n;
                };
                fix_deg(u), fix_deg(v);
                const int du = adj_idx[u].size(), dv = adj_idx[v].size();
                adj_idx[u].emplace_back(v, dv);
                adj_idx[v].emplace_back(u, du);
            }
            for (int i = 0; i < int(res.size()); ++i) {
                res[i].ch.reserve(adj_idx[i].size());
                for (auto [j, idx] : adj_idx[i]) res[i].ch.push_back(j);
                adj_idx[i].clear(), adj_idx[i].shrink_to_fit();
            }
            adj_idx.clear(), adj_idx.shrink_to_fit();

            std::deque<int> dq{ root };
            while (dq.size()) {
                int u = dq.front();
                dq.pop_front();
                for (int v : res[u].ch) {
                    res[v].par = u;
                    res[v].ch.erase(std::find(res[v].ch.begin(), res[v].ch.end(), u));
                    dq.push_back(v);
                }

                auto fix_path = [&](int u, int v) {
                    std::vector<int> dif;
                    std::set_difference(res[v].bag.begin(), res[v].bag.end(), res[u].bag.begin(), res[u].bag.end(), std::back_inserter(dif));
                    std::set_difference(res[u].bag.begin(), res[u].bag.end(), res[v].bag.begin(), res[v].bag.end(), std::back_inserter(dif));
                    assert(dif.size());
                    res[u].ch.erase(std::find(res[u].ch.begin(), res[u].ch.end(), v));
                    while (dif.size() > 1) {
                        const int n = res.size();
                        auto& node = res.emplace_back();
                        std::set_symmetric_difference(res[u].bag.begin(), res[u].bag.end(), std::prev(dif.end()), dif.end(), std::back_inserter(node.bag));
                        res[u].ch.push_back(n);
                        dif.pop_back();
                        node.par = u;
                        u = n;
                    }
                    res[u].ch.push_back(v);
                    res[v].par = u;
                };

                if (res[u].ch.size() == 2) {
                    for (int v : res[u].ch) if (res[u].bag != res[v].bag) {
                        const int n = res.size();
                        *std::find(res[u].ch.begin(), res[u].ch.end(), v) = n;
                        auto& node = res.emplace_back();
                        node.bag = res[u].bag;
                        node.ch = { v };
                        node.par = u;
                        fix_path(n, v);
                    }
                } else if (res[u].ch.size() == 1) {
                    fix_path(u, res[u].ch[0]);
                } else if (res[u].ch.size() == 0) {
                    while (res[u].bag.size() > 1) {
                        const int n = res.size();
                        auto& node = res.emplace_back();
                        node.bag = std::vector<int>(res[u].bag.begin(), std::prev(res[u].bag.end()));
                        node.par = u;
                        res[u].ch.push_back(n);
                        u = n;
                    }
                } else {
                    assert(false);
                }
            }
            res[root].par = -1;

            return res;
        }

        static void assert_nice(const std::vector<DecompNodeRooted>& nodes, int root) {
            auto dfs = [&](auto dfs, int u) -> void {
                for (int v : nodes[u].ch) dfs(dfs, v);
                assert(nodes[u].ch.size() <= 2);
                if (nodes[u].ch.size() == 2) {
                    int x = nodes[u].ch[0], y = nodes[u].ch[1];
                    assert(nodes[u].bag == nodes[x].bag and nodes[u].bag == nodes[y].bag);
                } else if (nodes[u].ch.size() == 1) {
                    int x = nodes[u].ch[0];
                    std::vector<int> d;
                    std::set_symmetric_difference(nodes[u].bag.begin(), nodes[u].bag.end(), nodes[x].bag.begin(), nodes[x].bag.end(), std::back_inserter(d));
                    assert(d.size() == 1);
                } else {
                    assert(nodes[u].bag.size() == 1);
                }
            };
            dfs(dfs, root);
        }
    private:
        int _n;
        std::vector<std::pair<int, int>> _edges;

        static int remove_edge(std::vector<std::vector<std::pair<int, int>>>& g, int u, int idx_uv) {
            auto [v, idx_vu] = g[u][idx_uv];

            if (idx_vu != int(g[v].size()) - 1) {
                auto [w, idx_wv] = g[v].back();
                std::swap(g[v][idx_vu], g[v].back());
                g[w][idx_wv].second = idx_vu;
            }
            g[v].pop_back();
            if (idx_uv != int(g[u].size()) - 1) {
                auto [z, idx_zu] = g[u].back();
                std::swap(g[u][idx_uv], g[u].back());
                g[z][idx_zu].second = idx_uv;
            }
            g[u].pop_back();

            remove_multiedges(g, v, idx_vu);
            remove_multiedges(g, u, idx_uv);

            return v;
        }
        static void remove_multiedges(std::vector<std::vector<std::pair<int, int>>>& g, int u, int idx_uv) {
            auto is_unnecessary = [&](int idx_uv) {
                const int du = int(g[u].size());
                if (idx_uv >= du) return false;
                if (idx_uv + 1 < du and g[u][idx_uv].first == g[u][idx_uv + 1].first) return true;
                if (idx_uv + 2 < du and g[u][idx_uv].first == g[u][idx_uv + 2].first) return true;
                if (idx_uv - 1 >= 0 and g[u][idx_uv].first == g[u][idx_uv - 1].first) return true;
                if (idx_uv - 2 >= 0 and g[u][idx_uv].first == g[u][idx_uv - 2].first) return true;
                return false;
            };
            while (is_unnecessary(idx_uv)) remove_edge(g, u, idx_uv);
        }
    };
} // namespace suisen

#endif // SUISEN_TREE_DECOMP_TW2

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string waste_input;
    std::cin >> waste_input >> waste_input;

    int n, m;
    std::cin >> n >> m;

    suisen::TreeDecompositionTW2 td(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u, --v;
        td.add_edge(u, v);
    }

    const auto opt_res = td.decomp();
    if (not opt_res.has_value()) {
        std::cout << -1 << '\n';
    } else {
        const auto& nodes = *opt_res;
        const int k = nodes.size();
        std::cout << "s td " << k << ' ' << 2 << ' ' << n << '\n';
        for (int i = 0; i < k; ++i) {
            std::cout << "b " << i + 1;
            for (int v : nodes[i].bag) std::cout << ' ' << v + 1;
            std::cout << '\n';
        }
        for (int i = 0; i < k; ++i) for (int j : nodes[i].adj) if (i < j) {
            std::cout << i + 1 << ' ' << j + 1 << '\n';
        }
    }

    return 0;
}
