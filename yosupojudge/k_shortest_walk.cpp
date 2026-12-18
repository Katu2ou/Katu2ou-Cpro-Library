/*
  <K-Shortest Walk>
    始点 s から終点 t へのウォークの長さを小さい順に K 個求める．同長や閉路を許す．
    逆向きの最短路木から外れる辺の超過コストを永続左偏ヒープにまとめ，優先度付きキューで列挙する．
    k_shortest_walk(g,s,t,k) は足りない箇所を −1 で埋める．辺重みは非負とする．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  graph/dijkstra-new.cpp
    https://judge.yosupo.jp/problem/k_shortest_walk

    [関数の引数と返り値]
      main() → int  短い方から K 個の歩道長を出力する．不足分は −1．正常終了時は 0．
      dijkstra(vector<vector<Edge<T>>>& g, int start = 0) → vector<T>
        g の start からの最短距離の列．到達不能な頂点は −1．
      dijkstra_restore(vector<vector<Edge<T>>>& g, int start = 0) → vector<pair<T, int>>
        各頂点への (最短距離, 直前の頂点) の列．到達不能なら (−1,−1)．
      k_shortest_walk(const vector<vector<Edge<ll>>>& g, int s, int t, int k) → vector<ll>
        g の s から t への歩道長の小さい順 k 個．不足分は −1．
      add(ll base, int i)（k_shortest_walk 内） → void
        ヒープ節点 i があれば基準長 base に追加費用を足して候補に入れる．

    SideHeap
      merge(int a, int b) → int  2 個のヒープ a,b を併合した根の番号．
      insert(int h, ll cost, int to) → int  追加費用 cost，遷移先 to の候補を h に挿入した新しい根番号．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


template<class T>struct Edge{int to;T cost;};
/*
  <Dijkstra / ダイクストラ法>
    - 非負重み付きグラフにおける単一始点最短路を求める
    - priority_queue を用いて O(E log V) で動作する
    - 有向グラフ・無向グラフのどちらにも使える
      無向グラフの場合は両方向に辺を追加する

    [前提]
        - すべての辺重みは 0 以上であること
        - 負辺があるグラフには使えない
        - 距離型 T は以下を満たすこと
            - T(0), T(-1) が使える
            - +, <, == が使える
            - priority_queue の比較に使える

    [グラフの型]
        - vector<vector<Edge<T>>> g

        - Edge<T> は例えば次のような構造体を想定する

            template <typename T>
            struct Edge {
                int to;
                T cost;
            };

        - g[v] は頂点 v から出る辺の一覧
        - 辺 e について
            e.to   : 行き先
            e.cost : 辺重み

    [実装/関数]
        - vector<T> dijkstra(vector<vector<Edge<T>>> &g, int start = 0)

            始点 start から各頂点への最短距離を返す．

            返り値 dist について，
                dist[v] = start から v への最短距離
                dist[v] = -1 なら v は到達不能

        - vector<pair<T, int>> dijkstra_restore(vector<vector<Edge<T>>> &g, int start = 0)

            始点 start から各頂点への最短距離と，最短路復元用の親を返す．

            返り値 res について，
                res[v].first  = start から v への最短距離
                res[v].second = 最短路上で v の直前に来る頂点

            start については
                res[start].first = 0
                res[start].second = -1

            到達不能な頂点 v については
                res[v].first = -1
                res[v].second = -1

    [経路復元]
        - dijkstra_restore の返り値 res を用いると，
          start から goal への最短路を次のように復元できる．

            vector<int> path;
            for (int v = goal; v != -1; v = res[v].second) {
                path.push_back(v);
            }
            reverse(path.begin(), path.end());

        - ただし，res[goal].first == -1 の場合，goal は到達不能である．

    [計算時間]
        - O(E log V)

    [メモリ]
        - O(V + E)

    [備考]
        - 未到達を T(-1) で表しているため，T は signed integer 型が自然
          例: int, long long
        - unsigned 型や modint 型には適さない
        - 距離のオーバーフローには注意する
        - 負辺がある場合は Bellman-Ford などを使う
        - dijkstra_restore は「最短路そのもの」を返すのではなく，
          各頂点に対する直前の頂点を返す

    [verified at]
        - g++ 14.2.0, -std=gnu++23
        - ランダム有向グラフ 5000 ケースで Floyd-Warshall と比較
*/

