/*
<Block Cut Tree / 頂点二重連結成分分解>
    - 無向グラフを，元の頂点と各ブロック（頂点二重連結成分）を結ぶ森に変換する．
      関節点の判定や，ある頂点とそれに接続する全辺を削除した後の連結成分数の取得に使う．
    - 元のグラフの頂点数を n，辺数を m とする．非連結グラフ・多重辺に対応する．

[できること]
        - BlockCutTree(int n, const vector<pair<int,int>>& edges)
            頂点番号は 0,...,n-1．無向辺 1 本につき {u,v} を 1 回だけ入れる．
            自己ループは無視する．橋はその両端の 2 頂点を 1 ブロック，孤立点は単独で 1 ブロックとする．
            構築時に全ての連結成分を処理する．計算量 O(n+m) 時間・空間．

        - bool is_cut(int v) const
            元の頂点 v が関節点，すなわち v を削除すると連結成分数が増える場合に true を返す．
            計算量 O(1)．

        - int after_removal(int v) const
            元の頂点 v を 1 個だけ削除した後のグラフ全体の連結成分数を返す．木そのものは変更しない．
            孤立点なら元より 1 減る．別々の呼び出しは独立で，削除は累積しない．計算量 O(1)．

    [構造]
        - int components
            削除前の元グラフの連結成分数．ブロック数は blocks.size() で取得する．
        - vector<vector<int>> blocks
            blocks[i] は第 i ブロックに含まれる元の頂点番号の列．関節点は複数のブロックに現れる．
        - vector<vector<int>> tree
            森の隣接リスト．元の頂点は v，ブロック i に対応する新しい頂点は n+i．
            tree[v] の各要素 c に対して blocks[c-n] が v の所属ブロック．tree[c] はそのブロックの頂点列．
        - vector<int> ord, low
            ord[v] は DFS での訪問順，low[v] は部分木から後退辺を高々 1 本使って到達できる最小訪問順．
            親 p，子 v で low[v] >= ord[p] となるたびに頂点スタックからブロックを取り出す．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            // 0,1,2 の三角形に橋 (1,3) と孤立点 4 がある．
            BlockCutTree b(5,{{0,1},{1,2},{2,0},{1,3}});
            assert(b.components == 2 && b.blocks.size() == 3);
            assert(b.is_cut(1) && b.tree[1].size() == 2);
            assert(b.after_removal(1) == 3);  // {0,2}, {3}, {4}
            assert(b.after_removal(4) == 1);
        }

    [検証]  tests/abc-library/graph.cpp
*/
#ifndef KATU2OU_GRAPH_BLOCK_CUT_TREE_CPP
#define KATU2OU_GRAPH_BLOCK_CUT_TREE_CPP

#include <algorithm>
#include <utility>
#include <vector>

struct BlockCutTree {
    std::vector<std::vector<int>> blocks,tree;
    std::vector<int> ord,low;
    int components=0;

    BlockCutTree(int n,const std::vector<std::pair<int,int>>& edges)
        : tree(n),ord(n,-1),low(n) {
        std::vector<std::vector<std::pair<int,int>>> g(n);
        for (int i=0;i<int(edges.size());++i) {
            auto [u,v]=edges[i];
            if (u==v) continue;
            g[u].emplace_back(v,i);
            g[v].emplace_back(u,i);
        }
        std::vector<int> parent(n,-1), pe(n,-1), ptr(n), path, pending;
        int timer=0;
        for (int r=0;r<n;++r) if (ord[r]<0) {
            ++components;
            ord[r]=low[r]=timer++;
            if (g[r].empty()) blocks.push_back({r});
            path.push_back(r);
            while (!path.empty()) {
                int v=path.back();
                if (ptr[v]<int(g[v].size())) {
                    auto [u,id]=g[v][ptr[v]++];
                    if (id==pe[v]) continue;
                    if (ord[u]>=0) low[v]=std::min(low[v],ord[u]);
                    else {
                        parent[u]=v;
                        pe[u]=id;
                        ord[u]=low[u]=timer++;
                        path.push_back(u);
                        pending.push_back(u);
                    }
                } else {
                    path.pop_back();
                    int p=parent[v];
                    if (p<0) continue;
                    low[p]=std::min(low[p],low[v]);
                    if (low[v]>=ord[p]) {
                        blocks.push_back({p});
                        do {
                            blocks.back().push_back(pending.back());
                            pending.pop_back();
                        } while (blocks.back().back()!=v);
                    }
                }
            }
        }
        tree.resize(n+blocks.size());
        for (int i=0;i<int(blocks.size());++i) for (int v:blocks[i]) {
            tree[n+i].push_back(v);
            tree[v].push_back(n+i);
        }
    }
    bool is_cut(int v) const { return tree[v].size()>1; }
    int after_removal(int v) const {
        int k=int(tree[v].size());
        if (k==1 && tree[tree[v][0]].size()==1) k=0;
        return components-1+k;
    }
};

#endif
