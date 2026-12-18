/*
  <木の重心 | TreeCentroid>
    頂点を 1 つ取り除いたとき，全ての残りの連結成分が元の頂点数の半分以下になる頂点を列挙する．
    葉側の各部分木と親側の成分のうち，最大の大きさを調べる．

    [使い方]
      TreeCentroid tree(n);  頂点番号は 0,...,n-1．
      tree.add_edge(u,v) は無向辺を 1 本追加する．両方向への登録は内部で行う．
      tree.build() は 0 を根に DFS し，重心の頂点番号を vector<int> で返す．tree.centroids にも残る．
        空なら空配列．空でない木の重心は 1 個または隣り合う 2 個で，列挙順は DFS の帰りがけ順．
      tree.subtree_size[v] は 0 を根としたときの v 自身を含む部分木の頂点数．

    [使用例]
      TreeCentroid tree(4);
      tree.add_edge(0, 1); tree.add_edge(1, 2); tree.add_edge(2, 3);
      auto centers = tree.build();  // {2, 1}

    [計算量・制約]
      辺追加は償却 O(1)，構築は O(n) 時間・空間．辺は重複なく与える．
      親への辺だけを飛ばす再帰 DFS なので，閉路のある入力には使えない．

    [参照] https://ferin-tech.hatenablog.com/entry/2020/03/06/162311
*/

struct TreeCentroid {
    int n;
    vector<vector<int>> g;
    vector<int> subtree_size;
    vector<int> centroids;

    TreeCentroid(int n_) : n(n_), g(n_), subtree_size(n_, 0) {}

    void add_edge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void dfs(int v, int p) {
        subtree_size[v] = 1;

        // v を取り除いたときにできる成分の最大サイズ
        int max_component_size = 0;

        for (int to : g[v]) {
            if (to == p) continue;

            dfs(to, v);

            subtree_size[v] += subtree_size[to];
            max_component_size = max(max_component_size, subtree_size[to]);
        }

        // 親側の成分サイズ
        int parent_side_size = n - subtree_size[v];
        max_component_size = max(max_component_size, parent_side_size);

        if (max_component_size <= n / 2) {
            centroids.push_back(v);
        }
    }

    vector<int> build() {
        centroids.clear();
        if (n == 0) return centroids;

        dfs(0, -1);
        return centroids;
    }
};