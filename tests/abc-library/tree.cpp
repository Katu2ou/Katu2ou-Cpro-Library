// ランダム木で，根からの素朴な親リンクと部分木走査を正解とする．
#include "../../tree/heavy-light-decomposition.cpp"
#include "../../tree/auxiliary-tree.cpp"
#include "../../tree/centroid-decomposition.cpp"
#include "../../tree/static-top-tree.cpp"
#include "../../tree/dsu-on-tree.cpp"
#include "../../tree/mo-on-tree.cpp"
#include <iostream>
#include <random>
#include <set>
using namespace std;
using Graph = vector<vector<int>>;

struct ProductDP {
    using Point=unsigned;
    struct Path { unsigned a,b; };
    vector<unsigned> x;
    Path vertex(int v) { return {1,x[v]}; }
    Path add_vertex(int v, Point p) { return {p,x[v]}; }
    Point add_edge(Path z) { return z.a+z.b; }
    Point rake(Point a, Point b) { return a*b; }
    Path compress(Path a, Path b) { return {a.a*b.a,a.a*b.b+a.b}; }
};

int main() {
    mt19937 rng(832504);
    for (int run=0;run<240;++run) {
        int n=1+rng()%70, root=rng()%n;
        Graph g(n);
        for (int i=1;i<n;++i) {
            int p=run%3==0 ? 0 : run%3==1 ? i-1 : int(rng()%i);
            g[p].push_back(i);
            g[i].push_back(p);
        }
        HeavyLightDecomposition t(g,root);
        vector<int> par(n,-1), seq{root};
        vector<set<int>> sub(n);
        for (int i=0;i<n;++i) {
            int v=seq[i];
            for (int w:g[v]) if (w!=par[v]) {
                seq.push_back(w);
                par[w]=v;
            }
        }
        for (int v=0;v<n;++v) {
            int d=0;
            for (int u=v;u>=0;u=par[u]) {
                sub[u].insert(v);
                assert(t.ancestor(v,d++)==u);
            }
            assert(t.ancestor(v,d)==-1);
        }
        auto lca=[&](int u,int v) {
            while (!sub[u].count(v)) u=par[u];
            return u;
        };
        set<int> active;
        auto add=[&](int v){ assert(active.insert(v).second); };
        auto erase=[&](int v){ assert(active.erase(v)); };
        int seen=0;
        dsu_on_tree(t,add,erase,[&](int v){ assert(active==sub[v]); ++seen; });
        assert(active.empty() && seen==n);

        vector<set<int>> expected;
        MoOnTree mo(t);
        for (int q=0;q<100;++q) {
            int u=rng()%n, v=rng()%n, a=lca(u,v);
            vector<int> path,tail;
            for (int z=u;z!=a;z=par[z]) path.push_back(z);
            for (int z=v;z!=a;z=par[z]) tail.push_back(z);
            path.push_back(a);
            path.insert(path.end(),tail.rbegin(),tail.rend());
            assert(t.lca(u,v)==a && t.dist(u,v)==int(path.size())-1);
            for (int k=0;k<int(path.size());++k) assert(t.jump(u,v,k)==path[k]);
            assert(t.jump(u,v,int(path.size()))==-1 && t.jump(u,v,-1)==-1);
            for (bool edge:{false,true}) {
                if (edge) path.erase(find(path.begin(),path.end(),a));
                vector<int> got;
                for (auto [l,r,rev]:t.path(u,v,edge)) {
                    for (int i=l;i<r;++i) got.push_back(t.order[rev?r-1-(i-l):i]);
                }
                assert(got==path);
                auto [l,r]=t.subtree(u,edge);
                auto want=sub[u];
                if (edge) want.erase(u);
                assert(set<int>(t.order.begin()+l,t.order.begin()+r)==want);
                assert(mo.add_query(u,v,edge)==int(expected.size()));
                expected.emplace_back(path.begin(),path.end());
            }
        }
        seen=0;
        mo.run(add,erase,[&](int i){ assert(active==expected[i]); ++seen; });
        assert(active.empty() && seen==200);
        for (int k=0;k<20;++k) {
            vector<int> vs(k);
            for (auto& v:vs) v=rng()%n;
            auto a=auxiliary_tree(t,vs);
            set<int> want(vs.begin(),vs.end());
            for (int u:vs) for (int v:vs) want.insert(lca(u,v));
            assert(set<int>(a.vertex.begin(),a.vertex.end())==want);
            for (int i=0;i<int(a.vertex.size());++i) {
                int v=a.vertex[i], p=par[v], len=1;
                assert(a.marked[i]==(count(vs.begin(),vs.end(),v)>0));
                while (p>=0 && !want.count(p)) { ++len; p=par[p]; }
                if (p<0) assert(i==0 && a.parent[i]<0);
                else assert(a.parent[i]<i && a.vertex[a.parent[i]]==p && a.length[i]==len);
            }
        }
        vector<int> sizes(n);
        CentroidDecomposition cd(g,[&](int c,const vector<bool>& removed) {
            auto count_nodes=[&](auto&& self,int v,int p)->int {
                int ans=1;
                for (int u:g[v]) if (u!=p && !removed[u]) ans+=self(self,u,v);
                return ans;
            };
            sizes[c]=count_nodes(count_nodes,c,-1);
            for (int u:g[c]) if (!removed[u]) assert(2*count_nodes(count_nodes,u,c)<=sizes[c]);
        });
        assert(sizes==cd.size && sizes[cd.root]==n);
        for (int v=0;v<n;++v) if (v!=cd.root) {
            int p=cd.parent[v];
            assert(2*sizes[v]<=sizes[p] && cd.level[v]==cd.level[p]+1);
        }
        StaticTopTree<ProductDP> st(g,{vector<unsigned>(n,1)},root);
        for (int q=0;q<100;++q) {
            int v=rng()%n;
            st.dp.x[v]=rng();
            st.update(v);
            vector<unsigned> dp(n,1);
            for (int i=n-1;i>=0;--i) {
                int u=seq[i];
                dp[u]+=st.dp.x[u];
                if (u!=root) dp[par[u]]*=dp[u];
            }
            assert(st.dp.add_edge(st.all_prod())==dp[root]);
        }
    }
    // 長い鎖でも元の木の深さに比例する再帰を使わない．
    int n=200000;
    Graph g(n);
    for (int i=1;i<n;++i) { g[i-1].push_back(i); g[i].push_back(i-1); }
    StaticTopTree<ProductDP> st(g,{vector<unsigned>(n,1)});
    assert(st.dp.add_edge(st.all_prod())==unsigned(n+1));
    CentroidDecomposition cd(g);
    assert(*max_element(cd.level.begin(),cd.level.end())<20);
    cout<<"tree OK\n";
}
