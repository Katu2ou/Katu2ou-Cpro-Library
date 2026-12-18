/*
  <Kruskal 法 | 無向グラフの最小全域木>
    辺を重みの昇順に調べ，異なる連結成分を結ぶ辺だけを採用する．負辺・多重辺も扱える．

    [使い方]
      vector<Edge> tree = Kruskal(n, edges);  頂点番号は 0,...,n-1．無向辺は 1 本につき 1 要素でよい．
      edges は値渡し．Edge は呼び出し側でこのファイルより前に定義する具体的な型で，
        int の from, to と，辺の費用の昇順で比較する operator< が必要．
      返り値は採用順の辺オブジェクト列．辺番号が必要なら Edge に番号も保存しておく．
      非連結なら空配列．n=1 でも空なので，成功判定には tree.size()==n-1 を使う．
      内部の UnionFind は find で代表元，connected で連結判定，size で成分サイズを返し，merge で併合する．

    [使用例]
      // この定義を Kruskal より前に置く
      struct Edge {
          int from, to, cost;
          bool operator<(const Edge& e) const { return cost < e.cost; }
      };
      // 呼び出し例
      auto tree = Kruskal(3, {{0,1,4}, {1,2,1}, {0,2,2}});  // 重み 1 と 2 の 2 辺

    [計算量・制約]
      n >= 1，辺数 m として時間 O(n+m log(m+1))，空間 O(n+m)．
      UnionFind を同梱する．同名のクラスやテンプレート版 Edge との二重定義に注意する．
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

