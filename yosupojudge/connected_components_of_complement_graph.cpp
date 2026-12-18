/*
  <Connected Components of Complement Graph>
    元グラフの隣接リストを受け取り，補グラフの連結成分を列挙する．
    未訪問集合から隣接しない頂点だけを取り除く．残す判定は元の辺に課金でき，計 O(N+M) 時間．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/connected_components_of_complement_graph

    [関数の引数と返り値]
      main() → int  補グラフの連結成分ごとの頂点列を出力する．正常終了時は 0．
      complement_components(const vector<vector<int>>& g) → vector<vector<int>>  g の補グラフの連結成分ごとの頂点列．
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
vector<vector<int>> complement_components(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> rest(n), seen(n, -1);
    iota(rest.begin(), rest.end(), 0);
    vector<vector<int>> ans;
    while (!rest.empty()) {
        vector<int> q{rest.back()};
        rest.pop_back();
        for (int i = 0; i < int(q.size()); i++) {
            int u = q[i];
            for (int v : g[u]) seen[v] = u;
            int k = 0;
            for (int v : rest) {
                if (seen[v] == u)
                    rest[k++] = v;
                else
                    q.push_back(v);
            }
            rest.resize(k);
        }
        ans.push_back(move(q));
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> graph(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    auto groups = complement_components(graph);
    cout << groups.size() << '\n';
    for (auto& part : groups) {
        cout << part.size() << ' ';
        print_vec(part);
    }
}
