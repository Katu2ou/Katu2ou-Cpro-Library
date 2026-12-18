// n<=8 の全ての部分集合から独立性・回路・最適値・最大性の証明を直接検証する．
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../matroid-all.cpp"
#include <climits>
#include <iostream>
#include <random>
using namespace std;
using Mask=vector<bool>;
using V=vector<int>;
using W=MatroidWeight;
using Weights=vector<long long>;
using Table=vector<char>;
using Edges=vector<pair<int,int>>;
mt19937_64 rng(20261218);
int rnd(int n) { return int(rng()%n); }
int pop(int x) { return __builtin_popcount(unsigned(x)); }
int low(int x) { return __builtin_ctz(unsigned(x)); }
Mask state(int n,int x) {
    Mask res(n);
    for (int i=0;i<n;i++) res[i]=x>>i&1;
    return res;
}
int encode(const Mask& v) {
    int res=0;
    for (int i=0;i<int(v.size());i++) if (v[i]) res|=1<<i;
    return res;
}
int rank_of(const Table& t,int mask) {
    int r=0;
    for (int m=mask;m;m=(m-1)&mask) if (t[m]) r=max(r,pop(m));
    return r;
}
struct Case {
    AnyMatroid m;
    Table ok;
};
int circuits=0, states=0, solves=0, slope_checks=0;

void verify_circuit(Case c) {
    int n=c.m.size();
    assert((1<<n)==int(c.ok.size()));
    V order;
    for (int s=0;s<(1<<n);s++) if (c.ok[s]) order.push_back(s);
    shuffle(order.begin(),order.end(),rng);
    for (int s : order) {
        c.m.set(state(n,s));
        ++states;
        for (int e=0;e<n;e++) if (!(s>>e&1)) {
            int t=s|(1<<e), expect=0, got=0;
            if (!c.ok[t]) {
                for (int j=0;j<n;j++) if ((t>>j&1) && c.ok[t^(1<<j)]) expect|=1<<j;
            }
            for (int j : c.m.circuit(e)) {
                assert(j>=0 && j<n && !(got>>j&1));
                got|=1<<j;
            }
            assert(got==expect);
            ++circuits;
        }
    }
    int s=rnd(1<<n);
    assert(matroid_independent(c.m,state(n,s))==bool(c.ok[s]));
    assert(matroid_rank(c.m,state(n,s))==rank_of(c.ok,s));
}

// GF(3) は線形結合を全列挙して照合する．
struct F {
    int x;
    F(int v=0) : x((v%3+3)%3) {}
    F operator*(F y) const {return x*y.x;}
    F operator-(F y) const {return x-y.x;}
    F operator/(F y) const {assert(y.x); return x*y.x;}
    bool operator==(F y) const {return x==y.x;}
};
Table independent_from_dependencies(Table dep,int n) {
    for (int i=0;i<n;++i) for (int s=0;s<(1<<n);++s)
        if (s>>i&1) dep[s]|=dep[s^(1<<i)];
    for (auto& x : dep) x=!x;
    return dep;
}
Case field(int n) {
    int d=rnd(6), count=1;
    vector<vector<F>> rows(n,vector<F>(d));
    for (auto& v : rows) {
        count*=3;
        for (auto& x : v) x=rnd(3);
    }
    Table dep(1<<n);
    for (int code=1;code<count;code++) {
        V sum(d);
        int s=0,t=code;
        for (int i=0;i<n;i++,t/=3) if (t%3) {
            s|=1<<i;
            for (int j=0;j<d;j++) sum[j]+=rows[i][j].x*(t%3);
        }
        if (all_of(sum.begin(),sum.end(),[](int x){return x%3==0;})) dep[s]=1;
    }
    return {LinearMatroid<F>(rows),independent_from_dependencies(dep,n)};
}
Case binary(int n) {
    V a(n);
    for (int& x : a) x=rnd(16);
    Table dep(1<<n);
    for (int s=1;s<(1<<n);s++) {
        int v=0;
        for (int j=0;j<n;j++) if (s>>j&1) v^=a[j];
        dep[s]=(v==0);
    }
    return {BinaryLinearMatroid(a),independent_from_dependencies(dep,n)};
}

