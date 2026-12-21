#include "../../graph/block-cut-tree.cpp"
#include "../../graph/minimum-steiner-tree.cpp"
#include "../../graph/boruvka.cpp"
#include "../../graph/best-theorem.cpp"
#include "../../geometry/manhattan-mst.cpp"
#include <atcoder/modint>
#include <iostream>
#include <random>
#include <set>
using namespace std;
using I=long long;
using Edge=BoruvkaEdge<I>;
using Mint=atcoder::modint998244353;

// 小さいので全頂点を走査して成分ラベルを付け替える．
struct Labels {
    vector<int> id;
    int cnt;
    Labels(int n):id(n),cnt(n) { iota(id.begin(),id.end(),0); }
    bool unite(int u,int v) {
        int a=id[u],b=id[v];
        if (a==b) return false;
        for (int& x:id) if (x==b) x=a;
        --cnt;
        return true;
    }
};
I kruskal(int n,vector<Edge> e) {
    sort(e.begin(),e.end(),[](Edge a,Edge b){return a.cost<b.cost;});
    I ans=0;
    Labels d(n);
    for (auto x:e) if (d.unite(x.u,x.v)) ans+=x.cost;
    return ans;
}
int main() {
    mt19937 rng(40185736);
    for (int run=0;run<1000;++run) {
        int n=1+rng()%8,m=rng()%12;
        vector<pair<int,int>> edges;
        vector<Edge> weighted;
        MinimumSteinerTree<I> st(n);
        for (int i=0;i<m;++i) {
            int u=rng()%n,v=rng()%n;
            I w=rng()%6;
            edges.emplace_back(u,v);
            weighted.push_back({u,v,w,i});
            assert(st.add_edge(u,v,w)==i);
        }
        BlockCutTree b(n,edges);
        vector<Labels> del;
        for (int v=0;v<=n;++v) {
            Labels d(n);
            for (auto [x,y]:edges) if (x!=v && y!=v) d.unite(x,y);
            if (v<n) {
                assert(b.after_removal(v)==d.cnt-1);
                assert(b.is_cut(v)==(d.cnt-1>b.components));
            } else assert(b.components==d.cnt);
            del.push_back(d);
        }
        Labels forest(int(b.tree.size()));
        for (int v=0;v<n;++v) {
            assert(!b.tree[v].empty());
            for (int c:b.tree[v]) assert(forest.unite(v,c));
            for (int u=0;u<v;++u) {
                bool same=true,found=false;
                for (int w=0;w<=n;++w) if (w!=u && w!=v) same&=del[w].id[u]==del[w].id[v];
                for (int c:b.tree[v]) for (int d:b.tree[u]) found|=(c==d);
                assert(same==found);
            }
        }
        assert(forest.cnt==b.components);
        vector<int> terminals;
        for (int i=0;i<run%6;++i) terminals.push_back(rng()%n);
        auto ans=st.solve(terminals);
        vector<optional<I>> costs(n);
        for (int mask=0;mask<(1<<m);++mask) {
            Labels d(n);
            I w=0;
            for (int j=0;j<m;++j) if (mask>>j&1) {
                d.unite(edges[j].first,edges[j].second);
                w+=weighted[j].cost;
            }
            for (int v=0;v<n;++v) {
                bool ok=true;
                for (int u:terminals) ok&=d.id[u]==d.id[v];
                if (ok && (!costs[v] || w<*costs[v])) costs[v]=w;
            }
        }
        assert(ans.with_vertex==costs);
        assert(ans.cost==(terminals.empty()?optional<I>(0):costs[terminals.front()]));
        if (ans.cost) {
            Labels d(n); I w=0;
            for (int id:ans.edges) {
                auto e=weighted.at(id);
                assert(d.unite(e.u,e.v));
                w+=e.cost;
            }
            for (int v:terminals) assert(d.id[v]==d.id[terminals.front()]);
            assert(*ans.cost==w);
        }
        for (auto& e:weighted) e.cost-=2;
        auto mst=boruvka(n,weighted);
        assert(mst.cost==kruskal(n,weighted) && mst.components==b.components);
        assert(int(mst.edges.size())==n-b.components);
        if (m<=8) {
            int expected=0;
            auto dfs=[&](auto&& self,int mask,int v)->void {
                if (mask+1==(1<<m)) { expected+=v==edges[0].first; return; }
                for (int i=1;i<m;++i)
                    if (!(mask>>i&1) && v==edges[i].first) self(self,mask|(1<<i),edges[i].second);
            };
            if (!m) expected=1;
            else dfs(dfs,1,edges[0].second);
            assert(count_eulerian_circuits<Mint>(n,edges)==expected);
        }
    }
    for (int q=0;q<500;++q) {
        int n=rng()%40;
        vector<pair<I,I>> p(n);
        for (auto& [x,y]:p) { x=int(rng()%17)-8; y=q%4==0 ? -x : int(rng()%17)-8; }
        vector<Edge> es;
        for (int i=0;i<n;++i) for (int j=0;j<i;++j)
            es.push_back({i,j,abs(p[i].first-p[j].first)+abs(p[i].second-p[j].second)});
        auto mst=manhattan_mst(p);
        assert(mst.cost==kruskal(n,es) && mst.components==(n>0));
        for (auto e:mst.edges)
            assert(e.cost==abs(p[e.u].first-p[e.v].first)+abs(p[e.u].second-p[e.v].second));
    }
    int n=200000;
    vector<pair<int,int>> chain;
    for (int i=1;i<n;++i) chain.emplace_back(i-1,i);
    BlockCutTree b(n,chain);
    assert(int(b.blocks.size())==n-1 && b.after_removal(n/2)==2);
    cout<<"graph OK\n";
}
