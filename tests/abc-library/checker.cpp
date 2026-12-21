// Library Checker の各タスク名を argv[1] で指定する．
#include "../../tree/static-top-tree.cpp"
#include "../../data-structure/sparse-table.cpp"
#include "../../data-structure/dual-segment-tree.cpp"
#include "../../data-structure/dynamic-segment-tree.cpp"
#include "../../graph/best-theorem.cpp"
#include "../../graph/minimum-steiner-tree.cpp"
#include "../../graph/block-cut-tree.cpp"
#include "../../geometry/manhattan-mst.cpp"
#include "../../string/suffix-automaton.cpp"
#include "../../string/aho-corasick.cpp"
#include "../../math/floor-sum-monoid.cpp"
#include "../../math/stern-brocot-tree.cpp"
#include "../../math/min-25-sieve.cpp"
#include "../../fps-polynomial/multipoint-evaluation-geometric.cpp"
#include "../../fps-polynomial/set-power-series.cpp"
#include "../../convex/smawk.cpp"
#include "../../convex/monotone-minima.cpp"
#include <iostream>
using namespace std;
using M=atcoder::modint998244353;
using I=long long;
using Graph=vector<vector<int>>;
using F=pair<M,M>;
M mapping(F f,M x) { return f.first*x+f.second; }
F compose(F f,F g) { return {f.first*g.first,mapping(f,g.second)}; }
F identity_map() { return {1,0}; }
int lesser(int a,int b) { return min(a,b); }
I add_int(I a,I b) { return a+b; }
I zero_int() { return 0; }

