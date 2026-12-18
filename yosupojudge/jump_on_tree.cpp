/*
  <Jump on Tree>
    木上の u から v への経路を最小共通祖先で分ける．
    経路の前半は u から，後半は v から必要な辺数だけ上がる．範囲外は −1．各 O(log N)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  tree/euler-tour.cpp
    https://judge.yosupo.jp/problem/jump_on_tree

    [関数の引数と返り値]
      main() → int  u から v へ i 辺進んだ頂点を出力する．範囲外は −1．正常終了時は 0．
      jump(const EulerTour& et, int u, int v, int i) → int  木 et の u→v 上を i 辺進んだ頂点．範囲外は −1．

    EulerTour
      EulerTour(const vector<vector<int>>& g, int root = 0)  木 g を root から巡回して各頂点の時刻と祖先を前計算する．
      is_ancestor(int a, int b) → bool  a が b の祖先か．a=b も真．
      lca(int u, int v) → int  2 頂点の最近共通祖先．
      dist(int u, int v) → int  u,v 間の木上の距離．
      subtree_size(int v) → int  v を根とする部分木の頂点数．
      preorder_idx(int v) → int  v の行きがけ順の番号．
      postorder_idx(int v) → int  v の帰りがけ順の番号．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


/*
  <euler-tour>

    [実装/関数]
        - EulerTour et(vector<vector<int>> g, int root = 0)

        - vector<int> tin : 頂点vを初めて訪れた時刻(0,1,2,3,...,n-1)
        - vector<int> tout : 頂点vを抜けた直後の時刻(抜けた時のtinの値+1)
        - vector<int> euler : DFSの訪問順(サイズ2n-1 : 葉に対する値は1回のみ含む)
        - bool is_ancestor(int a, int b) : aがbの祖先であるか
        - int lca(int u, int v) : u,vの最小共通祖先
        - int dist(int u, int v) : uとvの辺数距離
        - int subtree_size(int v) : vを根とする部分木の頂点数

    [計算時間]
        -

    [備考]
        -

    [参照]
        - chatgpt

    [verified at]
        -

    [使用例]


*/
struct EulerTour {
    int n, LOG;
    std::vector<int> depth, tin, tout, euler, first;
    std::vector<std::array<int, 2>> ranges;  // [tin, tout)
    std::vector<std::vector<int>> up;        // up[k][v]

    explicit EulerTour(const std::vector<std::vector<int>>& g, int root = 0) : n(g.size()) {
        LOG = 32 - __builtin_clz(n);
        depth.assign(n, 0);
        tin.assign(n, 0);
        tout.assign(n, 0);
        first.assign(n, -1);
        up.assign(LOG, std::vector<int>(n, -1));
        ranges.assign(n, {0, 0});
        euler.reserve(2 * n - 1);

        int timer = 0;

        vector<int> stack{root}, next(n);
        while (!stack.empty()) {
            int v = stack.back();
            if (!next[v]) {
                tin[v] = timer++;
                first[v] = euler.size();
                euler.push_back(v);
                for (int k = 1; k < LOG; ++k) {
                    int u = up[k - 1][v];
                    if (u != -1) up[k][v] = up[k - 1][u];
                }
            }
            if (next[v] == int(g[v].size())) {
                tout[v] = timer;
                ranges[v] = {tin[v], tout[v]};
                stack.pop_back();
                if (!stack.empty()) euler.push_back(stack.back());
            } else {
                int to = g[v][next[v]++];
                if (to == up[0][v]) continue;
                up[0][to] = v;
                depth[to] = depth[v] + 1;
                stack.push_back(to);
            }
        }
    }

    /* ---- basic helpers ---- */
    bool is_ancestor(int a, int b) const {  // a が b の祖先？
        return tin[a] <= tin[b] && tout[b] <= tout[a];
    }
    int lca(int u, int v) const {
        if (is_ancestor(u, v)) return u;
        if (is_ancestor(v, u)) return v;
        for (int k = LOG - 1; k >= 0; --k)
            if (up[k][u] != -1 && !is_ancestor(up[k][u], v)) u = up[k][u];
        return up[0][u];
    }
    int dist(int u, int v) const {
        int w = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[w];
    }
    int subtree_size(int v) const { return tout[v] - tin[v]; }  // 頂点数
    int preorder_idx(int v) const { return tin[v]; }
    int postorder_idx(int v) const { return tout[v] - 1; }
};


int jump(const EulerTour& et, int u, int v, int i) {
    int a = et.lca(u, v), first = et.depth[u] - et.depth[a],
        dist = first + et.depth[v] - et.depth[a];
    if (i < 0 || i > dist) return -1;
    if (i > first) {
        u = v;
        i = dist - i;
    }
    for (int h = 0; i; i >>= 1, ++h)
        if (i & 1) u = et.up[h][u];
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    EulerTour et(g);
    while (q--) {
        int u, v, i;
        cin >> u >> v >> i;
        cout << jump(et, u, v, i) << '\n';
    }
}
