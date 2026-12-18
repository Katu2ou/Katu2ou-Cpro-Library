/*
  <Manhattan MST>
    平面上の点集合に対し，マンハッタン距離での最小全域木を求める．
    全ての点対を列挙せず方向別に候補を絞る．

    [利用方法]
    manhattan_mst に座標列を渡し，重みの総和と get_mst() の辺を出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/graph/manhattan_mst/manhattanmst.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/manhattanmst

    [関数の引数と返り値]
      main() → int  マンハッタン最小全域木の総重みと端点対を出力する．正常終了時は 0．

    suisen::FenwickTreePrefix
      FenwickTreePrefix()  既定の初期状態を作る．
      FenwickTreePrefix(int n)  長さまたは初期列に従って区間集約用の配列を構築する．
      FenwickTreePrefix(const vector<T>& dat)  長さまたは初期列に従って区間集約用の配列を構築する．
      apply(int i, const T& val) → void  位置 i に val を作用させる．
      prefix_query(int r) → T  [0,r) の集約値．

    suisen::internal::kruscal::KruscalMST
      KruscalMST()  既定の初期状態を作る．
      KruscalMST(const int n)  指定された頂点数で辺のないグラフを作る．
      add_edge(const int u, const int v, const cost_type& cost) → void  端点とコストを持つ無向辺を候補に加える．
      add_edge(const edge_type& e) → void  端点とコストを持つ無向辺を候補に加える．
      build() → bool  Kruskal 法で木を構築し全頂点が連結になったかを返す．
      get_weight() → cost_type  選んだ辺の重みの総和．
      get_mst() → const vector<edge_type>&  選んだ辺の列への参照．

    suisen::internal::manhattan_mst
      op(pair<T, int> x, pair<T, int> y) → pair<T, int>  2 組 x,y の辞書順で大きい方．
      e() → pair<T, int>  最大値取得の単位元．

    suisen
      manhattan_mst(vector<pair<T, T>> points) → KruscalMinimumSpanningTree<WeightType>
        点列 points をマンハッタン距離で結ぶ最小全域木の情報．
      make_edges(KruscalMinimumSpanningTree<WeightType>& mst)（manhattan_mst 内） → void
        各方向の候補辺を mst に追加する．
      compress(const T& x)（manhattan_mst 内） → auto  座標 x の圧縮添字．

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

// suisen/library/graph/manhattan_mst.hpp
#ifndef SUISEN_MANHATTAN_MST
#define SUISEN_MANHATTAN_MST

#include <limits>
#include <numeric>
#include <tuple>

// suisen/library/datastructure/fenwick_tree/fenwick_tree_prefix.hpp
#ifndef SUISEN_FENWICK_TREE_PREFIX
#define SUISEN_FENWICK_TREE_PREFIX

#include <vector>

namespace suisen {
    template <typename T, T(*op)(T, T), T(*e)()>
    struct FenwickTreePrefix {
        FenwickTreePrefix() : FenwickTreePrefix(0) {}
        explicit FenwickTreePrefix(int n) : _n(n), _dat(_n + 1, e()) {}
        FenwickTreePrefix(const std::vector<T> &dat) : _n(dat.size()), _dat(_n + 1, e()) {
            for (int i = _n; i > 0; --i) {
                _dat[i] = op(_dat[i], dat[i - 1]);
                if (int p = i + (-i & i); p <= _n) _dat[p] = op(_dat[p], _dat[i]);
            }
        }
        void apply(int i, const T& val) {
            for (++i; i <= _n; i += -i & i) _dat[i] = op(_dat[i], val);
        }
        T prefix_query(int r) const {
            T res = e();
            for (; r; r -= -r & r) res = op(res, _dat[r]);
            return res;
        }
    private:
        int _n;
        std::vector<T> _dat;
    };
} // namespace suisen

#endif // SUISEN_FENWICK_TREE_PREFIX

// suisen/library/graph/kruscal.hpp
#ifndef SUISEN_KRUSCAL
#define SUISEN_KRUSCAL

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

namespace suisen {
    namespace internal::kruscal {
        // CostType: a type represents weights of edges i.e. (unsigned) int, (unsigned) long long, ...
        template <typename CostType, typename ComparatorType>
        struct KruscalMST {
            using cost_type = CostType;
            using edge_type = std::tuple<int, int, cost_type>;
            using comparator_type = ComparatorType;

            KruscalMST() : KruscalMST(0) {}
            explicit KruscalMST(const int n) : _n(n) {}

            void add_edge(const int u, const int v, const cost_type& cost) {
                _built = false;
                _edges.emplace_back(u, v, cost);
            }
            void add_edge(const edge_type& e) {
                _built = false;
                _edges.push_back(e);
            }
            /**
             * constructs the MST in O(ElogE) time using Kruskal's algprithm (E is the number of edges).
             * return: whether there exists MST or not (i.e. the graph is connected or not)
             */
            bool build() {
                _built = true;
                _weight_sum = 0;
                if (_n == 0) return true;
                atcoder::dsu uf(_n);
                std::sort(_edges.begin(), _edges.end(), [this](const auto& e1, const auto& e2) { return _comp(std::get<2>(e1), std::get<2>(e2)); });
                for (auto& [u, v, w] : _edges) {
                    if (uf.same(u, v)) {
                        u = v = _n;
                    } else {
                        uf.merge(u, v);
                        _weight_sum += w;
                    }
                }
                _edges.erase(std::remove_if(_edges.begin(), _edges.end(), [this](auto& e) { return std::get<0>(e) == _n; }), _edges.end());
                return int(_edges.size()) == _n - 1;
            }
            /**
             * ! This must not be called before calling `solve()`.
             * return:
             * 1. connected: sum of weights of edges in the minimum spanning tree
             * 2. otherwise: sum of weights of edges in the minimum spanning forest
             */
            cost_type get_weight() const {
                assert(_built);
                return _weight_sum;
            }
            /**
             * ! This must not be called before calling `solve()`.
             * return:
             * 1. connected: edges in the minimum spanning tree
             * 2. otherwise: edges in the minimum spanning forest
             * It is guaranteed that edges[i] <= edges[j] iff i <= j.
             */
            const std::vector<edge_type>& get_mst() const {
                assert(_built);
                return _edges;
            }
        private:
            int _n;
            cost_type _weight_sum;
            std::vector<edge_type> _edges;
            bool _built = false;
            comparator_type _comp{};
        };
    } // namespace internal::kruscal

    template <typename CostType>
    using KruscalMinimumSpanningTree = internal::kruscal::KruscalMST<CostType, std::less<CostType>>;
    template <typename CostType>
    using KruscalMaximumSpanningTree = internal::kruscal::KruscalMST<CostType, std::greater<CostType>>;
} // namespace suisen

