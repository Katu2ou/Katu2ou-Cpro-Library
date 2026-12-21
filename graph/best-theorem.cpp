/*
<BEST 定理 / 有向オイラー閉路の数え上げ>
    - 有向グラフの全辺をちょうど 1 回ずつ通って出発点に戻る閉路を数える．
      平行辺や自己ループも 1 本ずつ区別する．同じ辺列の巡回シフトは 1 通りと数える．

[できること]
        - T count_eulerian_circuits<T>(int n, const vector<pair<int,int>>& edges)
            n は頂点数，edges は有向辺の列．{u,v} は 0 始まりの頂点 u から v への辺を 1 本表す．
            T を明示して呼ぶ．加減乗算・逆元の計算ができる体を使う（例 atcoder::modint998244353）．
            条件を満たす閉路数を T で返す．辺なしなら空の閉路 1 通り．孤立点は個数に影響しない．
            入次数と出次数が異なる頂点がある場合や，辺を持つ成分が分かれている場合は 0．
            頂点数 n，辺数 m，非孤立頂点数 k として，時間 O(n+m+k³)，空間 O(n+k²)．

    [数え方の違い]
        - 辺が 1 本以上あるとき，特定の辺を最初に通るよう固定した閉路の個数は返り値と等しい．
            出発頂点 s だけを固定し最初の辺を自由に選ぶ場合は，返り値に s の出次数を掛ける．
        - 例えば 1 頂点に 3 本の自己ループがあれば，辺順を区別する並べ方は 3! 通り．
            各閉路を 3 通りに回転できるので，この関数の結果は 3! / 3 = 2 通りになる．

    [構造]
        - 出次数ラプラシアンから 1 頂点分の行と列を除き，行列式でその頂点に向かう有向全域木を数える．
            これに全ての非孤立頂点 v の (outdegree[v]-1)! の積を掛ける．

    [使用例]  C++17，using namespace std; を想定
        #include <atcoder/modint>

        int main() {
            using mint = atcoder::modint998244353;
            vector<pair<int,int>> loops{{0,0},{0,0},{0,0}};
            auto c = count_eulerian_circuits<mint>(2,loops);  // 頂点 1 は孤立
            assert(c.val() == 2);
            assert(count_eulerian_circuits<mint>(2,{{0,1}}) == 0);
        }

    [検証]  tests/abc-library/graph.cpp
*/
#ifndef KATU2OU_GRAPH_BEST_THEOREM_CPP
#define KATU2OU_GRAPH_BEST_THEOREM_CPP

#include <algorithm>
#include <utility>
#include <vector>

template<class T>
T count_eulerian_circuits(int n,const std::vector<std::pair<int,int>>& edges) {
    if (edges.empty()) return T(1);
    std::vector<int> in(n),out(n),id(n,-1);
    for (auto [u,v]:edges) { ++out[u]; ++in[v]; }
    if (in!=out) return T(0);
    int k=0;
    T ans=1;
    for (int v=0;v<n;++v) if (out[v]) {
        id[v]=k++;
        for (int j=2;j<out[v];++j) ans*=T(j);
    }
    --k;
    std::vector<std::vector<T>> a(k,std::vector<T>(k));
    for (auto [u,v]:edges) if (id[u]<k) {
        a[id[u]][id[u]]+=T(1);
        if (id[v]<k) a[id[u]][id[v]]-=T(1);
    }
    for (int i=0;i<k;++i) {
        int p=i;
        while (p<k && a[p][i]==T(0)) ++p;
        if (p==k) return T(0);
        if (p!=i) { std::swap(a[p],a[i]); ans=-ans; }
        ans*=a[i][i];
        T inv=T(1)/a[i][i];
        for (int j=i+1;j<k;++j) if (a[j][i]!=T(0)) {
            T f=a[j][i]*inv;
            for (int h=i+1;h<k;++h) a[j][h]-=f*a[i][h];
        }
    }
    return ans;
}

#endif
