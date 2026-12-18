/*
  <Gammoid / 頂点素な有向パス>
    Gammoid m(V,arcs,sinks,sources); 有向辺と終点候補，始点候補を 0 始まりで指定．
    sources を省略すると全頂点が始点候補．size() は始点候補の個数 n．
    要素 i は頂点 sources[i] に対応．選択した各始点から異なる終点へ，端点も含めて
    頂点を共有しない有向路を引ければ独立．始点が終点のとき長さ 0 の道も使える．
    set(I) は頂点を入出に分けた単位容量網で |I| 本の流れを作る．
    circuit(e) は残余グラフで終点に到達できれば空，それ以外なら到達できた
    選択済み始点と e の集合．有向辺数 E として set は O(n+(|I|+1)(V+E))，
    問い合わせ O(V+E+|I|)，空間 O(V+E+n)．
    例  Gammoid m(3,{{0,2},{1,2}},{2},{0,1}); // 0,1 のうち高々 1 個を選べる
*/
#ifndef KATU2OU_GAMMOID
#define KATU2OU_GAMMOID
#include "matroid-common.cpp"

class Gammoid {
    using Ids=std::vector<int>;
    int sink;
    Ids sources, chosen, dest;
    std::vector<Ids> adj;
    std::vector<char> capacity;
    void add(int u,int v) {
        adj[u].push_back(int(dest.size())); dest.push_back(v);
        adj[v].push_back(int(dest.size())); dest.push_back(u);
    }
    Ids search(int source) const {
        Ids q{source}, prev(sink+1,-1);
        prev[source]=-2;
        for (int j=0;j<int(q.size());++j) {
            int u=q[j];
            for (int id : adj[u]) if (capacity[id] && prev[dest[id]]==-1) {
                int v=dest[id];
                prev[v]=id;
                if (v==sink) return prev;
                q.push_back(v);
            }
        }
        return prev;
    }
    static Ids range(int n) {
        Ids a(n); std::iota(a.begin(),a.end(),0); return a;
    }
public:
    Gammoid(int V,const std::vector<std::pair<int,int>>& arcs,const Ids& sinks,Ids starts)
        : sink(2*V),sources(std::move(starts)),adj(sink+1) {
        for (int i=0;i<V;++i) add(2*i,2*i+1);
        for (auto [u,v] : arcs) add(2*u+1,2*v);
        for (int v : sinks) add(2*v+1,sink);
    }
    Gammoid(int V,const std::vector<std::pair<int,int>>& arcs,const Ids& sinks)
        : Gammoid(V,arcs,sinks,range(V)) {}
    int size() const { return int(sources.size()); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        capacity.assign(dest.size(),0);
        for (int i=0;i<int(dest.size());i+=2) capacity[i]=1;
        chosen.clear();
        for (int e=0;e<size();++e) if (I[e]) {
            chosen.push_back(e);
            int s=2*sources[e];
            Ids prev=search(s);
            assert(prev[sink]>=0);
            for (int v=sink;v!=s;v=dest[prev[v]^1]) {
                capacity[prev[v]]=0;
                capacity[prev[v]^1]=1;
            }
        }
    }
    Ids circuit(int e) const {
        Ids prev=search(2*sources[e]);
        if (prev[sink]>=0) return {};
        Ids c{e};
        for (int f : chosen) if (prev[2*sources[f]]!=-1) c.push_back(f);
        return c;
    }
};
#endif
