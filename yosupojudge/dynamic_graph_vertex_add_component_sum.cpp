/*
  <Dynamic Graph Vertex Add Component Sum>
    辺が存在する時間区間をオフラインで処理し，連結成分内の値の総和を管理する．

    [利用方法]
    辺の追加・削除，頂点加算，連結成分和の要求を入力順に渡し，問い合わせ順に出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/algorithm/offline_dynamic_connectivity_component_sum/dynamic_graph_vertex_add_component_sum.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum

    [関数の引数と返り値]
      main() → int  辺の増減・頂点加算を処理し，指定した連結成分の和を出力する．正常終了時は 0．
      merge(S& pd, const S& cd) → void  子の情報 cd を親 pd に合算し，更新前の値を保存する．
      undo(S& d) → void  d の直前の併合を取り消す．
      get_value(const S& d) → long long  d が持つ現在の成分和．

    suisen::UndoUnionFind
      UndoUnionFind()  既定の初期状態を作る．
      UndoUnionFind(int n)  指定した個数の要素をそれぞれ独立な集合にする．
      root(int x) → int  指定要素が属する集合の代表．
      operator[](int x) → int  x の属する集合の代表．
      merge(int x, int y) → bool  x,y の併合を履歴に積み，異なる集合が結合されたかを返す．
      same(int x, int y) → bool  2 要素が同じ集合か．
      size(int x) → int  指定要素を含む集合の大きさ．
      groups() → auto  集合ごとにまとめた要素列．
      snapshot() → void  現在を巻き戻しの基準にする．
      undo() → void  直前の merge 1 回分を取り消す．
      rollback() → void  直前の snapshot の状態まで戻す．

    suisen::UndoUnionFindComponentSum
      UndoUnionFindComponentSum()  既定の初期状態を作る．
      UndoUnionFindComponentSum(int n, const T& init_value = T{})  各頂点の初期値を設定し，頂点ごとに独立な集合を作る．
      UndoUnionFindComponentSum(const vector<T>& init_values)  各頂点の初期値を設定し，頂点ごとに独立な集合を作る．
      merge(int x, int y) → bool  x,y の併合を履歴に積み，異なる集合が結合されたかを返す．
      snapshot() → void  現在を巻き戻しの基準にする．
      undo() → void  直前の merge 1 回分を取り消す．
      rollback() → void  直前の snapshot の状態まで戻す．
      sum(int x) → const T&  x を含む集合の合計値への参照．
      sum(int x) → T&  x を含む集合の合計値への参照．

    suisen::OfflineDynamicConnectivityComponentSum
      OfflineDynamicConnectivityComponentSum()  既定の初期状態を作る．
      add_query(int u, int v) → void  辺 (u,v) の追加を時系列に登録する．
      del_query(int u, int v) → void  辺 (u,v) の削除を登録する．
      connectivity_query(int u, int v) → void  u,v の連結性の質問を登録する．
      component_sum_query(int u) → void  u が属する連結成分の和の質問を登録する．
      answer(const vector<T>& init_values) → vector<variant<bool, U>>
        頂点初期値 init_values から求めた質問順の真偽値または成分和の列．
      dfs(auto dfs, int k)（answer 内） → void  時間軸の節点 k に有効な辺を併合し，子の処理後に元に戻す．
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/algorithm/offline_dynamic_connectivity_component_sum.hpp
#ifndef SUISEN_OFFLINE_DYNAMIC_CONNECTIVITY_COMPONENT_SUM
#define SUISEN_OFFLINE_DYNAMIC_CONNECTIVITY_COMPONENT_SUM

#include <iostream>
#include <map>
#include <tuple>
#include <variant>

// suisen/library/datastructure/union_find/undo_union_find_component_sum.hpp
#ifndef SUISEN_UNDO_UNION_FIND_COMPONENT_SUM
#define SUISEN_UNDO_UNION_FIND_COMPONENT_SUM

// suisen/library/datastructure/union_find/undo_union_find.hpp
#ifndef SUISEN_UNDO_UNION_FIND
#define SUISEN_UNDO_UNION_FIND

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace suisen {
    struct UndoUnionFind {
        UndoUnionFind() : UndoUnionFind(0) {}
        explicit UndoUnionFind(int n) : _n(n), _dat(n, -1) {}

        int root(int x) const {
            assert(x < _n);
            return _dat[x] < 0 ? x : root(_dat[x]);
        }
        int operator[](int x) const {
            return root(x);
        }
        bool merge(int x, int y) {
            x = root(x), y = root(y);
            if (x == y) return false;
            if (_dat[x] > _dat[y]) std::swap(x, y);
            _history.emplace_back(x, std::exchange(_dat[x], _dat[x] + _dat[y]));
            _history.emplace_back(y, std::exchange(_dat[y], x));
            return true;
        }
        bool same(int x, int y) const {
            return root(x) == root(y);
        }
        int size(int x) const {
            return -_dat[root(x)];
        }
        auto groups() const {
            std::vector<std::vector<int>> res(_n);
            for (int i = 0; i < _n; ++i) res[root(i)].push_back(i);
            res.erase(std::remove_if(res.begin(), res.end(), [](const auto &g) { return g.empty(); }), res.end());
            return res;
        }
        void snapshot() {
            _history.clear();
        }
        void undo() {
            assert(_history.size());
            _dat[_history.back().first] = _history.back().second, _history.pop_back();
            _dat[_history.back().first] = _history.back().second, _history.pop_back();
        }
        void rollback() {
            while (_history.size()) undo();
        }
    protected:
        int _n;
        std::vector<int> _dat;
        std::vector<std::pair<int, int>> _history;
    };
} // namespace suisen

#endif // SUISEN_UNDO_UNION_FIND

namespace suisen {
    template <typename T, void(*merge_data)(T&, const T&), void(*undo_data)(T&)>
    struct UndoUnionFindComponentSum : UndoUnionFind {
        UndoUnionFindComponentSum() : UndoUnionFindComponentSum(0) {}
        explicit UndoUnionFindComponentSum(int n, const T &init_value = T{}) : UndoUnionFindComponentSum(std::vector<T>(n, init_value)) {}
        explicit UndoUnionFindComponentSum(const std::vector<T> &init_values) : UndoUnionFind(init_values.size()), _sum(init_values) {}

        bool merge(int x, int y) {
            x = root(x), y = root(y);
            if (x == y) return false;
            if (_dat[x] > _dat[y]) std::swap(x, y);
            _history.emplace_back(x, std::exchange(_dat[x], _dat[x] + _dat[y]));
            _history.emplace_back(y, std::exchange(_dat[y], x));
            merge_data(_sum[x], _sum[y]);
            return true;
        }
        void snapshot() {
            _history.clear();
        }
        void undo() {
            assert(_history.size());
            _dat[_history.back().first] = _history.back().second, _history.pop_back();
            undo_data(_sum[_history.back().first]);
            _dat[_history.back().first] = _history.back().second, _history.pop_back();
        }
        void rollback() {
            while (_history.size()) undo();
        }
        const T& sum(int x) const {
            return _sum[root(x)];
        }
        T& sum(int x) {
            return _sum[root(x)];
        }
    protected:
        std::vector<T> _sum;
    };
} // namespace suisen

#endif // SUISEN_UNDO_UNION_FIND_COMPONENT_SUM

namespace suisen {
    struct OfflineDynamicConnectivityComponentSum {
        OfflineDynamicConnectivityComponentSum() = default;

        void add_query(int u, int v) {
            _active.emplace(std::minmax(u, v), _get_queries.size());
        }
        void del_query(int u, int v) {
            auto it = _active.find(std::minmax(u, v));
            assert(it != _active.end());
            _active_range.emplace_back(u, v, it->second, _get_queries.size());
            _active.erase(it);
        }
        void connectivity_query(int u, int v) {
            _get_queries.emplace_back(u, v);
        }
        void component_sum_query(int u) {
            _get_queries.emplace_back(u, -1);
        }

        /**
         * if k'th get-query is a connectivity query, the index of ans[k] is 0,
         * else if k'th get-query is a component sum query, the index of ans[k] is 1.
         */
        template <typename T, void(*merge_data)(T&, const T&), void(*undo_data)(T&), typename U, U(*get_value)(const T&)>
        std::vector<std::variant<bool, U>> answer(const std::vector<T> &init_values) {
            const int q = _get_queries.size();
            for (auto it = _active.begin(); it != _active.end(); it = _active.erase(it)) {
                const auto &[u, v] = it->first;
                _active_range.emplace_back(u, v, it->second, q);
            }
            if (not q) return {};
            std::vector<std::vector<std::pair<int, int>>> seg(2 * q);
            for (auto [u, v, l, r] : _active_range) {
                for (l += q, r += q; l < r; l >>= 1, r >>= 1) {
                    if (l & 1) seg[l++].emplace_back(u, v);
                    if (r & 1) seg[--r].emplace_back(u, v);
                }
            }
            UndoUnionFindComponentSum<T, merge_data, undo_data> uf(init_values);
            std::vector<std::variant<bool, U>> ans(q);

            auto dfs = [&, this](auto dfs, int k) -> void {
                int update_counter = 0;
                for (const auto &[u, v] : seg[k]) update_counter += uf.merge(u, v);
                seg[k].clear(), seg[k].shrink_to_fit();
                if (k >= q) {
                    const int query_id = k - q;
                    const auto &[u, v] = _get_queries[query_id];
                    if (v >= 0) {
                        ans[query_id].template emplace<0>(uf.same(u, v));
                    } else {
                        ans[query_id].template emplace<1>(get_value(uf.sum(u)));
                    }
                } else {
                    dfs(dfs, 2 * k), dfs(dfs, 2 * k + 1);
                }
                while (update_counter --> 0) uf.undo();
            };
            dfs(dfs, 1);
            return ans;
        }
    private:
        std::multimap<std::pair<int, int>, int> _active;
        std::vector<std::tuple<int, int, int, int>> _active_range;
        std::vector<std::pair<int, int>> _get_queries;
    };
} // namespace suisen

