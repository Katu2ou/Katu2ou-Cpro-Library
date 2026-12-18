/*
  <2 Sat>
    各節 (x ∨ y) を two_sat の add_clause で追加し，含意グラフを強連結成分分解する．
    satisfiable() が真なら answer() を満たす割当てとして返す．全体で O(N+M)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/twosat.cpp
    https://judge.yosupo.jp/problem/two_sat

    [関数の引数と返り値]
      main() → int  充足可能性と，可能なら真偽値の割当てを出力する．正常終了時は 0．

    acl::two_sat
      two_sat()  既定の初期状態を作る．
      two_sat(int n)  n 個の bool 変数を用意する．
      add_clause(int i, bool f, int j, bool g) → void  節 (x_i=f) ∨ (x_j=g) を追加する．
      satisfiable() → bool  全ての節を同時に満たせるかを判定し，解を保存する．
      answer() → vector<bool>  直前の satisfiable() が真のときの各変数の割当て．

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


namespace acl {
/*
  <2-SAT>

    [実装/関数]
        - two_sat ts(int n)
            : n変数の2-SATを作る
        - void ts.add_clause(int i, bool f, int j, bool g)
            : (x_i=f) or (x_j = g) というクローズを加える
        - bool ts.satisfiable()
            : 条件を充足する割り当てが存在すればtrue，そうでなければfalse
                (複数回呼ぶことも可能)
        - vector<bool> ts.answer()
            : 最後に呼んだsatisfiableの，クローズを満たす割り当てを返す．
                satisfiableがfalseなら，中身未定義の長さnのvectorを返す


    [計算時間]
        - satisfiable O(n+m)

    [備考]
        -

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

// Reference:
// B. Aspvall, M. Plass, and R. Tarjan,
// A Linear-Time Algorithm for Testing the Truth of Certain Quantified Boolean
// Formulas
struct two_sat {
  public:
    two_sat() : _n(0), scc(0) {}
    two_sat(int n) : _n(n), _answer(n), scc(2 * n) {}

    void add_clause(int i, bool f, int j, bool g) {
        assert(0 <= i && i < _n);
        assert(0 <= j && j < _n);
        scc.add_edge(2 * i + (f ? 0 : 1), 2 * j + (g ? 1 : 0));
        scc.add_edge(2 * j + (g ? 0 : 1), 2 * i + (f ? 1 : 0));
    }
    bool satisfiable() {
        auto id = scc.scc_ids().second;
        for (int i = 0; i < _n; i++) {
            if (id[2 * i] == id[2 * i + 1]) return false;
            _answer[i] = id[2 * i] < id[2 * i + 1];
        }
        return true;
    }
    std::vector<bool> answer() { return _answer; }

  private:
    int _n;
    std::vector<bool> _answer;
    internal::scc_graph scc;
};

} // namespace acl



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string p, cnf;
    int n, m;
    cin >> p >> cnf >> n >> m;
    acl::two_sat sat(n);
    while (m--) {
        int x, y, z;
        cin >> x >> y >> z;
        sat.add_clause(abs(x) - 1, x > 0, abs(y) - 1, y > 0);
    }
    if (!sat.satisfiable()) {
        cout << "s UNSATISFIABLE\n";
        return 0;
    }
    auto answer = sat.answer();
    cout << "s SATISFIABLE\nv ";
    for (int i = 0; i < n; i++) cout << (answer[i] ? i + 1 : -i - 1) << ' ';
    cout << "0\n";
}