vector<Case> graphs(int n) {
    int v=1+rnd(6);
    Edges es;
    for (int i=0;i<n;i++) es.emplace_back(rnd(v),rnd(v));
    Table forest(1<<n),pseudoforest(1<<n),deletable(1<<n);
    V component(1<<n);
    for (int s=0;s<(1<<n);s++) {
        V labels(v); iota(labels.begin(),labels.end(),0);
        for (int i=0;i<n;i++) if (s>>i&1) {
            auto [x,y]=es[i];
            int a=labels[x],b=labels[y];
            for (int& z : labels) if (z==a) z=b;
        }
        V balance(v);
        for (int i=0;i<v;i++) {
            ++balance[labels[i]];
            component[s]+=(labels[i]==i);
        }
        for (int i=0;i<n;i++) if (s>>i&1) --balance[labels[es[i].first]];
        forest[s]=(pop(s)==v-component[s]);
        pseudoforest[s]=*min_element(balance.begin(),balance.end())>=0;
    }
    for (int s=0;s<(1<<n);s++) deletable[s]=(component[s^((1<<n)-1)]==component.back());
    return {{GraphMatroid(v,es),forest},{BicircularMatroid(v,es),pseudoforest},
            {CographicMatroid(v,es),deletable},{DualMatroid(GraphMatroid(v,es)),deletable}};
}
Case laminar(int n) {
    int k=1+rnd(7);
    V p(k),cap(k),g(n);
    for (int j=0;j<k;j++) {p[j]=rnd(j+1)-1;cap[j]=rnd(5);}
    for (int& e:g) e=rnd(k);
    Table ok(1<<n,1);
    for (int s=0;s<(1<<n);s++) {
        V a=cap;
        for (int j=0;j<n;++j) if (s>>j&1)
            for (int x=g[j];x>=0;x=p[x]) if (--a[x]<0) ok[s]=0;
    }
    return {LaminarMatroid(p,cap,g),ok};
}
Case partitioned(int n) {
    int k=1+rnd(5);
    V cap(k),g(n);
    for (int& x:cap) x=rnd(4);
    for (int& x:g) x=rnd(k);
    Table ok(1<<n,1);
    for (int s=0;s<(1<<n);s++) {
        V a=cap;
        for (int j=0;j<n;j++) if ((s>>j&1) && --a[g[j]]<0) ok[s]=0;
    }
    return {PartitionMatroid(n,k,cap,g),ok};
}
Case transversal(int n) {
    int r=rnd(7);
    Edges edges;
    Table ok(1<<n); ok[0]=1;
    for (int j=0;j<r;++j) {
        int adj=rnd(1<<n);
        for (int i=0;i<n;++i) if (adj>>i&1) edges.emplace_back(i,j);
        for (int s=(1<<n)-1;s>=0;--s) if (ok[s])
            for (int b=adj&~s;b;b&=b-1) ok[s|(b&-b)]=1;
    }
    TransversalMatroid m(n,r,edges);
    assert(m.maximum_matching()==rank_of(ok,(1<<n)-1));
    return {m,ok};
}
// 全ての単純パスの頂点集合を列挙し，重ならないように選ぶ部分集合 DP．
Case paths(int n) {
    int v=1+rnd(6), goals=rnd(1<<v);
    V sources(n),targets,adj(v);
    Edges es;
    for (int& x:sources) x=rnd(v);
    for (int u=0;u<v;u++) {
        if (goals>>u&1) targets.push_back(u);
        adj[u]=rnd(1<<v);
        for (int j=0;j<v;j++) if (adj[u]>>j&1) es.emplace_back(u,j);
    }
    vector<V> possible(v);
    for (int i=0;i<v;i++) {
        auto dfs=[&](auto&& self,int u,int mask)->void {
            mask|=1<<u;
            if (goals>>u&1) { possible[i].push_back(mask); return; }
            for (int b=adj[u]&~mask;b;b&=b-1) self(self,low(b),mask);
        };
        dfs(dfs,i,0);
    }
    Table ok(1<<n);ok[0]=1;
    vector<Table> dp(1<<n,Table(1<<v));
    dp[0][0]=1;
    for (int s=1;s<(1<<n);s++) {
        int e=low(s);
        for (int mask=0;mask<(1<<v);mask++) if (dp[s^(1<<e)][mask])
            for (int t:possible[sources[e]]) if (!(mask&t)) dp[s][mask|t]=ok[s]=1;
    }
    return {Gammoid(v,es,targets,sources),ok};
}