template <typename T>
vector<T> dijkstra(vector<vector<Edge<T>>> &g, int start = 0){
    using P = pair<T, int>;
    int N = (int)g.size();
    vector<T> d(N, T(-1));
    priority_queue<P, vector<P>, greater<P>> pq;
    d[start] = 0;
    pq.emplace(0, start);
    while(!pq.empty()){
        P p = pq.top();
        pq.pop();
        int cur = p.second;
        if(d[cur] < p.first) continue;
        for(auto dst : g[cur]){
            if(d[dst.to] == T(-1) || d[cur] + dst.cost < d[dst.to]){
                d[dst.to] = d[cur] + dst.cost;
                pq.emplace(d[dst.to],dst.to);
            }
        }
    }
    return d;
}


template <typename T>
vector<pair<T, int>> dijkstra_restore(vector<vector<Edge<T>>> &g, int start = 0) {
  int N = (int)g.size();
  using P = pair<T, int>;
  vector<P> d(N, P{-1, -1});
  priority_queue<P, vector<P>, greater<P>> Q;
  d[start].first = 0;
  Q.push({0, start});
  while (!Q.empty()) {
    auto p = Q.top();
    Q.pop();
    int cur = p.second;
    T dc = d[cur].first;
    if (dc < T(p.first)) continue;
    for (auto dst : g[cur]) {
      if (d[dst.to].first == T(-1) || dc + dst.cost < d[dst.to].first) {
        d[dst.to] = P{dc + dst.cost, cur};
        Q.push({dc + dst.cost, dst.to});
      }
    }
  }
  return d;
}


struct SideHeap {
    struct Node {
        ll cost;
        int to, left, right, rank;
    };
    deque<Node> nodes{{0, -1, 0, 0, 0}};
    int merge(int a, int b) {
        if (!a || !b) return a + b;
        if (nodes[a].cost > nodes[b].cost) swap(a, b);
        Node p = nodes[a];
        p.right = merge(p.right, b);
        if (nodes[p.left].rank < nodes[p.right].rank) swap(p.left, p.right);
        p.rank = nodes[p.right].rank + 1;
        nodes.push_back(p);
        return nodes.size() - 1;
    }
    int insert(int h, ll cost, int to) {
        nodes.push_back({cost, to, 0, 0, 1});
        return merge(h, nodes.size() - 1);
    }
};
vector<ll> k_shortest_walk(const vector<vector<Edge<ll>>>& g, int s, int t, int k) {
    int n = g.size();
    vector<vector<Edge<ll>>> rg(n);
    for (int i = 0; i < n; i++)
        for (auto [j, c] : g[i]) rg[j].push_back({i, c});
    auto d = dijkstra_restore(rg, t);
    if (d[s].first < 0) return vector<ll>(k, -1);
    vector<vector<int>> child(n);
    vector<int> heap(n);
    for (int i = 0; i < n; i++)
        if (d[i].second != -1) child[d[i].second].push_back(i);
    SideHeap h;
    vector<int> order{t};
    for (int z = 0; z < (int)order.size(); ++z) {
        int u = order[z];
        bool used = false;
        for (auto [v, w] : g[u])
            if (d[v].first >= 0) {
                ll delta = w + d[v].first - d[u].first;
                // 最短路木の辺と同じ並行辺があっても，取り除くのは 1 本だけ．
                if (!used && d[u].second == v && delta == 0) {
                    used = true;
                    continue;
                }
                heap[u] = h.insert(heap[u], delta, v);
            }
        for (int v : child[u]) {
            heap[v] = heap[u];
            order.push_back(v);
        }
    }
    using P = pair<ll, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    auto add = [&](ll base, int i) {
        if (i) pq.emplace(base + h.nodes[i].cost, i);
    };
    vector<ll> ans{d[s].first};
    add(ans[0], heap[s]);
    while (!pq.empty() && (int)ans.size() < k) {
        auto [cost, i] = pq.top();
        pq.pop();
        ans.push_back(cost);
        auto p = h.nodes[i];
        add(cost - p.cost, p.left);
        add(cost - p.cost, p.right);
        add(cost, heap[p.to]);
    }
    ans.resize(k, -1);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t, k;
    cin >> n >> m >> s >> t >> k;
    vector<vector<Edge<ll>>> g(n);
    while (m--) {
        int u, v;
        ll c;
        cin >> u >> v >> c;
        g[u].push_back({v, c});
    }
    for (auto c : k_shortest_walk(g, s, t, k)) cout << c << '\n';
}
