/*
  <Strongly Connected Components>
    scc_graph に有向辺を登録し，scc() で強連結成分をトポロジカル順に返す．
    各成分は頂点番号の列．時間・空間ともに O(N+M)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/scc.cpp
    https://judge.yosupo.jp/problem/scc

    [関数の引数と返り値]
      main() → int  強連結成分ごとの頂点をトポロジカル順に出力する．正常終了時は 0．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．

    acl::scc_graph
      scc_graph()  既定の初期状態を作る．
      scc_graph(int n)  指定された頂点数で辺のないグラフを作る．
      add_edge(int from, int to) → void  from から to へ有向辺を追加する．
      scc() → vector<vector<int>>  強連結成分ごとの頂点列をトポロジカル順に並べたもの．

    acl::internal::csr
      csr(int n, const vector<pair<int, E>>& edges)  n 頂点の辺列 edges を始点別に詰める．

    acl::internal::scc_graph
      scc_graph(int n)  指定された頂点数で辺のないグラフを作る．
      num_vertices() → int  グラフの頂点数．
      add_edge(int from, int to) → void  from から to へ有向辺を追加する．
      scc_ids() → pair<int, vector<int>>  (強連結成分数, 各頂点のトポロジカル順の成分番号列)．
      dfs(auto self, int v)（scc_ids 内） → void  頂点 v から探索し lowlink と所属成分を更新する．
      scc() → vector<vector<int>>  強連結成分ごとの頂点列をトポロジカル順に並べたもの．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T>
void print_vec(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}
namespace acl {
/*
  <scc>
    - 強連結成分分解をする

    [実装/関数]
       - scc_graph graph(int n) : n頂点0辺の有向グラフを作る
       - void graph.add_edge(int from, int to) : 頂点fromから頂点toへ有向辺を足す
       - vector<vector<int>> graph.scc()
            : 次の条件を満たすような「頂点のリスト」のリストを返す
                - 全ての頂点がちょうど1つずつどれかのリストに含まれている
                - 内側のリストと強連結成分が一対一に対応する
                - リストはトポロジカルソートされている(異なる強連結成分に属するa,bであって，
                    aからbに到達可能なら，aはbよりも前に存在する)

    [計算時間]


    [備考]


    [参照]
        -

    [verified at]
        -

    [使用例]


*/

namespace internal {

template <class E> struct csr {
    std::vector<int> start;
    std::vector<E> elist;
    csr(int n, const std::vector<std::pair<int, E>>& edges)
        : start(n + 1), elist(edges.size()) {
        for (auto e : edges) {
            start[e.first + 1]++;
        }
        for (int i = 1; i <= n; i++) {
            start[i] += start[i - 1];
        }
        auto counter = start;
        for (auto e : edges) {
            elist[counter[e.first]++] = e.second;
        }
    }
};

// Reference:
// R. Tarjan,
// Depth-First Search and Linear Graph Algorithms
struct scc_graph {
  public:
    scc_graph(int n) : _n(n) {}

    int num_vertices() { return _n; }

    void add_edge(int from, int to) { edges.push_back({from, {to}}); }

    // @return pair of (# of scc, scc id)
    std::pair<int, std::vector<int>> scc_ids() {
        auto g = csr<edge>(_n, edges);
        int now_ord = 0, group_num = 0;
        std::vector<int> visited, low(_n), ord(_n, -1), ids(_n);
        visited.reserve(_n);
        auto dfs = [&](auto self, int v) -> void {
            low[v] = ord[v] = now_ord++;
            visited.push_back(v);
            for (int i = g.start[v]; i < g.start[v + 1]; i++) {
                auto to = g.elist[i].to;
                if (ord[to] == -1) {
                    self(self, to);
                    low[v] = std::min(low[v], low[to]);
                } else {
                    low[v] = std::min(low[v], ord[to]);
                }
            }
            if (low[v] == ord[v]) {
                while (true) {
                    int u = visited.back();
                    visited.pop_back();
                    ord[u] = _n;
                    ids[u] = group_num;
                    if (u == v) break;
                }
                group_num++;
            }
        };
        for (int i = 0; i < _n; i++) {
            if (ord[i] == -1) dfs(dfs, i);
        }
        for (auto& x : ids) {
            x = group_num - 1 - x;
        }
        return {group_num, ids};
    }

    std::vector<std::vector<int>> scc() {
        auto ids = scc_ids();
        int group_num = ids.first;
        std::vector<int> counts(group_num);
        for (auto x : ids.second) counts[x]++;
        std::vector<std::vector<int>> groups(ids.first);
        for (int i = 0; i < group_num; i++) {
            groups[i].reserve(counts[i]);
        }
        for (int i = 0; i < _n; i++) {
            groups[ids.second[i]].push_back(i);
        }
        return groups;
    }

  private:
    int _n;
    struct edge {
        int to;
    };
    std::vector<std::pair<int, edge>> edges;
};

}  // namespace internal

struct scc_graph {
  public:
    scc_graph() : internal(0) {}
    scc_graph(int n) : internal(n) {}

    void add_edge(int from, int to) {
        int n = internal.num_vertices();
        assert(0 <= from && from < n);
        assert(0 <= to && to < n);
        internal.add_edge(from, to);
    }

    std::vector<std::vector<int>> scc() { return internal.scc(); }

  private:
    internal::scc_graph internal;
};


} // namespace acl



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    acl::scc_graph graph(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        graph.add_edge(u, v);
    }
    auto groups = graph.scc();
    cout << groups.size() << '\n';
    for (auto &group : groups) {
        cout << group.size() << ' ';
        print_vec(group);
    }
}