vector<M> read_vector(int n) {
    vector<M> a(n);
    for (M& v:a) { int x; cin>>x; v=x; }
    return a;
}
void print(const vector<M>& a) {
    for (int i=0;i<int(a.size());++i) cout<<(i?" ":"")<<a[i].val();
    cout<<'\n';
}
struct DP {
    using Path=F;
    using Point=M;
    vector<M> a;
    vector<F> edge;
    const vector<int>& size;
    F add_vertex(int v,M light) {
        auto [b,c]=edge[v];
        return {b,b*(a[v]+light)+c*size[v]};
    }
    F vertex(int v) { return add_vertex(v,0); }
    M add_edge(F f) { return f.second; }
    M rake(M x,M y) { return x+y; }
    F compress(F x,F y) { return compose(x,y); }
};
void top_tree(int n,int q) {
    auto a=read_vector(n);
    Graph g(n);
    vector<int> from(n-1),to(n-1);
    vector<F> edge(n),input(n-1);
    edge[0]={1,0};
    for (int i=0;i<n-1;++i) {
        int u,v,b,c; cin>>u>>v>>b>>c;
        g[u].push_back(v); g[v].push_back(u);
        from[i]=u; to[i]=v; input[i]={b,c};
    }
    LevelAncestor t(g);
    for (int i=0;i<n-1;++i) {
        if (t.parent[from[i]]==to[i]) swap(from[i],to[i]);
        edge[to[i]]=input[i];
    }
    StaticTopTree<DP> st(g,{a,edge,t.size});
    while (q--) {
        int type,i,x; cin>>type>>i>>x;
        if (type==0) st.dp.a[i]=x;
        else { int y; cin>>y; i=to[i]; st.dp.edge[i]={x,y}; }
        st.update(i);
        cout<<st.all_prod().second.val()<<'\n';
    }
}
void stern() {
    using S=SternBrocotTree;
    auto output=[](S::Fraction z) { cout<<z.first<<' '<<z.second<<'\n'; };
    auto read=[](){ I a,b; cin>>a>>b; return S(a,b); };
    string op; cin>>op;
    if (op=="DECODE_PATH") {
        int k; cin>>k;
        S::Path p(k);
        for (auto& [c,len]:p) cin>>c>>len;
        output(S(p).value());
    } else if (op=="ENCODE_PATH") {
        auto p=read().path;
        cout<<p.size();
        for (auto [c,len]:p) cout<<' '<<c<<' '<<len;
        cout<<'\n';
    } else if (op=="LCA") {
        auto a=read(); output(a.lca(read()).value());
    } else if (op=="ANCESTOR") {
        I k; cin>>k; auto r=read().ancestor(k);
        if (r) output(*r);
        else cout<<"-1\n";
    } else {
        auto [l,r]=read().range();
        cout<<l.first<<' '<<l.second<<' '; output(r);
    }
}
void multiplicative() {
    using Mint=atcoder::static_modint<469762049>;
    I n,a,b; cin>>n>>a>>b;
    Min25Sieve sieve(n);
    auto cnt=sieve.prime_sums<Mint>([](I x){ return Mint(x); });
    auto sum=sieve.prime_sums<Mint>([](I x){ return Mint(x)*(x+1)/2; });
    for (int i=0;i<int(cnt.size());++i) cnt[i]=a*cnt[i]+b*sum[i];
    cout<<sieve.sum(cnt,[&](I p,int e){ return Mint(a)*e+Mint(b)*p; }).val()<<'\n';
}
int main(int argc,char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (argc!=2) return 1;
    string task=argv[1];
    if (task=="number_of_substrings") {
        string s; cin>>s;
        cout<<SuffixAutomaton(s).distinct()<<'\n';
        return 0;
    }
    int n; cin>>n;
    if (task=="manhattanmst") {
        vector<pair<I,I>> pts(n);
        for (auto& [x,y]:pts) cin>>x>>y;
        auto result=manhattan_mst(pts);
        cout<<result.cost<<'\n';
        for (auto e:result.edges) cout<<e.u<<' '<<e.v<<'\n';
        return 0;
    }
    if (task=="rational_approximation") {
        while (n--) {
            I limit,x,y; cin>>limit>>x>>y;
            auto [l,r]=SternBrocotTree(x,y).bounds(limit,limit);
            cout<<l.first<<' '<<l.second<<' '<<r.first<<' '<<r.second<<'\n';
        }
        return 0;
    }
    if (task=="aho_corasick") {
        AhoCorasick<> ac;
        for (int i=0;i<n;++i) { string s; cin>>s; ac.add(s); }
        ac.build();
        cout<<ac.size()<<'\n';
        for (int v=1;v<ac.size();++v) cout<<ac.parent(v)<<' '<<ac.link(v)<<'\n';
        for (int i=0;i<n;++i) cout<<(i?" ":"")<<ac.state(i);
        cout<<'\n';
        return 0;
    }
    if (task=="sum_of_floor_of_linear") {
        struct Node { I right,up,sum; };
        auto op=[](Node a,Node b) {
            return Node{a.right+b.right,a.up+b.up,a.sum+b.sum+a.up*b.right};
        };
        while (n--) {
            I len,m,a,b; cin>>len>>m>>a>>b;
            cout<<floor_sum_monoid<Node>(len,m,a,b,{1,0,0},{0,1,0},op,{}).sum<<'\n';
        }
        return 0;
    }
    if (task=="stern_brocot_tree") { while (n--) stern(); return 0; }
    if (task=="sum_of_multiplicative_function") { while (n--) multiplicative(); return 0; }
    if (task=="subset_convolution") {
        auto a=read_vector(1<<n);
        print(subset_convolution(a,read_vector(1<<n)));
        return 0;
    }
    if (task=="exp_of_set_power_series" || task=="log_of_set_power_series") {
        SetPowerSeries<M> f(read_vector(1<<n));
        print((task[0]=='e' ? f.exp() : f.log()).coef);
        return 0;
    }
    int m; cin>>m;
    if (task=="minimum_spanning_tree") {
        vector<BoruvkaEdge<I>> es(m);
        for (int i=0;i<m;++i) {
            cin>>es[i].u>>es[i].v>>es[i].cost;
            es[i].id=i;
        }
        auto mst=boruvka(n,es);
        cout<<mst.cost<<'\n';
        for (auto e:mst.edges) cout<<e.id<<' ';
        cout<<'\n';
    } else if (task=="minimum_steiner_tree") {
        MinimumSteinerTree<I> st(n);
        while (m--) { int u,v; I w; cin>>u>>v>>w; st.add_edge(u,v,w); }
        int k; cin>>k;
        vector<int> terminals(k);
        for (int& v:terminals) cin>>v;
        auto ans=st.solve(terminals);
        cout<<ans.cost.value()<<' '<<ans.edges.size()<<'\n';
        for (int i:ans.edges) cout<<i<<' ';
        cout<<'\n';
    } else if (task=="biconnected_components") {
        vector<pair<int,int>> edges(m);
        for (auto& [u,v]:edges) cin>>u>>v;
        BlockCutTree b(n,edges);
        cout<<b.blocks.size()<<'\n';
        for (const auto& block:b.blocks) {
            cout<<block.size();
            for (int v:block) cout<<' '<<v;
            cout<<'\n';
        }
    } else if (task=="jump_on_tree") {
        Graph g(n);
        for (int i=1;i<n;++i) {
            int u,v; cin>>u>>v;
            g[u].push_back(v); g[v].push_back(u);
        }
        LevelAncestor tree(g);
        while (m--) { int u,v,k; cin>>u>>v>>k; cout<<tree.jump(u,v,k)<<'\n'; }
    } else if (task=="point_set_tree_path_composite_sum_fixed_root") top_tree(n,m);
    else if (task=="staticrmq") {
        vector<int> a(n);
        for (int& v:a) cin>>v;
        SparseTable<int,lesser> st(a);
        while (m--) { int l,r; cin>>l>>r; cout<<st.prod(l,r)<<'\n'; }
    } else if (task=="point_add_range_sum") {
        DynamicSegmentTree<I,add_int,zero_int> st(0,n);
        for (int i=0;i<n;++i) { I a; cin>>a; st.set(i,a); }
        while (m--) {
            int t,x,y; cin>>t>>x>>y;
            if (t) cout<<st.prod(x,y)<<'\n';
            else st.multiply(x,y);
        }
    } else if (task=="range_affine_point_get") {
        DualSegmentTree<M,F,mapping,compose,identity_map> st(read_vector(n));
        while (m--) {
            int type,l; cin>>type>>l;
            if (type) cout<<st.get(l).val()<<'\n';
            else { int r,b,c; cin>>r>>b>>c; st.apply(l,r,{b,c}); }
        }
    } else if (task=="counting_eulerian_circuits") {
        vector<pair<int,int>> edges(m);
        for (auto& [u,v]:edges) cin>>u>>v;
        cout<<count_eulerian_circuits<M>(n,edges).val()<<'\n';
    } else if (task=="multipoint_evaluation_on_geometric_sequence") {
        int a,r; cin>>a>>r;
        print(multipoint_geometric<M>(read_vector(n),m,a,r));
    } else if (task=="min_plus_convolution_convex_arbitrary") {
        vector<I> a(n),b(m);
        for (auto& v:a) cin>>v;
        for (auto& v:b) cin>>v;
        // 凸列を両端で十分急な傾きの直線により延長する．
        auto cost=[&](int i,int j){
            int k=i-j;
            if (k<0) return b[j]+a[0]-3000000000LL*k;
            if (k>=n) return b[j]+a.back()+3000000000LL*(k-n+1);
            return a[k]+b[j];
        };
        auto col=smawk(n+m-1,m,cost);
        if (col!=monotone_minima(n+m-1,m,cost)) return 2;
        for (int i=0;i<n+m-1;++i) cout<<(i?" ":"")<<cost(i,col[i]);
        cout<<'\n';
    } else return 1;
}