#endif // SUISEN_KRUSCAL

namespace suisen {
    namespace internal::manhattan_mst {
        template <typename T>
        std::pair<T, int> op(std::pair<T, int> x, std::pair<T, int> y) { return std::max(x, y); };
        template <typename T>
        std::pair<T, int> e() { return { std::numeric_limits<T>::min(), -1 }; };
        template <typename T>
        using PrefixMaxQuery = FenwickTreePrefix<std::pair<T, int>, op<T>, e<T>>;
    } // namespace internal::manhattan_mst

    template <typename WeightType, typename T>
    KruscalMinimumSpanningTree<WeightType> manhattan_mst(std::vector<std::pair<T, T>> points) {
        using namespace internal::manhattan_mst;

        const int n = points.size();
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);

        auto make_edges = [&](KruscalMinimumSpanningTree<WeightType> &mst) {
            std::sort(
                p.begin(), p.end(),
                [&points](int i, int j) {
                    const auto &[xi, yi] = points[i];
                    const auto &[xj, yj] = points[j];
                    return yi - xi == yj - xj ? xi < xj : yi - xi < yj - xj;
                }
            );

            std::vector<T> comp_x(n);
            for (int i = 0; i < n; ++i) comp_x[i] = points[i].first;
            std::sort(comp_x.begin(), comp_x.end());
            comp_x.erase(std::unique(comp_x.begin(), comp_x.end()), comp_x.end());
            const int m = comp_x.size();

            auto compress = [&](const T& x) { return std::lower_bound(comp_x.begin(), comp_x.end(), x) - comp_x.begin(); };

            PrefixMaxQuery<T> pmq(m);

            for (int i : p) {
                const auto& [x, y] = points[i];
                const int cx = compress(x);
                if (const auto p = pmq.prefix_query(cx + 1); p != e<T>()) {
                    const auto& [v, j] = p;
                    mst.add_edge(i, j, x + y - v);
                }
                pmq.apply(cx, { x + y, i });
            }
        };

        KruscalMinimumSpanningTree<WeightType> mst(n);
        for (int x_rev = 0; x_rev < 2; ++x_rev) {
            for (int y_rev = 0; y_rev < 2; ++y_rev) {
                for (int xy_rev = 0; xy_rev < 2; ++xy_rev) {
                    make_edges(mst);
                    for (auto& [x, y] : points) std::swap(x, y);
                }
                for (auto& [x, _] : points) x = -x;
            }
            for (auto& [_, y] : points) y = -y;
        }
        assert(mst.build());
        return mst;
    }
} // namespace suisen

#endif // SUISEN_MANHATTAN_MST

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<std::pair<int, int>> points(n);
    for (auto &[x, y] : points) std::cin >> x >> y;

    auto mst = suisen::manhattan_mst<long long>(points);
    std::cout << mst.get_weight() << '\n';
    for (auto [i, j, _] : mst.get_mst()) {
        std::cout << i << ' ' << j << '\n';
    }

    return 0;
}
