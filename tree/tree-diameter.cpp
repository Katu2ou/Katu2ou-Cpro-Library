/*
  <木の直径 | 両端と経路の復元>
    頂点 0 から最遠の頂点を探し，そこから再度最遠の頂点を探す．距離を逆にたどって直径を 1 本復元する．

    [使い方]
      tree_diameter(g) は vector<vector<int>>& を受け取り vector<int> を返す．各辺の長さは 1．
      weighted_tree_diameter(g) は vector<vector<Edge<T>>>& を受け取り vector<long long> を返す．
        重み付き版の定義に必要な Edge<T> は graph/graph-template.cpp などで先に用意する．
      どちらも結果の先頭が直径の長さ，残りが両端を含む経路上の頂点番号（0 始まり）．
      1 頂点のときは {0,0}．重み付きでは返り値の要素数から距離を求めない．

    [使用例]
      vector<vector<int>> g{{1}, {0,2}, {1}};
      auto result = tree_diameter(g);
      int length = result[0];  // 2
      vector<int> path(result.begin()+1, result.end());  // {0, 1, 2}

    [計算量・制約]
      時間・空間 O(n)．空でない連結な無向木を両向きの隣接リストで与える．
      重みは正の整数とし，距離は long long に収める．重み 0 は復元時に距離が減らない原因になる．
*/

vector<int> tree_diameter(vector<vector<int>> &g){
	if(g.size()<=1) return {0,0};
	vector<int> diameter_vertex;
	int n = g.size();
	int lv = -1;
	long long lvcost = 0;
	vector<long long> dist(n,-1);
	queue<int> que;
	que.push(0);
	dist[0] = 0;
	while(que.size()){
		int v = que.front();
		que.pop();
		for(int to:g[v]){
			if(dist[to]!=-1) continue;
			dist[to] = dist[v] + 1;
			if(lvcost < dist[to]){
				lv = to, lvcost = dist[to];
			}
			que.push(to);
		}
	}
	int rv = -1;
	long long rvcost = 0;
	for(int i=0; i<n; i++){
		dist[i] = -1;
	}
	que.push(lv);
	dist[lv] = 0;
	while(que.size()){
		int v = que.front();
		que.pop();
		for(int to:g[v]){
			if(dist[to]!=-1) continue;
			dist[to] = dist[v] + 1;
			if(rvcost < dist[to]){
				rv = to, rvcost = dist[to];
			}
			que.push(to);
		}
	}
	diameter_vertex.push_back(rvcost);
	diameter_vertex.push_back(rv);
	while(rvcost){
		for(int to:g[rv]){
			if(dist[rv] - dist[to] == 1){
				diameter_vertex.push_back(to);
				rv = to;
				rvcost = dist[to];
				break;
			}
		}
	}
	return diameter_vertex;
}


template <typename T>
vector<long long> weighted_tree_diameter(vector<vector<Edge<T>>> &g){
	if(g.size()<=1) return {(long long)0, (long long)0};
	vector<long long> diameter_vertex;
	int n = g.size();
	int lv = -1;
	long long lvcost = 0;
	vector<long long> dist(n,-1);
	queue<int> que;
	que.push(0);
	dist[0] = 0;
	while(que.size()){
		int v = que.front();
		que.pop();
		for(auto e:g[v]){
			int to = e.to;
			if(dist[to]!=-1) continue;
			long long cost = e.cost;
			dist[to] = dist[v] + cost;
			if(lvcost < dist[to]){
				lv = to, lvcost = dist[to];
			}
			que.push(to);
		}
	}
	int rv = -1;
	long long rvcost = 0;
	for(int i=0; i<n; i++){
		dist[i] = -1;
	}
	dist[lv] = 0;
	que.push(lv);
	while(que.size()){
		int v = que.front();
		que.pop();
		for(auto e:g[v]){
			int to = e.to;
			if(dist[to] != -1) continue;
			long long cost = e.cost;
			dist[to] = dist[v] + cost;
			if(rvcost < dist[to]){
				rv = to, rvcost = dist[to];
			}
			que.push(to);
		}
	}
	diameter_vertex.push_back(rvcost);
	diameter_vertex.push_back(rv);
	while(rvcost){
		for(auto e:g[rv]){
			int to = e.to;
			long long cost = e.cost;
			if(dist[rv] - dist[to] == cost){
				diameter_vertex.push_back(to);
				rv = to;
				rvcost = dist[to];
				break;
			}
		}
	}
	return diameter_vertex;
}


