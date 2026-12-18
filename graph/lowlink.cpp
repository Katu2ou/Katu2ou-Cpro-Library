/*
  <LowLink | 無向グラフの関節点と橋>
    DFS で各頂点の訪問順と，子孫から後退辺を高々 1 本使って戻れる最小の訪問順を計算する．

    [使い方]
      graph-template.cpp の Edge<T>, WGraph<T> を先に定義する．重みは使わない．
      LowLink<T> low(g);  無向辺は両向きに入れ，同じ辺番号を index に付ける．構築時に全成分を探索．
      low.aps は関節点の頂点番号，low.bridges は橋の辺番号を昇順に保持する vector<int>．
      low.ord[v] は訪問順，low.low[v] は戻れる最小の訪問順．DFS 木の親 u と子 v を結ぶ辺は
        low.ord[u] < low.low[v] のとき橋になる．

    [使用例]
      WGraph<int> g(3);
      for (int i = 0; i < 2; ++i) {
          g[i].emplace_back(i, i+1, i);
          g[i+1].emplace_back(i+1, i, i);
      }
      LowLink<int> low(g);  // aps = {1}, bridges = {0, 1}

    [計算量・制約]
      n 頂点 m 辺．DFS は O(n+m)，結果のソート込みで O(n+m+n log(n+1))，追加空間 O(n)．
      親への辺を頂点番号で除くため，多重辺のない単純無向グラフで使う．g は参照で保持する．

    [参照] https://bakamono1357.hatenablog.com/entry/2020/04/29/025320
           https://algo-logic.info/bridge-lowlink/
    [元コメントのリンク] https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/all
*/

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
    int dfs(int id, int k, int par) { // id:探索中の頂点, k:dfsで何番目に探索するか, par:idの親
        used[id] = true;
        ord[id] = k++;
        low[id] = ord[id];
        bool is_aps = false;
        int count = 0; // 子の数
        for (auto &e : G[id]) {
            if (!used[e.to]) {
                count++;
                k = dfs(e.to, k, id);
                low[id] = min(low[id], low[e.to]);
                if (par != -1 && ord[id] <= low[e.to]) is_aps = true; 
                if (ord[id] < low[e.to]) bridges.emplace_back(e.index); // 条件を満たすので橋  
            } else if (e.to != par) { // eが後退辺の時
                low[id] = min(low[id], ord[e.to]);
            }
        }
        if (par == -1 && count >= 2) is_aps = true; 
        if (is_aps) aps.push_back(id);
        return k;
    }
};
