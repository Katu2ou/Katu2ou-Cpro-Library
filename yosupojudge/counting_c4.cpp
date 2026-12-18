/*
  <Counting $C _ 4$'s>
    各辺が参加する長さ 4 の単純閉路を数える．
    多重辺をまとめ，次数と頂点番号による大小で閉路を担当する最大頂点を決める．
    2 辺のパスを端点ごとに集計し，同じ中継点の寄与を引く．時間 O(M√M+N)，領域 O(N+M)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/counting_c4

    [関数の引数と返り値]
      main() → int  各辺を含む長さ 4 の単純閉路数を出力する．正常終了時は 0．
      count_c4(int n, const vector<pair<int, int>>& edges) → vector<ll>
        edges の各辺を含む長さ 4 の単純閉路の個数の列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．
      less_vertex(int a, int b)（count_c4 内） → bool  (次数, 頂点番号) で a が b より小さいか．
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
vector<ll> count_c4(int n, const vector<pair<int, int>>& edges) {
    map<pair<int, int>, int> index;
    vector<int> ids, weight;
    vector<vector<pair<int, int>>> g(n);
    for (auto [u, v] : edges) {
        if (u == v) {
            ids.push_back(-1);
            continue;
        }
        if (u > v) swap(u, v);
        auto [it, fresh] = index.emplace(make_pair(u, v), index.size());
        int e = it->second;
        if (fresh) {
            g[u].emplace_back(v, e);
            g[v].emplace_back(u, e);
            weight.push_back(0);
        }
        weight[e]++;
        ids.push_back(e);
    }
    auto less_vertex = [&](int a, int b) {
        return g[a].size() != g[b].size() ? g[a].size() < g[b].size() : a < b;
    };
    vector<ll> total(n), res(weight.size());
    for (int v = 0; v < n; v++) {
        for (auto [u, e] : g[v])
            if (less_vertex(u, v))
                for (auto [w, f] : g[u])
                    if (less_vertex(w, v)) total[w] += 1LL * weight[e] * weight[f];
        for (auto [u, e] : g[v])
            if (less_vertex(u, v))
                for (auto [w, f] : g[u])
                    if (less_vertex(w, v)) {
                        ll other = total[w] - 1LL * weight[e] * weight[f];
                        res[e] += other * weight[f];
                        res[f] += other * weight[e];
                    }
        for (auto [u, e] : g[v])
            if (less_vertex(u, v))
                for (auto [w, f] : g[u]) total[w] = 0;
    }
    vector<ll> ans;
    for (int id : ids) ans.push_back(id < 0 ? 0 : res[id]);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v;
    print_vec(count_c4(n, edges));
}
