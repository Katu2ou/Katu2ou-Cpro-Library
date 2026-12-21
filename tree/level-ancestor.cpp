/*
<Level Ancestor / Jump on Tree>
    - 根付き木で，k 辺上の祖先や，u から v への道を k 辺進んだ頂点を求める．
    - g は vector<vector<int>> 型の無向木の隣接リスト．n = g.size() >= 1 とする．
      頂点番号は 0,...,n-1．辺 {u,v} は g[u] に v，g[v] に u を入れる．
      入力が 1 始まりなら，辺の両端と質問に使う頂点番号を 1 減らしておく．

[できること]
        - LevelAncestor(const vector<vector<int>>& g, int r = 0)
            無向木 g を頂点 r を根として前処理する．辺の重みは全て 1 として扱う．
            g は書き換えず，構築後に g への参照は保持しない．
            計算量 O(n) 時間，O(n) 空間．

        - bool is_ancestor(int a, int b) const
            根から b までの道に a が含まれるとき true．a == b のときも true．
            計算量 O(1)．

        - int ancestor(int v, int k) const
            v から親方向へ k 辺進んだ頂点番号を返す．
            k = 0 なら v，k = depth[v] なら根，k < 0 または k > depth[v] なら -1．
            計算量 O(log(n+1))．

        - int lca(int u, int v) const
            u と v の両方の祖先である頂点のうち，最も深い頂点の番号を返す．
            計算量 O(log(n+1))．

        - int dist(int u, int v) const
            u と v を結ぶ単純パスの辺数を返す．同じ頂点なら 0．
            計算量 O(log(n+1))．

        - int jump(int u, int v, int k) const
            u から v に向かうパスで，u を 0 番目とする k 番目の頂点番号を返す．
            k = dist(u,v) なら v．k < 0 またはパスを越えるときは -1．
            計算量 O(log(n+1))．

    [構造]
        - int root，vector<int> parent, depth, size
            root は指定した根．parent[v] は親（根では -1），depth[v] は根からの辺数．
            size[v] は v 自身を含む部分木の頂点数．
        - vector<int> heavy, head
            heavy[v] は部分木が最大の子（葉では -1）．その子への辺を重い辺とする．
            head[v] は v から重い辺だけを上にたどって到達できる最も浅い頂点．
        - vector<int> in, out, order
            重い子を先にたどる DFS 順．order[in[v]] == v．
            v の部分木は order の半開区間 [in[v],out[v]) に対応する．
            同じ重いパス内は配列で移動し，軽い辺を渡る回数は O(log(n+1)) に収まる．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            vector<vector<int>> g{{1,2}, {0,3,4}, {0}, {1}, {1}};
            LevelAncestor t(g);
            assert(t.ancestor(3,2) == 0);
            assert(t.lca(3,4) == 1);
            assert(t.dist(3,2) == 3);         // 3 → 1 → 0 → 2
            assert(t.jump(3,2,2) == 0);
            assert(t.jump(3,2,4) == -1);
        }

    [検証]  tests/abc-library/tree.cpp
*/
#ifndef KATU2OU_TREE_LEVEL_ANCESTOR_CPP
#define KATU2OU_TREE_LEVEL_ANCESTOR_CPP

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

struct LevelAncestor {
    int root;
    std::vector<int> parent, depth, size, heavy, head, in, out, order;

    explicit LevelAncestor(const std::vector<std::vector<int>>& g, int r=0)
        : root(r), parent(g.size(),-1), depth(g.size()), size(g.size(),1),
          heavy(g.size(),-1), head(g.size()), in(g.size()), out(g.size()) {
        int n = int(g.size());
        assert(0 <= r && r < n);
        std::vector<int> bfs{r};
        for (int i=0; i<int(bfs.size()); ++i) {
            int v = bfs[i];
            for (int w : g[v]) if (w != parent[v]) {
                parent[w] = v;
                depth[w] = depth[v]+1;
                bfs.push_back(w);
            }
        }
        assert(int(bfs.size()) == n);
        for (int i=n-1; i>0; --i) {
            int v=bfs[i], p=parent[v];
            size[p] += size[v];
            if (heavy[p] < 0 || size[heavy[p]] < size[v]) heavy[p]=v;
        }
        std::vector<int> todo{r};
        while (!todo.empty()) {
            int h=todo.back();
            todo.pop_back();
            for (int v=h; v!=-1; v=heavy[v]) {
                head[v]=h;
                in[v]=int(order.size());
                out[v]=in[v]+size[v];
                order.push_back(v);
                for (int w : g[v]) if (parent[w]==v && w!=heavy[v]) todo.push_back(w);
            }
        }
    }
    bool is_ancestor(int a, int b) const { return in[a]<=in[b] && in[b]<out[a]; }
    int ancestor(int v, int k) const {
        if (k<0 || k>depth[v]) return -1;
        while (k>depth[v]-depth[head[v]]) {
            k-=depth[v]-depth[head[v]]+1;
            v=parent[head[v]];
        }
        return order[in[v]-k];
    }
    int lca(int u, int v) const {
        while (head[u]!=head[v]) {
            if (depth[head[u]] < depth[head[v]]) std::swap(u,v);
            u=parent[head[u]];
        }
        return depth[u]<depth[v] ? u : v;
    }
    int dist(int u, int v) const { return depth[u]+depth[v]-2*depth[lca(u,v)]; }
    int jump(int u, int v, int k) const {
        int a=lca(u,v), up=depth[u]-depth[a];
        return k<=up ? ancestor(u,k) : ancestor(v,depth[v]-depth[a]-(k-up));
    }
};

#endif
