/*
  <Graph・WGraph | 隣接リストと辺の情報>
    重みなしのグラフと，重みや辺番号を持つグラフを表す型を定義する．

    [使い方]
      Graph g(n);  g[u] は頂点 u から行ける頂点の vector<int>．番号は 0,...,n-1．
      WGraph<T> g(n);  g[u] は辺の vector<Edge<T>>．Edge<T> は from, to, index, cost を持つ．
      Edge<T>(u,v,id,w) は始点 u，終点 v，辺番号 id，重み w．3 引数 (u,v,id) の重みは 0．
      Edge<T>(v,w) と Edge<T>(v) は行き先を指定し，from と index は -1．重み省略時は 0．
      int への変換では to を返す．整数の代入は to だけを変更する．比較演算子 < は cost だけを比べる．
      無向グラフでは同じ辺番号で両向きに追加する．

    [使用例]
      WGraph<long long> g(3);
      g[0].emplace_back(0, 2, 0, 7);
      g[2].emplace_back(2, 0, 0, 7);
      int v = g[0][0].to;         // 2
      long long w = g[0][0].cost;  // 7

    [計算量・制約]
      vector を用意する．n 頂点 m 辺で空間 O(n+m)，追加は償却 O(1)，隣接辺の列挙は次数に比例する．
      同名の Edge を独自定義する他のファイルと一緒に使う場合は再定義に注意する．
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
