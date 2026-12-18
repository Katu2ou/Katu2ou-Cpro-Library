/*
  <Chordal Graph Recognition>
    最大隣接探索で弦グラフを判定する．先に選んだ隣接点がクリークをなすかを順に検査する．
    chordal_recognition(g) は成功時に完全消去順を返す．失敗時は BFS により弦のない閉路を返す．
    隣接リストをソートして辺の有無を検査する．時間 O((N+M) log(N+M))．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/chordal_graph_recognition

    [関数の引数と返り値]
      main() → int  弦グラフの判定と，完全消去順または反例の誘導閉路を出力する．正常終了時は 0．
      chordal_recognition(vector<vector<int>> g) → pair<bool, vector<int>>
        (弦グラフか, 成功時は完全消去順，失敗時は弦のない誘導閉路)．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．
      has(int i, int j)（chordal_recognition 内） → bool  頂点 i,j が隣接するか．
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
pair<bool, vector<int>> chordal_recognition(vector<vector<int>> g) {
    int n = g.size();
    for (auto& adj : g) sort(adj.begin(), adj.end());
    auto has = [&](int i, int j) { return binary_search(g[i].begin(), g[i].end(), j); };
    priority_queue<pair<int, int>> pq;
    vector<int> score(n), pos(n, -1), order;
    for (int i = 0; i < n; i++) pq.emplace(0, i);
    while (!pq.empty()) {
        int v = pq.top().second;
        pq.pop();
        if (pos[v] != -1) continue;
        pos[v] = order.size();
        order.push_back(v);
        int u = -1;
        for (int w : g[v]) {
            if (pos[w] == -1)
                pq.emplace(++score[w], w);
            else if (u < 0 || pos[w] > pos[u])
                u = w;
        }
        if (u < 0) continue;
        for (int w : g[v])
            if (w != u && pos[w] >= 0 && !has(u, w)) {
                vector<int> prev(n, -1);
                queue<int> q;
                q.push(u);
                prev[u] = u;
                while (!q.empty()) {
                    int x = q.front();
                    q.pop();
                    for (int y : g[x])
                        if (prev[y] < 0 && y != v && (y == w || !has(v, y))) {
                            prev[y] = x;
                            q.push(y);
                        }
                }
                vector<int> cycle{v};
                for (int x = w; x != u; x = prev[x]) cycle.push_back(x);
                cycle.push_back(u);
                return {false, cycle};
            }
    }
    reverse(order.begin(), order.end());
    return {true, order};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    auto [ok, seq] = chordal_recognition(g);
    if (ok)
        cout << "YES\n";
    else
        cout << "NO\n" << seq.size() << '\n';
    print_vec(seq);
}
