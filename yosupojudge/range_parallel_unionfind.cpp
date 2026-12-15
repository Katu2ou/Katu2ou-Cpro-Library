/*
  <Range Parallel Unionfind>
    長さ 2^h の各区間を 1 頂点として階層ごとに UnionFind を持つ．
    区間対を初めて連結した場合だけ左右の半区間へ伝播する．葉で成分和の積を答えに加える．
    総計 O((N log N+Q) α(N)) 時間，O(N log N) 領域．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  data-structure/unionfind.cpp
    https://judge.yosupo.jp/problem/range_parallel_unionfind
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


struct ParallelUnionFind {
    static constexpr ll mod = 998244353;
    vector<UnionFind> uf;
    vector<ll> sum;
    ll ans = 0;
    explicit ParallelUnionFind(vector<ll> x) : sum(move(x)) {
        for (int w = 1; w <= int(sum.size()); w <<= 1) uf.emplace_back(sum.size() - w + 1);
    }
    void join(int h, int a, int b) {
        auto &u = uf[h];
        if (u.connected(a, b)) return;
        if (h == 0) {
            ll x = sum[u.find(a)], y = sum[u.find(b)];
            ans = (ans + x * y) % mod;
            u.merge(a, b);
            sum[u.find(a)] = (x + y) % mod;
            return;
        }
        u.merge(a, b);
        int w = 1 << (h - 1);
        join(h - 1, a, b);
        join(h - 1, a + w, b + w);
    }
    void unite(int k, int a, int b) {
        if (!k) return;
        int h = __lg(k), off = k - (1 << h);
        join(h, a, b);
        join(h, a + off, b + off);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<ll> x(n);
    for (auto &v : x) cin >> v;
    ParallelUnionFind uf(x);
    while (q--) {
        int k, a, b;
        cin >> k >> a >> b;
        uf.unite(k, a, b);
        cout << uf.ans << '\n';
    }
}
