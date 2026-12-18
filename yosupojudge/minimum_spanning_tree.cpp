/*
  <Minimum Spanning Tree>
    Kruskal(n,edges) で無向グラフの最小全域木を求める．
    辺を重み順に調べ，異なる連結成分を結ぶ辺を採用する．計 O(M log M)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  graph/kruskal.cpp
    https://judge.yosupo.jp/problem/minimum_spanning_tree

    [関数の引数と返り値]
      main() → int  最小全域木の総重みと辺番号列を出力する．正常終了時は 0．
      Kruskal(int N, vector<Edge> edges) → vector<Edge>  N 頂点と辺列 edges から選んだ最小全域森の辺列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．

    Edge
      operator<(const Edge& e) → bool  左右の値を比較した真偽値．

    UnionFind
      UnionFind()  既定の初期状態を作る．
      UnionFind(size_t n)  指定した個数の要素をそれぞれ独立な集合にする．
      find(int i) → int  指定要素が属する集合の代表．
      merge(int a, int b) → void  2 要素の集合を併合する．
      connected(int a, int b) → bool  2 要素が同じ集合か．
      size(int i) → int  指定要素を含む集合の大きさ．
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
struct Edge {int from,to,index;ll cost;bool operator<(const Edge &e) const{return cost<e.cost;}};
/*
クラスカル法  𝑂(|𝐸|log|𝑉|) (辺を加える)
    1 辺集合Eをコストの小さい順にソートする
    2 以下を 𝑉−1 個の辺を選ぶまで（最小全域木 𝑇 ができるまで）繰り返す
        残っている辺の中からコストが最小の辺 e を取り出す。現在構成中の 𝑇 に e を加えても閉路ができないなら 𝑇 に加える。
        (閉路ができないことは、unionfindでeの端点が同じ集合に属していない(=2点間で連結ではない)ことで判定できる)

    - vector<Edge> Krustal(int n, int vector<Edge> e)
        : eを辺集合として持つN頂点のグラフに対して最小全域木を構築し，使った辺のindexを返す
*/

class UnionFind
{
public:
	UnionFind() = default;
	explicit UnionFind(size_t n)
		: m_parentsOrSize(n, -1) {}
	int find(int i)
	{if (m_parentsOrSize[i] < 0)
		{return i;}
		return (m_parentsOrSize[i] = find(m_parentsOrSize[i]));
	}
	void merge(int a, int b)
	{		a = find(a);
		b = find(b);
		if (a != b)
		{	if (-m_parentsOrSize[a] < -m_parentsOrSize[b]){
				std::swap(a, b);}
			m_parentsOrSize[a] += m_parentsOrSize[b];
			m_parentsOrSize[b] = a;
		}
	}
	bool connected(int a, int b)
	{	return (find(a) == find(b));}
	int size(int i)
	{	return -m_parentsOrSize[find(i)];}
private:
	std::vector<int> m_parentsOrSize;
};


//　N は頂点数
// edges は辺のリスト
// 辺は無向を想定していて、edgesには片方向のみいれれば良い
vector<Edge> Kruskal(int N, vector<Edge> edges) {
  vector<Edge> tree_edges;
  UnionFind uf(N);
  sort(edges.begin(), edges.end());// コストの昇順にソート

  for (Edge &e : edges) {
    if (uf.connected(e.from, e.to)) continue;// 閉路ができる場合は何もしない
    uf.merge(e.from, e.to);// 閉路ができないなら、採用
    tree_edges.push_back(e);
  }
  if(uf.size(0)<N){ //連結にならなかったら、空のvectorを返す
    vector<Edge> empty;
	return empty;
  }
  return tree_edges;
}



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    int i = 0;
    for (auto &e : edges) {
        cin >> e.from >> e.to >> e.cost;
        e.index = i++;
    }
    ll ans = 0;
    vector<int> ids;
    for (auto e : Kruskal(n, edges)) {
        ans += e.cost;
        ids.push_back(e.index);
    }
    cout << ans << '\n';
    print_vec(ids);
}
