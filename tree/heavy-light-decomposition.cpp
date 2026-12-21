/*
<Heavy Light Decomposition / 重軽分解>
    - 木の 2 頂点間のパスを，配列上の O(log n) 個の区間に分解する．
      セグメント木などと組み合わせて，頂点・辺の更新やパス上の総積を扱う．
    - level-ancestor.cpp を読み込む．頂点番号と配列の添字は 0 始まり．

[できること]
        - HeavyLightDecomposition(const vector<vector<int>>& g, int r = 0)
            g は n 頂点の空でない無向木の隣接リスト．各辺を両方向に登録し，r を根とする．
            頂点 v の値は配列の in[v] 番目に置く．辺の値は深い側の頂点の位置に置く．
            計算量 O(n) 時間，O(n) 空間．

        - pair<int,int> subtree(int v, bool edge = false) const
            v の部分木を表す半開区間 {l,r} を返す．
            edge=false なら [in[v],out[v])．edge=true なら v の親辺を除く [in[v]+1,out[v])．
            葉の部分木に含まれる辺の区間は空になる．計算量 O(1)．

        - vector<Segment> path(int u, int v, bool edge = false) const
            u から v へ進む順に区間を返す．各 Segment は {int l, int r, bool reverse}．
            reverse=false なら l,l+1,...,r-1，true なら r-1,r-2,...,l の順に読む．
            edge=false なら両端と LCA を含む頂点列，edge=true なら LCA の位置だけ除いた辺列．
            u == v のとき，頂点列は 1 頂点，辺列は空．
            分解は O(log(n+1)) 時間・空間．各区間をセグ木で取得する場合は合計 O(log²(n+1)) 時間．

        - LevelAncestor から継承する関数
            int lca(u,v) は最小共通祖先，int dist(u,v) は辺数距離を返す．
            int ancestor(v,k) は k 辺上，int jump(u,v,k) は u から v へ k 辺進んだ頂点．
            移動範囲外は -1．以上は O(log(n+1))．bool is_ancestor(a,b) は同一頂点を含む祖先判定で O(1)．

    [構造]
        - order[i] は配列の位置 i にある元の頂点番号．親と深さは parent[v], depth[v]．
            パスを両端から重いパスごとに切り出し，v 側で集めた区間の並びを逆転して連結する．
        - 関数合成など順序が重要なときは，各区間の順方向・逆方向の積を両方用意する．
            区間和や最小値では reverse を無視できる．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            vector<vector<int>> g{{1,2}, {0,3,4}, {0}, {1}, {1}};
            HeavyLightDecomposition h(g);
            vector<int> vs;
            for (auto [l,r,rev] : h.path(3,2)) {
                if (rev) for (int i=r-1;i>=l;--i) vs.push_back(h.order[i]);
                else     for (int i=l;i<r;++i) vs.push_back(h.order[i]);
            }
            assert((vs == vector<int>{3,1,0,2}));
            auto [l,r] = h.subtree(1,true);
            assert(r-l == 2);  // (1,3), (1,4)
        }

    [検証]  tests/abc-library/tree.cpp
*/
#ifndef KATU2OU_TREE_HEAVY_LIGHT_DECOMPOSITION_CPP
#define KATU2OU_TREE_HEAVY_LIGHT_DECOMPOSITION_CPP

#include "level-ancestor.cpp"

struct HeavyLightDecomposition : LevelAncestor {
    using LevelAncestor::LevelAncestor;
    struct Segment { int l, r; bool reverse; };

    std::pair<int,int> subtree(int v, bool edge=false) const {
        return {in[v]+edge,out[v]};
    }
    std::vector<Segment> path(int u, int v, bool edge=false) const {
        std::vector<Segment> a,b;
        while (head[u]!=head[v]) {
            if (depth[head[u]]>=depth[head[v]]) {
                a.push_back({in[head[u]],in[u]+1,true});
                u=parent[head[u]];
            } else {
                b.push_back({in[head[v]],in[v]+1,false});
                v=parent[head[v]];
            }
        }
        if (u!=v || !edge) {
            if (depth[u]>=depth[v]) a.push_back({in[v]+edge,in[u]+1,true});
            else a.push_back({in[u]+edge,in[v]+1,false});
        }
        a.insert(a.end(),b.rbegin(),b.rend());
        return a;
    }
};

#endif
