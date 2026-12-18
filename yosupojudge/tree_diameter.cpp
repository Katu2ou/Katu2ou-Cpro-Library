/*
  <Tree Diameter>
    正の辺重みを持つ木で最遠点の探索を 2 回行う．時間・空間ともに O(N)．
    weighted_tree_diameter(g) の先頭は距離，残りは直径をなす頂点列．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  graph/graph-template.cpp, tree/tree-diameter.cpp
    https://judge.yosupo.jp/problem/tree_diameter

    [関数の引数と返り値]
      main() → int  木の直径と経路の頂点列を出力する．正常終了時は 0．
      weighted_tree_diameter(vector<vector<Edge<T>>>& g) → vector<long long>  先頭が直径の長さ，残りが直径上の頂点列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．

    Edge
      Edge()  既定の初期状態を作る．
      Edge(int _to)  端点と指定された重み・辺番号を保持する．
      Edge(int _to, T _cost)  端点と指定された重み・辺番号を保持する．
      Edge(int _from, int _to, int _index)  端点と指定された重み・辺番号を保持する．
      Edge(int _from, int _to, int _index, T _cost)  端点と指定された重み・辺番号を保持する．
      operator<(const Edge<T>& other) → bool  左右の値を比較した真偽値．
      operator=(const int& x) → Edge&  左辺を更新してその参照を返す．
      operator int() → int  辺の行き先となる頂点番号．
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



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    WGraph<ll> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].emplace_back(u, v, i - 1, w);
        g[v].emplace_back(v, u, i - 1, w);
    }
    auto p = weighted_tree_diameter(g);
    cout << p[0] << ' ' << p.size() - 1 << '\n';
    p.erase(p.begin());
    print_vec(p);
}
