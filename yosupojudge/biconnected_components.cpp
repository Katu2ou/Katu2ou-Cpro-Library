/*
  <Biconnected Components>
    LowLink で得た DFS 順と low の値を使い，親より前に戻れない部分木で頂点のスタックを区切る．
    各連結成分を再び同じ順序でたどり，二重頂点連結成分の頂点列を返す．孤立点は単独の成分．
    平行辺は親の辺番号で判別する．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  graph/graph-template.cpp, graph/lowlink.cpp
    https://judge.yosupo.jp/problem/biconnected_components

    [関数の引数と返り値]
      main() → int  各二重頂点連結成分の頂点数と頂点列を出力する．正常終了時は 0．
      biconnected(const WGraph<int>& g) → vector<vector<int>>  隣接リスト g の二重頂点連結成分ごとの頂点列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．
      dfs(auto&& self, int u)（biconnected 内） → void  u から DFS し成分の境界でスタックから頂点を取り出す．

    Edge
      Edge()  既定の初期状態を作る．
      Edge(int _to)  端点と指定された重み・辺番号を保持する．
      Edge(int _to, T _cost)  端点と指定された重み・辺番号を保持する．
      Edge(int _from, int _to, int _index)  端点と指定された重み・辺番号を保持する．
      Edge(int _from, int _to, int _index, T _cost)  端点と指定された重み・辺番号を保持する．
      operator<(const Edge<T>& other) → bool  左右の値を比較した真偽値．
      operator=(const int& x) → Edge&  左辺を更新してその参照を返す．
      operator int() → int  辺の行き先となる頂点番号．

    LowLink
      LowLink(const WGraph<T>& G_)  グラフ G_ の訪問順・lowlink・橋・関節点の情報を構築する．
      dfs(int id, int k, int par) → int  親 par から id に順番 k で入り，探索後の次の訪問番号を返す．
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
/*
- 重みなしグラフ・重み付きグラフ (Graph, WGraph)

    - Edge : 重み付きの場合やindexを保管する必要がある場合などに使う
*/

template<typename T>
struct Edge{
    int from, to, index;
    T cost;
    Edge() : from(-1), to(-1), index(-1), cost(0) {}
    Edge(int _to) : from(-1), to(_to), index(-1), cost(0) {}
    Edge(int _to, T _cost) : from(-1), to(_to), index(-1), cost(_cost) {}
    Edge(int _from, int _to, int _index) : from(_from), to(_to), index(_index), cost(0) {}
    Edge(int _from, int _to, int _index, T _cost)
        : from(_from), to(_to), index(_index), cost(_cost) {}
    bool operator<(const Edge<T>& other) const {
        return cost < other.cost;
    }
    Edge &operator=(const int &x) {
        to = x;
        return *this;
    }
    operator int() const { return to; }
};
using Graph = vector<vector<int>>; //重みなしグラフ(行き先のみを情報にもつ)
template <typename T>
using WGraph = vector<vector<Edge<T>>>; //重みを持つグラフ

template <typename T>
struct LowLink {
    const WGraph<T> &G;
    vector<int> used, ord, low;
    vector<int> aps;  // 関節点の集合
    vector<int> bridges; //橋である辺のindexの集合
    LowLink(const WGraph<T> &G_) : G(G_) {
        used.assign(G.size(), 0);
        ord.assign(G.size(), 0);
        low.assign(G.size(), 0);
        int k = 0;
        for (int i = 0; i < (int)G.size(); i++) {
            if (!used[i]) k = dfs(i, k, -1);
        }
        sort(aps.begin(), aps.end()); // 必要ならソートする
        sort(bridges.begin(), bridges.end()); // 必要ならソートする
    }
    int dfs(int id, int k, int par) { // id:探索中の頂点, k:dfsで何番目に探索するか, par:親への辺の番号
        used[id] = true;
        ord[id] = k++;
        low[id] = ord[id];
        bool is_aps = false;
        int count = 0; // 子の数
        for (auto &e : G[id]) {
            if (!used[e.to]) {
                count++;
                k = dfs(e.to, k, e.index);
                low[id] = min(low[id], low[e.to]);
                if (par != -1 && ord[id] <= low[e.to]) is_aps = true;
                if (ord[id] < low[e.to]) bridges.emplace_back(e.index); // 条件を満たすので橋
            } else if (e.index != par) { // eが後退辺の時
                low[id] = min(low[id], ord[e.to]);
            }
        }
        if (par == -1 && count >= 2) is_aps = true;
        if (is_aps) aps.push_back(id);
        return k;
    }
};


vector<vector<int>> biconnected(const WGraph<int>& g) {
    LowLink<int> low(g);
    vector<vector<int>> ans;
    vector<int> st;
    vector<char> seen(g.size());
    auto dfs = [&](auto&& self, int u) -> void {
        seen[u] = 1;
        st.push_back(u);
        for (auto e : g[u])
            if (!seen[e.to]) {
                self(self, e.to);
                if (low.low[e.to] >= low.ord[u]) {
                    ans.push_back({u});
                    do {
                        ans.back().push_back(st.back());
                        st.pop_back();
                    } while (ans.back().back() != e.to);
                }
            }
    };
    for (int u = 0; u < (int)g.size(); u++)
        if (!seen[u]) {
            int before = ans.size();
            dfs(dfs, u);
            st.pop_back();
            if (before == (int)ans.size()) ans.push_back({u});
        }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    WGraph<int> g(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].emplace_back(u, v, i);
        g[v].emplace_back(v, u, i);
    }
    auto ans = biconnected(g);
    cout << ans.size() << '\n';
    for (auto& part : ans) {
        cout << part.size() << ' ';
        print_vec(part);
    }
}
