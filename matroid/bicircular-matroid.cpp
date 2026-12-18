/*
  <Bicircular Matroid / 各連結成分に閉路は高々 1 個>
    BicircularMatroid m(V,edges); 0 始まりの無向辺を渡す．自己ループ・多重辺可．
    size() は辺数 n．set(I) は選択辺から各成分の閉路の有無を前計算する．
    circuit(e) は追加可能なら空．従属なら 2 個の閉路を含む成分に対して
    次数 1 の頂点を除き続け，残った辺を返す．2 閉路をつなぐ経路も回路に含む．
    set と空間は O(V+n)．問い合わせは独立なら O(1)，従属なら O(V+|I|)．
    例  BicircularMatroid m(2,{{0,0},{0,1},{1,1}}); m.set({true,false,true});
        circuit(1) は 3 辺全て．
*/
#ifndef KATU2OU_BICIRCULAR_MATROID
#define KATU2OU_BICIRCULAR_MATROID
#include "matroid-common.cpp"

class BicircularMatroid {
    int vertices;
    std::vector<std::pair<int,int>> edges;
    std::vector<int> root, chosen;
    std::vector<bool> cyclic;
public:
    BicircularMatroid(int V,std::vector<std::pair<int,int>> es)
        : vertices(V),edges(std::move(es)) {}
    int size() const { return int(edges.size()); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        chosen.clear();
        std::vector<std::vector<int>> g(vertices);
        for (int e=0;e<size();++e) if (I[e]) {
            chosen.push_back(e);
            auto [u,v]=edges[e];
            g[u].push_back(v); g[v].push_back(u);
        }
        root.assign(vertices,-1);
        cyclic.assign(vertices,false);
        std::vector<int> st;
        for (int s=0;s<vertices;++s) if (root[s]<0) {
            int degree=0, count=0;
            st.push_back(s); root[s]=s;
            while (!st.empty()) {
                int u=st.back(); st.pop_back();
                ++count;
                degree+=int(g[u].size());
                for (int v : g[u]) if (root[v]<0) {
                    root[v]=s;
                    st.push_back(v);
                }
            }
            assert(degree<=2*count);
            cyclic[s]=(degree==2*count);
        }
    }
    std::vector<int> circuit(int e) const {
        auto [a,b]=edges[e];
        int x=root[a], y=root[b];
        if (!cyclic[x] || !cyclic[y]) return {};
        std::vector<std::vector<int>> g(vertices);
        std::vector<int> candidates{e}, degree(vertices), q;
        for (int f : chosen) {
            int r=root[edges[f].first];
            if (r==x || r==y) candidates.push_back(f);
        }
        for (int f : candidates) {
            auto [u,v]=edges[f];
            g[u].push_back(v); g[v].push_back(u);
            ++degree[u]; ++degree[v];
        }
        for (int v=0;v<vertices;++v) if (degree[v]==1) q.push_back(v);
        for (int j=0;j<int(q.size());++j) {
            int u=q[j];
            degree[u]=0;
            for (int v : g[u]) if (degree[v]>0 && --degree[v]==1) q.push_back(v);
        }
        std::vector<int> c;
        for (int f : candidates) {
            auto [u,v]=edges[f];
            if (degree[u] && degree[v]) c.push_back(f);
        }
        return c;
    }
};
#endif
