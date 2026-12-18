/*
  <Maximum Independent Set in a Bipartite Graph>
    二部グラフの最大流の後，残余グラフの始点からの到達可能性を min_cut で求める．
    到達できる左頂点と到達できない右頂点を選ぶと，最小頂点被覆の補集合を得る．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/maxflow.cpp
    https://judge.yosupo.jp/problem/bipartite_independent_set

    [関数の引数と返り値]
      main() → int  最大独立集合の大きさと頂点列を出力する．正常終了時は 0．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．

    acl::mf_graph
      mf_graph()  既定の初期状態を作る．
      mf_graph(int n)  指定された頂点数で辺のないグラフを作る．
      add_edge(int from, int to, Cap cap) → int  容量と始点・終点を指定して有向辺を加え，追加順の辺番号を返す．
      get_edge(int i) → edge  辺番号に対応する端点・容量・現在の流量などの情報．
      edges() → vector<edge>  追加順の全辺の現在の情報．
      change_edge(int i, Cap new_cap, Cap new_flow) → void  辺 i の容量と流量を new_cap, new_flow に変更する．
      flow(int s, int t) → Cap  s から t に追加で流せた量．flow_limit は追加量の上限．
      flow(int s, int t, Cap flow_limit) → Cap  s から t に追加で流せた量．flow_limit は追加量の上限．
      bfs()（flow 内） → void  残余容量のある辺をたどって距離ラベルを作る．
      dfs(auto self, int v, Cap up)（flow 内） → Cap  距離ラベルに沿って増加路を探索し，追加できた流量を返す．
      min_cut(int s) → vector<bool>  残余グラフで s から到達できるかを頂点順に並べた列．
      residual_graph() → vector<vector<residual_edge>>  現在の残余グラフの情報．

    acl::internal::simple_queue
      reserve(int n) → void  n 要素分の領域を確保する．
      size() → int  要素数．
      empty() → bool  空なら true．
      push(const T& t) → void  t を末尾に加える．
      front() → T&  先頭要素．
      clear() → void  全要素を取り除く．
      pop() → void  先頭を取り除く．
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
  <Math>
    -

    [実装/関数]
        - mf_graph<Cap> graph(int n) : n頂点0辺のグラフを作る(Capは容量の型)
            - Capはint or ll
        - int graph.add_edge(int from, int to, Cap cap)
            : fromからtoへ最大容量cap,流量0の辺を追加し，何番目に追加された辺か返す．
            (0 <= cap)
        - Cap graph.flow(int s, int t)
            : sからtへ流せるだけ流し，流せた量を返す．
        - Cap graph.flow(int s, int t, Cap flow_limit)
            : sからtへ流量flow_limitに達するまで流せるだけ流し，流せた量を返す．
            (s\neq t)
        - vector<bool> graph.min_cut(int s)
            : 長さnのvectorを返す．i番目の要素には，頂点sからiへ残余グラフで到達可能な時
            のみtrueを返す．
        - struct edge<Cap,Cost>::edge {
            int from, to;
            Cap cap, flow;
        };
            - mf_graph<Cap>::edge graph.get_edge(int i)
            - vector<mf_graph<Cap>::edge> graph.edges()
                : 今の内部の辺の状態を返す(辺を追加した順)
        - void graph.change_edge(int i, Cap new_cap, Cap new_flow)
            : i番目に追加された辺の容量,流量を変更する．

        - struct residual_edge {
                int to;
                Cap cap;
            };
        - vector<vector<residual_edge>> graph.residual_graph()
            : 現在の残余グラフを返す．
              返り値の[v]には，残余グラフにおいてvから出る辺が入る．
              各辺eについて，
                - e.to   : 行き先
                - e.cap  : 残余容量
              を表す．
              残余容量が正の辺のみを返す．


    [計算時間]
        - add_edge : ならしO(1)
        - flow :  辺の容量が全て1ならO(min(n^{2/3}m, m^{3/2}))
                  一般にはO(n^2m)
        - min_cut : O(n+m)

    [備考]


    [参照]
        -

    [verified at]
        -

    [使用例]


*/

namespace internal {

template <class T> struct simple_queue {
    std::vector<T> payload;
    int pos = 0;
    void reserve(int n) { payload.reserve(n); }
    int size() const { return int(payload.size()) - pos; }
    bool empty() const { return pos == int(payload.size()); }
    void push(const T& t) { payload.push_back(t); }
    T& front() { return payload[pos]; }
    void clear() {
        payload.clear();
        pos = 0;
    }
    void pop() { pos++; }
};

}  // namespace internal

