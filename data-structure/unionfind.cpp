/*
  <Union-Find | 連結成分の併合>
    要素の属する集合を管理する．無向辺を順に追加するときの連結判定や閉路判定に使える．

    [使い方]
      UnionFind uf(n);  0,...,n-1 をそれぞれ大きさ 1 の集合にする．
      uf.find(i) は要素 i の集合の代表元を int で返す．併合によって代表元は変わり得る．
      uf.merge(a,b) は両集合を併合する．既に同じなら何もしない．返り値は void．
      uf.connected(a,b) は同じ集合なら true，uf.size(i) は i を含む集合の要素数を返す．

    [使用例]
      UnionFind uf(4);
      uf.merge(0, 2);
      bool same = uf.connected(0, 1);  // false
      int count = uf.size(2);           // 2

    [計算量・制約]
      初期化・空間は O(n)．サイズ併合と経路圧縮により，各操作は償却 O(α(n))．
      要素数は int の範囲内とする．集合の分割や辺の削除には対応しない．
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