/*
  <根付き木 | 幅優先順・親・深さ・子の一覧>
    無向木を指定した根から幅優先探索し，根から葉へ向かう向きの情報をまとめる．

    [使い方]
      auto [info, child] = rooted_tree(g,root);  C++17 以上．g は 0 始まりの隣接リスト．
      各隣接要素は行き先を表す int，または行き先を .to に持つ辺．g は書き換えない．
      返り値は vector<vector<int>> 同士の pair．
        info[0] は根からの幅優先順．逆順に走査すると子から親へ DP できる．
        info[1][v] は親の頂点番号．根だけは -2 なので添字に使わない．
        info[2][v] は根からの辺数．重み付きの辺でも費用は無視する．
        child[v] は v の子の頂点番号を昇順で並べた vector<int>．

    [使用例]
      vector<vector<int>> g{{1}, {0,2}, {1}};
      auto [info, child] = rooted_tree(g, 1);
      int p = info[1][2];    // 1
      int d = info[2][0];    // 1，child[1] == {0, 2}

    [計算量・制約]
      n 頂点の木で時間・空間 O(n)．n >= 1，0 <= root < n かつ全頂点に到達できること．
*/

template<typename Graph>
pair<vector<vector<int>>,vector<vector<int>>> rooted_tree(Graph &G, int root){
	int n = G.size();
	vector<int> order = {root}, pare(n,-1), depth(n);
	vector<vector<int>> child(n);
	pare[root]=-2; //根の親は-2とする
	for(int i = 0; i < n; i++){
		int a=order[i];
		for(auto x:G[a]){
            int to;
            if constexpr (is_same<decltype(x), int>::value) to = x;
            else to = x.to;
			if(pare[to]==-1){
				pare[to]=a;
				depth[to]=depth[a]+1;
				order.push_back(to);
			}
		}
	}
	for(int i=0;i<n;i++){
		if(pare[i] != -2) child[pare[i]].push_back(i);
	}
	vector<vector<int>> info(3);
	info[0]=order;
	info[1]=pare;
	info[2]=depth;
	return {info,child};
}