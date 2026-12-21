/*
<Borůvka 法 / 最小全域森>
    - 重み付き無向グラフの各連結成分について，頂点を全て結ぶ最小費用の木を 1 つ求める．
      辺リストを直接渡す方法と，成分の外への最小辺を探す関数を渡す方法がある．
    - n は頂点数，番号は 0,...,n-1．負辺・多重辺・非連結グラフに対応．費用の総和が型 T に収まること．

[できること]
        - BoruvkaResult<T> boruvka(int n, const vector<BoruvkaEdge<T>>& edges)
            辺を {u,v,cost,id} の形で無向辺 1 本につき 1 回ずつ与える．自己ループは採用されない．
            採用辺，費用の総和，最後に残った連結成分数を返す．
            m = edges.size() として時間 O((n+m) log(n+1))，追加空間 O(n)．

        - BoruvkaResult<T> boruvka<T>(int n, FindEdges find_edges)
            全辺を列挙できない場合に使う．費用の型 T を明示し，候補辺を探す関数を渡す．
            各段階で候補辺を受け取り，異なる成分をつなぐものを採用する．戻り値は辺リスト版と同じ．
            1 回の探索が O(C) で候補が O(n) 本なら，全体で O((n+C) log(n+1)) 時間．

        - vector<BoruvkaEdge<T>> find_edges(const vector<int>& comp)  （呼び出し側で用意）
            comp[v] はその段階での v の代表頂点番号．同じ成分なら等しく，番号は連続とは限らない．
            各成分から他成分へ出る最小費用の辺を 1 本ずつ返す．端点には元の頂点番号を入れる．
            外へ出る辺がない成分は省略する．両成分が同じ辺を選んだ場合に重複してもよい．

    [構造]
        - BoruvkaEdge<T>
            int u,v は両端，T cost は重み，int id は利用者が決める識別番号．省略時は -1．
        - BoruvkaResult<T>
            T cost は総費用，vector<BoruvkaEdge<T>> edges は採用された辺そのもの．
            int components は最終的な成分数．採用本数は n-components．同費用なら解は一意とは限らない．
        - Union-Find で現在の成分を管理し，1 回の併合で未完成の成分数が半分以下になる．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            using Edge = BoruvkaEdge<long long>;
            vector<Edge> es{{0,1,3,0},{1,2,5,1},{0,2,1,2}};
            auto ans = boruvka(4,es);  // 頂点 3 は孤立
            assert(ans.cost == 4 && ans.components == 2);
            assert(ans.edges.size() == 2);
        }

    [検証]  tests/abc-library/graph.cpp
*/
#ifndef KATU2OU_GRAPH_BORUVKA_CPP
#define KATU2OU_GRAPH_BORUVKA_CPP

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

template<class T> struct BoruvkaEdge { int u,v; T cost; int id=-1; };
template<class T> struct BoruvkaResult {
    T cost{};
    std::vector<BoruvkaEdge<T>> edges;
    int components;
};

template<class T,class FindEdges>
BoruvkaResult<T> boruvka(int n,FindEdges find_edges) {
    BoruvkaResult<T> ans{T{},{},n};
    std::vector<int> p(n,-1),comp(n);
    auto root=[&](int x) {
        int r=x;
        while (p[r]>=0) r=p[r];
        while (x!=r) {
            int y=p[x];
            p[x]=r;
            x=y;
        }
        return r;
    };
    while (ans.components>1) {
        for (int v=0;v<n;++v) comp[v]=root(v);
        int before=ans.components;
        for (const auto& e:find_edges(std::as_const(comp))) {
            int x=root(e.u),y=root(e.v);
            if (x==y) continue;
            if (p[x]>p[y]) std::swap(x,y);
            p[x]+=p[y];
            p[y]=x;
            --ans.components;
            ans.edges.push_back(e);
            ans.cost+=e.cost;
        }
        if (before==ans.components) break;
    }
    return ans;
}

template<class T>
BoruvkaResult<T> boruvka(int n,const std::vector<BoruvkaEdge<T>>& edges) {
    return boruvka<T>(n,[&](const std::vector<int>& comp) {
        std::vector<int> best(n,-1);
        for (int i=0;i<int(edges.size());++i) {
            int a=comp[edges[i].u],b=comp[edges[i].v];
            if (a==b) continue;
            for (int c:{a,b})
                if (best[c]<0 || edges[i].cost<edges[best[c]].cost) best[c]=i;
        }
        std::vector<BoruvkaEdge<T>> es;
        for (int i:best) if (i>=0) es.push_back(edges[i]);
        return es;
    });
}

#endif
