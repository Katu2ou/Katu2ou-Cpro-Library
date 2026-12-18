/*
  <余グラフマトロイド / グラフマトロイドの双対>
    CographicMatroid m(V,edges); 0 始まりの無向辺（自己ループ・多重辺可）を渡す．
    size() は辺数 n．選択した辺を削除しても元の連結成分数が増えなければ独立．
    set(I) は残ったグラフの橋と DFS 順を反復 DFS で求める．O(V+n) 時間・空間．
    circuit(e) は橋でなければ空．橋ならその両側を結ぶ削除済み辺と e を返す．
    時間は橋以外 O(1)，橋で O(1+|I|)．非連結グラフにも対応する．
    例  CographicMatroid m(2,{{0,1},{0,1}}); m.set({true,false}); // circuit(1) は両辺
*/
#ifndef KATU2OU_COGRAPHIC_MATROID
#define KATU2OU_COGRAPHIC_MATROID
#include "matroid-common.cpp"

class CographicMatroid {
    int vertices;
    std::vector<std::pair<int,int>> edges;
    std::vector<int> removed, bridge, tin, tout;
public:
    CographicMatroid(int V,std::vector<std::pair<int,int>> es)
        : vertices(V),edges(std::move(es)) {}
    int size() const { return int(edges.size()); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        const int n=vertices;
        std::vector<std::vector<std::pair<int,int>>> g(n);
        removed.clear();
        for (int e=0;e<size();++e) {
            if (I[e]) { removed.push_back(e); continue; }
            auto [u,v]=edges[e];
            g[u].emplace_back(v,e);
            g[v].emplace_back(u,e);
        }
        std::vector<int> low(n), up(n,-1), next(n), st;
        bridge.assign(size(),-1);
        tin.assign(n,-1); tout.resize(n);
        int timer=0;
        for (int s=0;s<n;++s) if (tin[s]<0) {
            st.push_back(s);
            tin[s]=low[s]=timer++;
            while (!st.empty()) {
                int u=st.back();
                if (next[u]==int(g[u].size())) {
                    tout[u]=timer;
                    st.pop_back();
                    if (!st.empty()) {
                        int p=st.back();
                        if (low[u]>tin[p]) bridge[up[u]]=u;
                        low[p]=std::min(low[p],low[u]);
                    }
                    continue;
                }
                auto [v,e]=g[u][next[u]++];
                if (e==up[u]) continue;
                if (tin[v]<0) {
                    tin[v]=low[v]=timer++;
                    up[v]=e;
                    st.push_back(v);
                } else low[u]=std::min(low[u],tin[v]);
            }
        }
    }
    std::vector<int> circuit(int e) const {
        int x=bridge[e];
        if (x<0) return {};
        auto inside=[&](int v){return tin[x]<=tin[v] && tin[v]<tout[x];};
        std::vector<int> c{e};
        for (int f : removed) {
            auto [u,v]=edges[f];
            if (inside(u)!=inside(v)) c.push_back(f);
        }
        return c;
    }
};
#endif
