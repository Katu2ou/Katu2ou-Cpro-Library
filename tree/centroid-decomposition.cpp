/*
<Centroid Decomposition / 重心分解>
    - 木の各成分で，取り除いた後のどの成分も元の半分以下になる頂点（重心）を 1 個選ぶ．
      この処理を繰り返して全頂点を重心木に並べ，重心を通るパスごとに集計を分けられる．
    - Graph は vector<vector<int>>．n >= 1 の無向木で，頂点番号は 0 始まり，辺は両方向に入れる．

[できること]
        - CentroidDecomposition(const Graph& g)
            g を分解し，重心木の根・親・深さと，分解した各成分の大きさを保存する．
            重心の候補が 2 頂点ある場合はそのうち一方を採用する．
            計算量 O(n log(n+1)) 時間，O(n) 空間．

        - CentroidDecomposition(const Graph& g, Visit visit)
            重心 c を選ぶたびに，削除の直前に visit(c,removed) を呼ぶ．
            visit の実行時間と作業領域が上記の構築コストに加わる．

        - void visit(int c, const vector<bool>& removed)  （呼び出し側で用意）
            c は元の頂点番号．removed[v] は v が既に重心として除かれたかを表す．removed[c] は false．
            c から removed の頂点を避けて到達できる範囲が，今回処理する成分．
            g[c] の各隣接点から c に戻らずに探索すれば，重心で分けた部分ごとに処理できる．
            各頂点につき 1 回，計 n 回呼ばれる．removed は呼び出し中だけ参照する．

    [構造]
        - int root
            木全体から最初に選んだ重心の頂点番号．
        - vector<int> parent, level, size
            parent[v] は重心木上の親（根は -1）．元の木で隣接するとは限らない．
            level[v] は重心木での深さ（根は 0），size[v] は v を選んだ時点の成分の頂点数．
        - 重心木の辺をたどるごとに成分サイズが半分以下になる．成分の探索は非再帰で行う．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            vector<vector<int>> g{{1}, {0,2}, {1,3}, {2,4}, {3}};
            vector<int> degree(5);
            CentroidDecomposition cd(g,[&](int c,const vector<bool>& removed) {
                for (int w : g[c]) if (!removed[w]) ++degree[c];
            });
            assert(cd.root == 2 && cd.parent[2] == -1);
            assert(cd.size[2] == 5 && degree[2] == 2);
        }

    [検証]  tests/abc-library/tree.cpp
*/
#ifndef KATU2OU_TREE_CENTROID_DECOMPOSITION_CPP
#define KATU2OU_TREE_CENTROID_DECOMPOSITION_CPP

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

struct CentroidDecomposition {
    int root=-1;
    std::vector<int> parent,level,size;
    using Graph=std::vector<std::vector<int>>;
    explicit CentroidDecomposition(const Graph& g)
        : CentroidDecomposition(g,[](int,const std::vector<bool>&){}) {}
    template<class Visit>
    CentroidDecomposition(const Graph& g, Visit visit)
        : parent(g.size(),-1), level(g.size()), size(g.size()) {
        assert(!g.empty());
        std::vector<bool> removed(g.size());
        std::vector<int> par(g.size()), vs;
        std::vector<std::pair<int,int>> todo{{0,-1}};
        while (!todo.empty()) {
            auto [s,p]=todo.back();
            todo.pop_back();
            vs.assign(1,s);
            par[s]=-1;
            for (int i=0; i<int(vs.size()); ++i) {
                int v=vs[i];
                size[v]=1;
                for (int w:g[v]) if (!removed[w] && w!=par[v]) {
                    par[w]=v;
                    vs.push_back(w);
                }
            }
            int c=s, n=int(vs.size());
            for (auto it=vs.rbegin(); it!=vs.rend(); ++it) {
                int v=*it;
                if (size[v]>n/2) { c=v; break; }
                size[par[v]]+=size[v];
            }
            parent[c]=p;
            if (p<0) root=c;
            else level[c]=level[p]+1;
            size[c]=n;
            visit(c,std::as_const(removed));
            removed[c]=true;
            for (int w:g[c]) if (!removed[w]) todo.emplace_back(w,c);
        }
    }
};

#endif
