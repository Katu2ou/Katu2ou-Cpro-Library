/*
  <Two-Edge-Connected Components>
    LowLink で橋を求め，橋以外の端点を UnionFind で併合する．
    多重辺のため親への辺を番号で判別する．孤立点も 1 成分として返す．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  graph/graph-template.cpp, graph/lowlink.cpp, data-structure/unionfind.cpp
    https://judge.yosupo.jp/problem/two_edge_connected_components

    [関数の引数と返り値]
      main() → int  二辺連結成分ごとの頂点列を出力する．正常終了時は 0．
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

    LowLink
      LowLink(const WGraph<T>& G_)  グラフ G_ の訪問順・lowlink・橋・関節点の情報を構築する．
      dfs(int id, int k, int par) → int  親 par から id に順番 k で入り，探索後の次の訪問番号を返す．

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
struct LowLink {
    const WGraph<T> &G;
    vector<int> used, ord, low;
    vector<int> aps;  // 関節点の集合
    vector<int> bridges; //橋である辺のindexの集合
    LowLink(const WGraph<T> &G_) : G(G_) {
        used.assign(G.size(), 0);
        ord.assign(G.size(), 0);
        low.assign(G.size(), 0);
        int k = 0;
        for (int i = 0; i < (int)G.size(); i++) {
            if (!used[i]) k = dfs(i, k, -1);
        }
        sort(aps.begin(), aps.end()); // 必要ならソートする
        sort(bridges.begin(), bridges.end()); // 必要ならソートする
    }
    int dfs(int id, int k, int par) { // id:探索中の頂点, k:dfsで何番目に探索するか, par:親への辺の番号
        used[id] = true;
        ord[id] = k++;
        low[id] = ord[id];
        bool is_aps = false;
        int count = 0; // 子の数
        for (auto &e : G[id]) {
            if (!used[e.to]) {
                count++;
                k = dfs(e.to, k, e.index);
                low[id] = min(low[id], low[e.to]);
                if (par != -1 && ord[id] <= low[e.to]) is_aps = true;
                if (ord[id] < low[e.to]) bridges.emplace_back(e.index); // 条件を満たすので橋
            } else if (e.index != par) { // eが後退辺の時
                low[id] = min(low[id], ord[e.to]);
            }
        }
        if (par == -1 && count >= 2) is_aps = true;
        if (is_aps) aps.push_back(id);
        return k;
    }
};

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
    int n, m;
    cin >> n >> m;
    WGraph<int> graph(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].emplace_back(u, v, i);
        graph[v].emplace_back(v, u, i);
    }
    LowLink<int> low(graph);
    vector<char> bridge(m);
    for (int id : low.bridges) bridge[id] = 1;
    UnionFind uf(n);
    for (int v = 0; v < n; v++)
        for (auto e : graph[v])
            if (!bridge[e.index]) uf.merge(v, e.to);
    vector<vector<int>> parts(n);
    int k = 0;
    for (int i = 0; i < n; i++) {
        int r = uf.find(i);
        k += parts[r].empty();
        parts[r].push_back(i);
    }
    cout << k << '\n';
    for (auto& vs : parts)
        if (!vs.empty()) {
            cout << vs.size() << ' ';
            print_vec(vs);
        }
}
