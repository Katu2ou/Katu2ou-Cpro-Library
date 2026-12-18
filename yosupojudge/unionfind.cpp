/*
  <Unionfind>
    UnionFind(n) は頂点 0..n−1 を別々の集合で初期化する．
    merge(u,v) で併合，connected(u,v) で連結判定．各操作は償却 O(α(N))．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  data-structure/unionfind.cpp
    https://judge.yosupo.jp/problem/unionfind

    [関数の引数と返り値]
      main() → int  集合の併合を処理し，指定した 2 要素が同じ集合かの判定を出力する．正常終了時は 0．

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


/*
  <UnionFind>
    -

    [実装/関数]
        - UnionFind uf(n) : 頂点数を指定
        - void merge(int a, int b) : 結合
        - int find(int i) : iが所属する木の親のindexを返す
        - int size(int i) : iが所属する木のサイズを返す
        - bool connected(int a, int b) : aとbが連結であるかを返す
    [計算時間]
        -

    [備考]
        -

    [参照]
        -

    [verified at]
        -

    [使用例]


*/

class UnionFind
{
public:
	UnionFind() = default;
	explicit UnionFind(size_t n)
		: m_parentsOrSize(n, -1) {}
	int find(int i)
	{	if (m_parentsOrSize[i] < 0) return i;
		return (m_parentsOrSize[i] = find(m_parentsOrSize[i]));}
	void merge(int a, int b)
	{	a = find(a);
		b = find(b);
		if (a != b){
			if (-m_parentsOrSize[a] < -m_parentsOrSize[b]) std::swap(a, b);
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



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    UnionFind uf(n);
    while (q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 0)
            uf.merge(u, v);
        else
            cout << uf.connected(u, v) << '\n';
    }
}
