/*
  <重み付き Union-Find | ポテンシャル差の管理>
    各頂点の未知の値を P[v] とし，等式 P[b]-P[a]=w を追加しながら 2 頂点の差を求める．

    [使い方]
      WeightedUnionFind<T> uf(n);  頂点番号は 0,...,n-1．T は 0，加減算，符号反転を扱える型．
      uf.merge(a,b,w) は別の成分なら P[b]-P[a]=w となるように併合する．返り値は void．
        既に同一成分なら矛盾する制約も無視する．追加前に connected と diff で検査する．
      uf.connected(a,b) は連結かを bool で返す．連結のとき uf.diff(a,b) は P[b]-P[a] を T で返す．
      uf.find(a) は代表元，uf.size(a) は成分の頂点数を int で返す．

    [使用例]
      WeightedUnionFind<long long> uf(3);
      uf.merge(0, 1, 7);
      uf.merge(1, 2, -2);
      auto delta = uf.diff(0, 2);  // 5
      bool ok = !uf.connected(0, 2) || uf.diff(0, 2) == 6;  // 差 6 は矛盾するので false

    [計算量・制約]
      初期化・空間は O(n)，T の演算が O(1) なら各操作は償却 O(α(n))．
      異なる成分の基準値は独立なので，非連結な 2 点の diff に意味はない．途中の差も T に収める．

    [提出例] https://atcoder.jp/contests/abc328/submissions/47613386
*/

template <class Type>
class WeightedUnionFind{
public:
	WeightedUnionFind() = default;
	explicit WeightedUnionFind(size_t n)
		: m_parentsOrSize(n, -1)
		, m_diffWeights(n) {}
	int find(int i){
		if (m_parentsOrSize[i] < 0){
			return i;
		}
		const int root = find(m_parentsOrSize[i]);
		m_diffWeights[i] += m_diffWeights[m_parentsOrSize[i]];
		return (m_parentsOrSize[i] = root);
	}
	void merge(int a, int b, Type w){
		w += weight(a);
		w -= weight(b);
		a = find(a);
		b = find(b);
		if (a != b){
			if (-m_parentsOrSize[a] < -m_parentsOrSize[b]){
				std::swap(a, b);
				w = -w;
			}
			m_parentsOrSize[a] += m_parentsOrSize[b];
			m_parentsOrSize[b] = a;
			m_diffWeights[b] = w;
		}
	}
	Type diff(int a, int b){
		return (weight(b) - weight(a));
	}
	bool connected(int a, int b){
		return (find(a) == find(b));
	}
	int size(int i){
		return -m_parentsOrSize[find(i)];
	}
private:
	std::vector<int> m_parentsOrSize;
	std::vector<Type> m_diffWeights;
	Type weight(int i){
		find(i); 
		return m_diffWeights[i];
	}
};