Table unite(const Table& a,const Table& b) {
    Table c(a.size());
    for (int s=0;s<int(c.size());s++) {
        for (int t=s;;t=(t-1)&s) {
            if (a[t] && b[s^t]) { c[s]=1; break; }
            if (t==0) break;
        }
    }
    return c;
}
void check_parts(const MatroidPartitionResult& z,const vector<Table>& parts) {
    V groups(z.groups);
    int total=0;
    assert(z.groups==int(parts.size()));
    for (int i=0;i<int(z.part.size());i++) if (z.part[i]>=0) {
        assert(z.part[i]<z.groups);
        groups[z.part[i]]|=1<<i;
        ++total;
    }
    assert(total==z.size && z.full==(total==int(z.part.size())));
    for (int j=0;j<z.groups;j++) assert(parts[j][groups[j]]);
}
vector<Case> operators_on(const Case& a,const Case& b) {
    int n=a.m.size(),full=(1<<n)-1;
    int f=rnd(1<<n), k=rnd(n+1), r=rank_of(a.ok,full), rf=rank_of(a.ok,f);
    V ids;
    for (int i=0;i<n;i++) if (f>>i&1) ids.push_back(i);
    ContractedMatroid shrink(a.m,ids);
    Table con(1<<shrink.size()),dual(1<<n),trim(1<<n);
    for (int s=0;s<int(con.size());s++) {
        int t=f;
        for (int j=0;j<shrink.size();j++) {
            assert(shrink.local_id(shrink.original_id(j))==j);
            if (s>>j&1) t|=1<<shrink.original_id(j);
        }
        con[s]=(rank_of(a.ok,t)==rf+pop(s));
    }
    verify_circuit({shrink,con});
    for (int s=0;s<=full;s++) {
        dual[s]=(rank_of(a.ok,full^s)==r);
        trim[s]=a.ok[s] && pop(s)<=k;
    }
    vector<AnyMatroid> ms{a.m,b.m};
    Table u=unite(a.ok,b.ok);
    auto z=matroid_partition(ms);
    assert(z.size==rank_of(u,full));
    check_parts(z,{a.ok,b.ok});
    auto best=minimum_matroid_partition(a.m);
    Table layer(1<<n);layer[0]=1;
    int d=0;
    while (d<n && !layer[full]) { layer=unite(layer,a.ok); ++d; }
    assert(bool(best)==bool(layer[full]));
    if (best) {
        assert(best->full && best->groups==d);
        check_parts(*best,vector<Table>(d,a.ok));
    }
    return {{DualMatroid(a.m),dual},{TruncatedMatroid(a.m,k),trim},{MatroidUnion(ms),u}};
}

W cost(const Weights& w,int s) {
    W ans=0;
    if (!w.empty()) for (;s;s&=s-1) ans+=W(w[low(s)]);
    return ans;
}
void check_greedy(const Case& a,const Weights& w,bool maximize) {
    int n=a.m.size();
    int k=rnd(n+1),r=rank_of(a.ok,(1<<n)-1);
    for (int mode=0;mode<3;mode++) {
        int target=mode==0 ? -1 : mode==1 ? k : r;
        auto z=mode==2 ? matroid_basis(a.m,w,maximize) : matroid_greedy(a.m,w,maximize,target);
        assert(z.feasible==(target<=r));
        if (!z.feasible) continue;
        int s=encode(z.selected);
        assert(a.ok[s] && z.size==pop(s) && z.weight==cost(w,s));
        if (target>=0) assert(target==z.size);
        for (int t=0;t<(1<<n);t++) if (a.ok[t] && (target<0 || pop(t)==target))
            assert(maximize ? z.weight>=cost(w,t) : z.weight<=cost(w,t));
    }
}