#endif // SUISEN_OFFLINE_DYNAMIC_CONNECTIVITY_COMPONENT_SUM

using S = std::pair<long long, std::vector<long long>>;

void merge(S &pd, const S &cd) {
    pd.second.push_back(std::exchange(pd.first, pd.first + cd.first));
}
void undo(S &d) {
    d.first = d.second.back();
    d.second.pop_back();
}
long long get_value(const S& d) {
    return d.first;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;

    std::vector<S> init_values(n);
    for (int i = 0; i < n; ++i) {
        int v;
        std::cin >> v;
        init_values[i] = { v, {} };
    }

    suisen::OfflineDynamicConnectivityComponentSum dyn_con{};
    while (q --> 0) {
        int query_type;
        std::cin >> query_type;
        if (query_type == 0) {
            int u, v;
            std::cin >> u >> v;
            dyn_con.add_query(u, v);
        } else if (query_type == 1) {
            int u, v;
            std::cin >> u >> v;
            dyn_con.del_query(u, v);
        } else if (query_type == 2) {
            int u, p;
            std::cin >> u >> p;
            dyn_con.add_query(u, init_values.size());
            init_values.push_back({ p, {} });
        } else {
            int u;
            std::cin >> u;
            dyn_con.component_sum_query(u);
        }
    }

    auto ans = dyn_con.answer<S, merge, undo, long long, get_value>(std::move(init_values));
    for (const auto &v : ans) {
        std::cout << std::get<1>(v) << '\n';
    }

    return 0;
}
