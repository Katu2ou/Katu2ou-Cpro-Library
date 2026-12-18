/*
  <Cycle Detection (Undirected)>
    find_cycle(n,edges,false) は閉路の頂点列と辺番号列を返す．閉路がなければ両方空．
    親に戻る辺は番号で判別し，多重辺と自己ループも扱う．時間・空間ともに O(N+M)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  graph/cycle-detection.cpp
    https://judge.yosupo.jp/problem/cycle_detection_undirected

    [関数の引数と返り値]
      main() → int  無向閉路の頂点列と辺番号列を出力する．存在しなければ −1．正常終了時は 0．
      find_cycle(int n, const vector<pair<int, int>>& edges, bool directed) → pair<vector<int>, vector<int>>
        directed で有向・無向を指定し (閉路の頂点列, 辺番号列) を返す．なければ空の組．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．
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
// graph/cycle-detection.cpp の 3 色 DFS を辺番号付きの反復版に拡張．
pair<vector<int>, vector<int>> find_cycle(int n, const vector<pair<int, int>>& edges,
                                          bool directed) {
    vector<vector<pair<int, int>>> g(n);
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [u, v] = edges[i];
        g[u].emplace_back(v, i);
        if (!directed) g[v].emplace_back(u, i);
    }
    vector<int> state(n), next(n), via(n, -1), parent(n, -1), st;
    for (int root = 0; root < n; root++) {
        if (state[root]) continue;
        state[root] = 1;
        st.push_back(root);
        while (!st.empty()) {
            int v = st.back();
            if (next[v] == int(g[v].size())) {
                state[v] = 2;
                st.pop_back();
                continue;
            }
            auto [u, id] = g[v][next[v]++];
            if (id == via[v] || state[u] == 2) continue;
            if (!state[u]) {
                via[u] = id;
                parent[u] = v;
                state[u] = 1;
                st.push_back(u);
                continue;
            }
            vector<int> vs{v}, es{id};
            for (int w = v; w != u; w = parent[w]) {
                vs.push_back(parent[w]);
                es.push_back(via[w]);
            }
            reverse(vs.begin(), vs.end());
            reverse(es.begin(), es.end());
            return {vs, es};
        }
    }
    return {};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v;
    auto [vertices, ids] = find_cycle(n, edges, false);
    if (ids.empty()) {
        cout << -1 << '\n';
        return 0;
    }
    cout << ids.size() << '\n';
    print_vec(vertices);
    print_vec(ids);
}