void check_intersection(const Case& a,const Case& b,const Weights& w,MatroidIntersectionOptions opt) {
    int n=a.m.size(), full=(1<<n)-1, fixed=0,banned=0;
    for (int e:opt.required) fixed|=1<<e;
    for (int e:opt.forbidden) banned|=1<<e;
    vector<optional<W>> expected(n+1);
    auto valid=[&](int s){
        return a.ok[s] && b.ok[s] && !(s&banned) && (s&fixed)==fixed;
    };
    auto better=[&](W x,W y){ return opt.maximize ? x>y : x<y; };
    for (int s=0;s<=full;s++) if (valid(s)) {
        int k=pop(s);
        W v=cost(w,s);
        if (!expected[k] || better(v,*expected[k])) expected[k]=v;
    }
    auto z=matroid_intersection_solve(a.m,b.m,w,opt);
    ++solves;
    assert(z.feasible==bool(expected[pop(fixed)]));
    assert(z.slope==expected);
    int best=-1,last=-1;
    for (int k=0;k<=n;k++) {
        auto sol=z.restore(k);
        assert(bool(sol)==bool(expected[k]));
        if (!sol) continue;
        ++slope_checks;
        int s=encode(*sol);
        assert(valid(s) && pop(s)==k && cost(w,s)==*expected[k]);
        if (best<0 || better(*expected[k],*expected[best])) best=k;
        last=k;
    }
    assert(z.max_size==last && z.best_size()==best && z.best()==z.restore(best));
    int goal=rnd(n+1);
    auto exact=matroid_intersection_exact(a.m,b.m,goal,w,opt);
    assert(bool(exact)==bool(expected[goal]));
    if (exact) {
        int s=encode(*exact);
        assert(valid(s) && pop(s)==goal && cost(w,s)==*expected[goal]);
    }
    if (!z.feasible) return;
    assert(z.complete && z.selected==*z.restore(last));
    int left=encode(z.certificate),right=full^fixed^banned^left;
    assert((left&(fixed|banned))==0);
    assert(rank_of(a.ok,left|fixed)==z.rank1+pop(fixed));
    assert(rank_of(b.ok,right|fixed)==z.rank2+pop(fixed));
    assert(z.rank1+z.rank2+pop(fixed)==last);

    int s=encode(*z.restore(pop(fixed)+rnd(last-pop(fixed)+1)));
    auto graph=matroid_exchange_graph(a.m,b.m,state(n,s),opt);
    assert(graph.source==n && graph.sink==n+1);
    vector<Table> adj(n+2,Table(n+2));
    for (int e=0;e<n;e++) if (!((s|banned)>>e&1)) {
        int t=s|(1<<e);
        adj[n][e]=a.ok[t];
        adj[e][n+1]=b.ok[t];
        for (int i=0;i<n;i++) if ((s&~fixed)>>i&1) {
            adj[i][e]=a.ok[t^(1<<i)];
            adj[e][i]=b.ok[t^(1<<i)];
        }
    }
    for (int i=0;i<n+2;i++) {
        Table row(n+2);
        for (int j:graph.adj[i]) ++row[j];
        assert(row==adj[i]);
    }
    if (fixed==0 && banned==0 && !opt.maximize) {
        AnyMatroid x=a.m,y=b.m;
        Mask I(n);
        for (int j=1;j<=last;j++) {
            assert(matroid_intersection_augment(x,y,I,w));
            int v=encode(I);
            assert(valid(v) && pop(v)==j && cost(w,v)==*expected[j]);
        }
        assert(!matroid_intersection_augment(x,y,I,w));
    }
}

