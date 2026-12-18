/*
  <グラフマトロイド>
    GraphMatroid m(V,edges); 無向グラフの頂点数と 0 始まりの端点対を渡す．
    要素は辺番号．size() は辺数 n．自己ループと多重辺も可．
    set(I) は選択辺が作る森林を根付き木にする．O(V+n) 時間・空間．
    circuit(e) は未採用の辺を追加しても森林なら空，閉路ができれば
    その辺番号を e も含めて返す．自己ループなら {e}．時間 O(1+|閉路|)．
    例  GraphMatroid m(3,{{0,1},{1,2},{2,0}}); m.set({true,true,false});
        m.circuit(2) は 3 本の辺を返す．
*/
#ifndef KATU2OU_GRAPH_MATROID
#define KATU2OU_GRAPH_MATROID
#include "matroid-common.cpp"

class GraphMatroid {
    std::vector<int> root, depth, parent, up;
public:
    int V;
    std::vector<std::pair<int,int>> edges;
    std::vector<std::vector<std::pair<int,int>>> g;
    GraphMatroid(int vertices, std::vector<std::pair<int,int>> es)
        : V(vertices), edges(std::move(es)), g(V) {}
    int size() const { return int(edges.size()); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        for (auto& adj : g) adj.clear();
        for (int e=0;e<size();++e) if (I[e]) {
            auto [u,v]=edges[e];
            g[u].emplace_back(v,e);
            g[v].emplace_back(u,e);
        }
        root.assign(V,-1);
        depth.assign(V,0);
        parent.resize(V);
        up.assign(V,-1);
        std::vector<int> q;
        for (int s=0;s<V;++s) if (root[s]<0) {
            root[s]=s;
            q.push_back(s);
            while (!q.empty()) {
                int u=q.back(); q.pop_back();
                for (auto [v,e] : g[u]) if (e!=up[u]) {
                    assert(root[v]<0);
                    root[v]=s;
                    up[v]=e;
                    parent[v]=u;
                    depth[v]=depth[u]+1;
                    q.push_back(v);
                }
            }
        }
    }
    std::vector<int> circuit(int e) const {
        auto [u,v]=edges[e];
        if (root[u]!=root[v]) return {};
        std::vector<int> c{e};
        while (u!=v) {
            if (depth[u]<depth[v]) std::swap(u,v);
            c.push_back(up[u]);
            u=parent[u];
        }
        return c;
    }
};
#endif
