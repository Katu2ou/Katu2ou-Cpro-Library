/*
  <Unionfind with Potential>
    WeightedUnionFind の diff(v,u) は a[u]−a[v] を表す．
    矛盾しない制約だけを採用する．連結でない頂点対の差は未定なので −1 を出力する．
    木の親への重みを整数で保持し，比較と出力で 998244353 による剰余を取る．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  data-structure/weighted-unionfind.cpp
    https://judge.yosupo.jp/problem/unionfind_with_potential

    [関数の引数と返り値]
      main() → int  制約の整合性と，求められる場合の重みの差を出力する．正常終了時は 0．
      norm_mod(ll x) → ll  x を法の範囲に正規化した値．

    WeightedUnionFind
      WeightedUnionFind()  既定の初期状態を作る．
      WeightedUnionFind(size_t n)  指定した個数の要素をそれぞれ独立な集合にする．
      find(int i) → int  指定要素が属する集合の代表．
      merge(int a, int b, Type w) → void  weight(b)−weight(a)=w となるよう両集合を併合する．
      diff(int a, int b) → Type  同じ成分の a,b について b の重みから a の重みを引いた値．
      connected(int a, int b) → bool  2 要素が同じ集合か．
      size(int i) → int  指定要素を含む集合の大きさ．
      weight(int i) → Type  根を基準とする i の重み．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


/*
  <重み付きUnion-Find>
    -

    [実装/関数]
        - WeightedUnionFind<T> uf(n) : Tはポテンシャルの値の型
        - int merge(int a, int b T c) : aとbを連結にして，bの重みはaの重みよりcだけ大きくなるようにする
        - int find(int a) : aの属する連結成分のrootのindexを返す
        - T diff(int a, int b) : aとbが同じ連結成分に属する場合に，(bの重み) - (aの重み) を返す
        - int size(int a) : aの属する連結成分のサイズを返す
        - bool connected(int a, int b) : aとbが同じ連結成分に属するか判定する

    [計算時間]
        -

    [備考]
        - 指定した重みの差を満たしているかどうかは，mergeを全て終えた後に各(a,b)に対してdiff(a,b)の値が
        適切であるかを確認すればよい．(操作によっては，指定した重みの差を満たすような割り当てが存在しないかもしれない)

    [参照]
        -

    [verified at]
        - https://atcoder.jp/contests/abc328/submissions/47613386

    [使用例]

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

ll norm_mod(ll x) {
    constexpr ll p = 998244353;
    return (x % p + p) % p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    WeightedUnionFind<ll> uf(n);
    while (q--) {
        int t, u, v;
        cin >> t >> u >> v;
        bool same = uf.connected(v, u);
        if (!t) {
            ll x;
            cin >> x;
            bool ok = !same || norm_mod(uf.diff(v, u)) == x;
            if (!same) uf.merge(v, u, x);
            cout << ok << '\n';
        } else
            cout << (same ? norm_mod(uf.diff(v, u)) : -1) << '\n';
    }
}