void edges_and_stress() {
    PartitionMatroid free4(4,1,{4},{0,0,0,0});
    Weights w{LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX};
    auto z=matroid_intersection_solve(free4,free4,w);
    assert(*z.slope[2]==W(2)*LLONG_MIN && z.best_size()==2);
    MatroidIntersectionOptions opt;
    opt.maximize=true; opt.limit=2;
    auto y=matroid_intersection_solve(free4,free4,w,opt);
    assert(*y.slope[2]==W(2)*LLONG_MAX && !y.complete && !y.restore(3));
    opt.required={1,1};opt.forbidden={1};
    assert(!matroid_intersection_solve(free4,free4,w,opt).feasible);
    assert(!matroid_intersection_exact(free4,free4,-1));
    assert(!matroid_intersection_exact(free4,free4,5));
    auto g=matroid_exchange_graph(free4,free4,Mask(4));
    assert(g.dot().find("4 -> 0;")!=string::npos && g.dot().find("0 -> 5;")!=string::npos);
    assert(arboricity(4,{{0,1},{1,2},{2,0},{1,3},{0,3},{2,3}})==2);
    assert(arboricity(1,{{0,0}})==-1);
    assert(arboricity(0,{})==0);
    MatroidUnion empty(free4,0);
    assert(!empty.add(0) && empty.circuit(0)==V{0});
    vector<bitset<131>> rows(132);
    for (int i=0;i<131;i++) { rows[i].set(i); rows.back().set(i); }
    BinaryLinearMatroid xor_basis(rows);
    Mask I(132,true);I.back()=false;
    xor_basis.set(I);
    assert(xor_basis.circuit(131).size()==132);
    BinaryLinearMatroid packed(65,{{0,1},{1,0},{1,~uint64_t(0)}});
    packed.set({true,true,false});
    assert(packed.circuit(2).size()==3);
    Gammoid zero(2,{},V{0,1});
    zero.set({true,false});assert(zero.circuit(1).empty());

    constexpr int n=100000;
    Edges es;
    for (int i=0;i<n;i++) es.emplace_back(i,(i+1)%n);
    GraphMatroid forest(n,es);
    Mask path(n,true);
    path.back()=false;
    forest.set(path);
    assert(int(forest.circuit(n-1).size())==n);
    CographicMatroid dual(n,es);
    Mask cut(n);cut.back()=true;
    dual.set(cut);
    assert(dual.circuit(0).size()==2);
    V parent(n),groups(n),cap(n,1);
    for (int i=0;i<n;i++) {parent[i]=i-1; groups[i]=i;}
    LaminarMatroid chain(parent,cap,groups);
    chain.set(cut);
    assert(chain.circuit(0).size()==2);
}
// 同じ問題を分割専用ソルバーと，AnyMatroid で型を隠した汎用版に与える．
void partition_tests() {
    for (int test=0;test<3000;++test) {
        int n=rnd(31),l=1+rnd(9),r=1+rnd(9);
        V x(n),y(n),cap1(l),cap2(r);
        Weights w(n);
        for (int& a:cap1) a=rnd(5);
        for (int& a:cap2) a=rnd(5);
        MatroidIntersectionOptions o;
        o.maximize=test%2;
        for (int e=0;e<n;++e) {
            x[e]=rnd(l);y[e]=rnd(r);
            w[e]=(test%3==0) ? (rnd(2)?LLONG_MAX-rnd(8):LLONG_MIN+rnd(8)) : rnd(51)-25;
            int typ=rnd(20);
            if (typ==0) o.required.push_back(e);
            if (typ==1) o.forbidden.push_back(e);
        }
        PartitionMatroid a(n,l,cap1,x),b(n,r,cap2,y);
        if (test%5==0) w.clear();
        auto z=matroid_intersection_solve(a,b,w,o);
        auto ref=matroid_intersection_solve(AnyMatroid(a),AnyMatroid(b),w,o);
        assert(z.feasible==ref.feasible && z.max_size==ref.max_size && z.slope==ref.slope);
        if (!z.feasible) continue;
        for (int k=z.min_size;k<=z.max_size;++k) {
            auto chosen=*z.restore(k);
            V c1=cap1,c2=cap2;
            W val=0;
            for (int e=0;e<n;++e) if (chosen[e]) {
                assert(--c1[x[e]]>=0 && --c2[y[e]]>=0);
                if (!w.empty()) val+=w[e];
            }
            for (int e:o.required) assert(chosen[e]);
            for (int e:o.forbidden) assert(!chosen[e]);
            assert(val==*z.slope[k] && count(chosen.begin(),chosen.end(),true)==k);
        }
        Mask f(n),u(n);
        for (int e:o.required) {
            f[e]=true;
            --cap1[x[e]]; --cap2[y[e]];
        }
        for (int e:o.forbidden) u[e]=true;
        int bound=z.min_size;
        for (int e=0;e<n;++e) if (!f[e] && !u[e]) {
            if (z.certificate[e]) bound+=(cap1[x[e]]-- > 0);
            else bound+=(cap2[y[e]]-- > 0);
        }
        assert(z.complete && bound==z.max_size);
        int k=rnd(n+1);
        auto one=matroid_intersection_exact(a,b,k,w,o);
        assert(bool(one)==bool(ref.slope[k]));
    }
}

int main() {
    edges_and_stress();
    for (int t=0;t<360;t++) {
        int n=t%9;
        auto cases=graphs(n);
        cases.push_back(partitioned(n));
        cases.push_back(laminar(n));
        cases.push_back(transversal(n));
        cases.push_back(binary(n));
        cases.push_back(field(n));
        cases.push_back(paths(n));
        auto extra=operators_on(cases[rnd(10)],cases[rnd(10)]);
        cases.insert(cases.end(),extra.begin(),extra.end());
        Weights w(n);
        for (auto& v:w) {
            v=rnd(17)-8;
            if (t%4==0) v=rnd(2) ? LLONG_MIN+rnd(10) : LLONG_MAX-rnd(10);
        }
        for (auto& a:cases) {
            verify_circuit(a);
            check_greedy(a,w,t%2==0);
            auto& b=cases[rnd(int(cases.size()))];
            check_intersection(a,b,w,{});
            MatroidIntersectionOptions opt;
            opt.maximize=true;
            for (int i=0;i<n;i++) {
                int r=rnd(10);
                if (r==0) opt.required.push_back(i);
                if (r==1) opt.forbidden.push_back(i);
            }
            check_intersection(a,b,w,opt);
            opt.maximize=false;
            check_intersection(a,b,{},opt);
        }
    }
    partition_tests();
    cout<<"partition fast path vs generic: 3000 OK\n";
    cout<<"states="<<states<<" circuits="<<circuits<<" solves="<<solves
        <<" restored optima="<<slope_checks<<" OK\n";
}
