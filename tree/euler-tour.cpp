/*
  <Euler Tour | 部分木の区間化とダブリング LCA>
    木を DFS の初訪問順に並べて部分木を連続区間にし，祖先表で最小共通祖先と距離を求める．
    現状の std::bit_width(n) は n が int のため標準 C++20 では型が合わない．
    利用時は std::bit_width(static_cast<unsigned>(n)) のように符号なし型を渡す．

    [使い方]
      EulerTour et(g,root);  g は空でない木の vector<vector<int>>．頂点は 0 始まり，根の既定値は 0．
      et.tin[v] は初訪問の順位，et.tout[v] は部分木の直後の順位．et.ranges[v] は {tin[v],tout[v]}．
        頂点値を配列の tin[v] 番目に置くと，部分木は半開区間 [tin[v],tout[v]) に対応する．
      et.preorder_idx(v) は tin[v]，et.postorder_idx(v) は tout[v]-1（部分木の最後の初訪問順位）．
      et.euler は帰りがけにも親を記録した長さ 2n-1 の列．et.first[v] はこの列での初出位置．
      et.depth[v] は根からの辺数，et.up[k][v] は 2^k 個上の祖先（なければ -1）．
      et.is_ancestor(a,b) は a 自身を含めて b が a の部分木にあるかを返す．
      et.subtree_size(v) は部分木の頂点数，et.lca(u,v) は最小共通祖先，et.dist(u,v) は辺数距離．

    [使用例]
      vector<vector<int>> g{{1,2}, {0}, {0}};
      EulerTour et(g);
      auto [l, r] = et.ranges[1];  // [1, 2)
      int w = et.lca(1, 2);         // 0
      int d = et.dist(1, 2);        // 2

    [計算量・制約]
      C++20 の <bit> を使用．前処理の時間・空間 O(n log(n+1))．lca と dist は O(log(n+1))，
      祖先判定・部分木サイズ・区間の参照は O(1)．再帰 DFS の深さは最大 n．

    [作成] ChatGPT
*/

struct EulerTour {
    int n, LOG;
    std::vector<int> depth, tin, tout, euler, first;
    std::vector<std::array<int, 2>> ranges;          // [tin, tout)
    std::vector<std::vector<int>> up;                // up[k][v]

    explicit EulerTour(const std::vector<std::vector<int>>& g,
                          int root = 0) : n(g.size()) {

        LOG = std::bit_width(n);
        depth.assign(n, 0);
        tin.assign(n, 0);
        tout.assign(n, 0);
        first.assign(n, -1);
        up.assign(LOG, std::vector<int>(n, -1));
        ranges.assign(n, {0,0});
        euler.reserve(2*n-1);

        int timer = 0;
        auto dfs = [&](auto&& self, int v, int p)->void {
            tin[v] = timer++;
            first[v] = euler.size();
            euler.push_back(v);
            up[0][v] = p;
            for (int k=1; k<LOG; ++k)
                up[k][v] = (up[k-1][v] == -1) ? -1 : up[k-1][ up[k-1][v] ];

            for (int to : g[v]) if (to != p){
                depth[to] = depth[v] + 1;
                self(self, to, v);
                euler.push_back(v);                   // 戻り
            }
            tout[v] = timer;
            ranges[v] = { tin[v], tout[v] };
        };
        dfs(dfs, root, -1);
    }

    /* ---- basic helpers ---- */
    bool is_ancestor(int a, int b) const {           // a が b の祖先？
        return tin[a] <= tin[b] && tout[b] <= tout[a];
    }
    int lca(int u, int v) const {
        if (is_ancestor(u, v)) return u;
        if (is_ancestor(v, u)) return v;
        for (int k = LOG-1; k >= 0; --k)
            if (up[k][u] != -1 && !is_ancestor(up[k][u], v))
                u = up[k][u];
        return up[0][u];
    }
    int dist(int u, int v) const {
        int w = lca(u,v);
        return depth[u] + depth[v] - 2*depth[w];
    }
    int subtree_size(int v) const { return tout[v] - tin[v]; }   // 頂点数
    int preorder_idx(int v) const { return tin[v]; }
    int postorder_idx(int v)  const { return tout[v]-1; }
};