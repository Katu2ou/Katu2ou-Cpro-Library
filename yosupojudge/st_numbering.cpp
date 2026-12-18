/*
  <st-Numbering>
    無向グラフの頂点を s から t まで並べ，中間の各頂点が前後両方に隣接点を持つようにする．
    仮想辺 s→t から DFS を始め，lowlink と符号に従って親の前後に頂点を挿入する．
    st_numbering(g,s,t) は頂点から順位への配列を返し，不可能なら空列を返す．O(N+M)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/st_numbering

    [関数の引数と返り値]
      main() → int  st 番号付けの可否と可能な場合の頂点番号列を出力する．正常終了時は 0．
      st_numbering(const vector<vector<int>>& g, int s, int t) → vector<int>
        s を先頭，t を末尾とする各頂点の番号．構成不能なら空列．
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
vector<int> st_numbering(const vector<vector<int>>& g, int s, int t) {
    int n = g.size();
    if (g[s].empty() || g[t].empty()) return {};
    vector<int> order{s, t}, idx(n, -1), low(n), par(n, -1), pos(n), stack{t};
    idx[s] = low[s] = 0;
    idx[t] = low[t] = 1;
    par[t] = s;
    while (!stack.empty()) {
        int v = stack.back();
        if (pos[v] == (int)g[v].size()) {
            stack.pop_back();
            low[par[v]] = min(low[par[v]], low[v]);
            continue;
        }
        int u = g[v][pos[v]++];
        if (idx[u] < 0) {
            idx[u] = low[u] = order.size();
            par[u] = v;
            order.push_back(u);
            stack.push_back(u);
        } else
            low[v] = min(low[v], idx[u]);
    }
    if ((int)order.size() != n) return {};
    vector<bool> plus(n);
    list<int> seq{s, t};
    vector<list<int>::iterator> it(n);
    it[s] = seq.begin();
    it[t] = next(it[s]);
    for (int i = 2; i < n; i++) {
        int v = order[i], p = par[v];
        if (low[v] >= idx[p]) return {};
        bool after = plus[order[low[v]]];
        it[v] = seq.insert(after ? next(it[p]) : it[p], v);
        plus[p] = !after;
    }
    vector<int> ans(n);
    int cur = 0;
    for (int v : seq) ans[v] = cur++;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m, s, t;
        cin >> n >> m >> s >> t;
        vector<vector<int>> g(n);
        while (m--) {
            int a, b;
            cin >> a >> b;
            g[a].push_back(b);
            g[b].push_back(a);
        }
        auto ans = st_numbering(g, s, t);
        if (ans.empty())
            cout << "No\n";
        else {
            cout << "Yes\n";
            print_vec(ans);
        }
    }
}