template <class Cap> struct mf_graph {
  public:
    mf_graph() : _n(0) {}
    mf_graph(int n) : _n(n), g(n) {}

    int add_edge(int from, int to, Cap cap) {
        assert(0 <= from && from < _n);
        assert(0 <= to && to < _n);
        assert(0 <= cap);
        int m = int(pos.size());
        pos.push_back({from, int(g[from].size())});
        int from_id = int(g[from].size());
        int to_id = int(g[to].size());
        if (from == to) to_id++;
        g[from].push_back(_edge{to, to_id, cap});
        g[to].push_back(_edge{from, from_id, 0});
        return m;
    }

    struct edge {
        int from, to;
        Cap cap, flow;
    };

    edge get_edge(int i) {
        int m = int(pos.size());
        assert(0 <= i && i < m);
        auto _e = g[pos[i].first][pos[i].second];
        auto _re = g[_e.to][_e.rev];
        return edge{pos[i].first, _e.to, _e.cap + _re.cap, _re.cap};
    }
    std::vector<edge> edges() {
        int m = int(pos.size());
        std::vector<edge> result;
        for (int i = 0; i < m; i++) {
            result.push_back(get_edge(i));
        }
        return result;
    }
    void change_edge(int i, Cap new_cap, Cap new_flow) {
        int m = int(pos.size());
        assert(0 <= i && i < m);
        assert(0 <= new_flow && new_flow <= new_cap);
        auto& _e = g[pos[i].first][pos[i].second];
        auto& _re = g[_e.to][_e.rev];
        _e.cap = new_cap - new_flow;
        _re.cap = new_flow;
    }

    Cap flow(int s, int t) {
        return flow(s, t, std::numeric_limits<Cap>::max());
    }
    Cap flow(int s, int t, Cap flow_limit) {
        assert(0 <= s && s < _n);
        assert(0 <= t && t < _n);
        assert(s != t);

        std::vector<int> level(_n), iter(_n);
        internal::simple_queue<int> que;

        auto bfs = [&]() {
            std::fill(level.begin(), level.end(), -1);
            level[s] = 0;
            que.clear();
            que.push(s);
            while (!que.empty()) {
                int v = que.front();
                que.pop();
                for (auto e : g[v]) {
                    if (e.cap == 0 || level[e.to] >= 0) continue;
                    level[e.to] = level[v] + 1;
                    if (e.to == t) return;
                    que.push(e.to);
                }
            }
        };
        auto dfs = [&](auto self, int v, Cap up) {
            if (v == s) return up;
            Cap res = 0;
            int level_v = level[v];
            for (int& i = iter[v]; i < int(g[v].size()); i++) {
                _edge& e = g[v][i];
                if (level_v <= level[e.to] || g[e.to][e.rev].cap == 0) continue;
                Cap d =
                    self(self, e.to, std::min(up - res, g[e.to][e.rev].cap));
                if (d <= 0) continue;
                g[v][i].cap += d;
                g[e.to][e.rev].cap -= d;
                res += d;
                if (res == up) break;
            }
            return res;
        };

        Cap flow = 0;
        while (flow < flow_limit) {
            bfs();
            if (level[t] == -1) break;
            std::fill(iter.begin(), iter.end(), 0);
            while (flow < flow_limit) {
                Cap f = dfs(dfs, t, flow_limit - flow);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }

    std::vector<bool> min_cut(int s) {
        std::vector<bool> visited(_n);
        internal::simple_queue<int> que;
        que.push(s);
        while (!que.empty()) {
            int p = que.front();
            que.pop();
            visited[p] = true;
            for (auto e : g[p]) {
                if (e.cap && !visited[e.to]) {
                    visited[e.to] = true;
                    que.push(e.to);
                }
            }
        }
        return visited;
    }

    struct residual_edge {
        int to;
        Cap cost; // 残余容量
    };

    std::vector<std::vector<residual_edge>> residual_graph() const {
        std::vector<std::vector<residual_edge>> res(_n);

        for (int v = 0; v < _n; v++) {
            for (const auto& e : g[v]) {
                if (e.cap > 0) {
                    res[v].push_back(residual_edge{e.to, e.cap});
                }
            }
        }

        return res;
    }

  private:
    int _n;
    struct _edge {
        int to, rev;
        Cap cap;
    };
    std::vector<std::pair<int, int>> pos;
    std::vector<std::vector<_edge>> g;
};
} // namespace acl



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int l, r, m;
    cin >> l >> r >> m;
    int s = l + r, t = s + 1;
    acl::mf_graph<int> graph(t + 1);
    for (int i = 0; i < l; i++) graph.add_edge(s, i, 1);
    for (int i = 0; i < r; i++) graph.add_edge(l + i, t, 1);
    while (m--) {
        int a, b;
        cin >> a >> b;
        graph.add_edge(a, l + b, 1);
    }
    int f = graph.flow(s, t);
    auto reach = graph.min_cut(s);
    vector<int> ans;
    for (int i = 0; i < l + r; i++)
        if (reach[i] == (i < l)) ans.push_back(i);
    assert(int(ans.size()) == l + r - f);
    cout << ans.size() << '\n';
    print_vec(ans);
}
