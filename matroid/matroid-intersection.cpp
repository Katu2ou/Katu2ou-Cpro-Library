/*
  <重み付き・重みなしマトロイド交差> C++17，GCC / Clang
    同じ n 要素上の 2 つのマトロイド a,b に共通な独立集合を求める．番号は 0 始まり．
    MatroidIntersection(a,b[,w]) は最大個数の解を vector<bool> で返す（従来の API）．
    w は長さ n の整数の vector．同じ個数なら重み和最小．省略・空列なら全て 0．
    内部の和・距離は MatroidWeight（符号付き 128 bit）．入力の各重みは 64 bit まで．

    MatroidIntersectionOptions opt;
    opt.maximize=true;             // 各個数で重み和を最大化（既定は最小化）
    opt.required={1};              // 必ず採用する番号．空も可
    opt.forbidden={2,3};           // 採用しない番号．空も可
    opt.limit=5;                   // 5 個に達したら終了．既定の -1 は最後まで
    auto z=matroid_intersection_solve(a,b,w,opt);
    z.feasible                     // 必須条件が矛盾，従属，limit 超過なら false
    z.slope[k]                     // optional<MatroidWeight>．ちょうど k 個の最適重み
    z.restore(k)                   // optional<vector<bool>>．未計算・不可能なら nullopt
    z.max_size, z.selected         // 計算した最大個数（解なしは -1）とその解
    z.best_size(), z.best()        // 個数自由の最適な個数と解．同値なら少ない方
    matroid_intersection_exact(a,b,k,w,opt) は limit=k にして restore(k) を返す．
    matroid_intersection_augment(a,b,I[,w]) は既存の最適な I を 1 回だけ増大．
    成功時 true，増大不能なら false．連続して求める場合は solve が高速．

    z.complete が true なら z.certificate は最大個数の証明．F を必須集合，U を
    必須・禁止以外，X を certificate が true の集合とする．F を縮約したランクで
    rank1=r1(X∪F)-r1(F)，rank2=r2((U＼X)∪F)-r2(F)．
    |F|+rank1+rank2=max_size が任意の共通独立集合のサイズの上界になる．
    limit で打ち切った場合は原則 complete=false．
    matroid_exchange_graph(a,b,I,opt) は共通独立集合 I の交換グラフを返す．
    .adj は隣接リスト，.source=n，.sink=n+1，.dot() は Graphviz 用文字列．
    必須要素と禁止要素は孤立点になる．第 5 引数 false なら冗長な交換辺を省略．

    [仕組み] 重みを c1+c2 に分割し，現在の集合が各側でそのサイズの最小重み
    となるよう保つ．交換の差額が非負なので Dijkstra を使える．距離で分割を
    更新し，最短路のうち辺数最小のものを BFS で選ぶ．重みなしは貪欲初期化＋BFS．
    [計算量] set 1 回を S，circuit 1 回を C，増大回数の上限を r，必須数を f とする．
    時間 O((f+r+1)S + (r+1)n(C+r+B))．B は重みなしで 1，重み付きで
    距離のビット数（最大 128）．減少キー対応の radix heap を使う．
    空間 O(n(r+1))＋各マトロイドの領域．各解は差分保存し，復元は O(n+r^2)．
    分割同士はグループを頂点とした残余グラフを使う．両側のグループ数の和を
    g とすると必須判定後の時間 O((r+1)(n+gB))，空間 O(n+g+r^2)（復元履歴込み）．
    単発 augment は初期ポテンシャルがないため重み付きのみ Bellman-Ford を使う．
    参考  https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_intersection.hpp.html
          https://www.or.uni-bonn.de/~held/combo/1415/lecturenotes/CombOpt.pdf 第 4.3 節
    検証  tests/verify.py
*/
#ifndef KATU2OU_MATROID_INTERSECTION
#define KATU2OU_MATROID_INTERSECTION
#include "matroid-common.cpp"
#include "partition-matroid.cpp"

struct MatroidIntersectionOptions {
    bool maximize=false;
    int limit=-1;
    std::vector<int> required, forbidden;
};

struct MatroidExchangeGraph {
    int source, sink;
    std::vector<std::vector<int>> adj;
    std::vector<bool> selected;
    explicit MatroidExchangeGraph(const std::vector<bool>& I)
        : source(int(I.size())), sink(source+1), adj(source+2), selected(I) {}
    std::string dot() const {
        std::string s="digraph exchange {\n";
        for (int v=0;v<=sink;++v) {
            const std::string id=std::to_string(v);
            s+="  "+id+" [label=\""+(v==source?"S":v==sink?"T":id)+"\",shape=";
            s+=(v>=source?"diamond":selected[v]?"box":"ellipse");
            s+="];\n";
            for (int u : adj[v]) s+="  "+id+" -> "+std::to_string(u)+";\n";
        }
        return s+"}\n";
    }
};

struct MatroidIntersectionResult {
    bool feasible=false, complete=false, maximize=false;
    int min_size=0, max_size=-1, rank1=0, rank2=0;
    std::vector<bool> initial, selected, certificate;
    std::vector<std::optional<MatroidWeight>> slope;
    std::vector<std::vector<int>> changes;

    std::optional<std::vector<bool>> restore(int k) const {
        if (!feasible || k<min_size || k>max_size) return std::nullopt;
        auto ans=initial;
        for (int j=0;j<k-min_size;++j)
            for (int e : changes[j]) ans[e]=!ans[e];
        return ans;
    }
    int best_size() const {
        if (!feasible) return -1;
        int k=min_size;
        for (int j=k+1;j<=max_size;++j)
            if (maximize ? *slope[j]>*slope[k] : *slope[j]<*slope[k]) k=j;
        return k;
    }
    std::optional<std::vector<bool>> best() const { return restore(best_size()); }
};

namespace matroid_detail {
using Cost = MatroidWeight;
constexpr Cost infinity = Cost(1)<<125;

// 1 側で挿入可能なら S から直接来られる．2 側も T について対称．
// この場合，他の交換辺は最短かつ最少辺数の増加路では使わない．
template<class A, class B>
MatroidExchangeGraph exchange(A& a, B& b, const Mask& I, const Mask& fixed,
                              const Mask& banned, bool full) {
    const int n=a.size();
    MatroidExchangeGraph g(I);
    a.set(I);
    b.set(I);
    Ids removable;
    for (int e=0;e<n;++e) if (I[e] && !fixed[e]) removable.push_back(e);
    for (int e=0;e<n;++e) if (!I[e] && !banned[e]) {
        auto left=a.circuit(e), right=b.circuit(e);
        if (left.empty()) {
            g.adj[g.source].push_back(e);
            if (full) for (int x : removable) g.adj[x].push_back(e);
        } else {
            for (int x : left) if (x!=e && !fixed[x]) g.adj[x].push_back(e);
        }
        if (right.empty()) {
            g.adj[e].push_back(g.sink);
            if (full) for (int x : removable) g.adj[e].push_back(x);
        } else {
            for (int x : right) if (x!=e && !fixed[x]) g.adj[e].push_back(x);
        }
    }
    return g;
}

// 各頂点を 1 バケットにだけ保持する．最小キー last との最高相違ビットで分類．
class RadixHeap {
    using U=unsigned __int128;
    std::vector<Cost>& key;
    Ids head,prev,next;
    Cost last=0;
    int total=0;
    int bucket(Cost x) const {
        U v=U(last)^U(x);
        auto high=static_cast<unsigned long long>(v>>64);
        if (high) return 128-__builtin_clzll(high);
        return v ? 64-__builtin_clzll(static_cast<unsigned long long>(v)) : 0;
    }
    void erase(int v, int b) {
        if (prev[v]<0) head[b]=next[v];
        else next[prev[v]]=next[v];
        if (next[v]>=0) prev[next[v]]=prev[v];
    }
    void link(int v) {
        int b=bucket(key[v]);
        prev[v]=-1;
        next[v]=head[b];
        if (next[v]>=0) prev[next[v]]=v;
        head[b]=v;
    }
public:
    explicit RadixHeap(std::vector<Cost>& d)
        : key(d),head(129,-1),prev(d.size()),next(d.size()) {}
    bool empty() const { return total==0; }
    void decrease(int v, Cost d) {
        assert(last<=d && d<key[v]);
        if (key[v]==infinity) ++total;
        else erase(v,bucket(key[v]));
        key[v]=d;
        link(v);
    }
    int pop() {
        if (head[0]<0) {
            int b=1;
            while (head[b]<0) ++b;
            last=key[head[b]];
            for (int v=head[b];v>=0;v=next[v]) last=std::min(last,key[v]);
            int v=head[b];
            head[b]=-1;
            while (v>=0) {
                int w=next[v];
                link(v);
                v=w;
            }
        }
        int v=head[0];
        erase(v,0);
        --total;
        return v;
    }
};

// 最短路の中でも辺数最小の経路が必要．失敗時は S からの到達可能集合を残す．
template<class Allowed>
Ids bfs(const MatroidExchangeGraph& g, Allowed allowed, Mask& reached) {
    Ids parent(g.adj.size(),-1), q{g.source};
    parent[g.source]=g.source;
    for (int j=0;j<int(q.size());++j) {
        int u=q[j];
        for (int v : g.adj[u]) if (parent[v]<0 && allowed(u,v)) {
            parent[v]=u;
            if (v==g.sink) {
                Ids path;
                for (int x=u;x!=g.source;x=parent[x]) path.push_back(x);
                std::reverse(path.begin(),path.end());
                return path;
            }
            q.push_back(v);
        }
    }
    reached.resize(g.source);
    for (int i=0;i<g.source;++i) reached[i]=(parent[i]>=0);
    return {};
}

inline Ids weighted_path(const MatroidExchangeGraph& g, std::vector<Cost>& c1,
                         std::vector<Cost>& c2, Mask& reached) {
    int s=g.source, t=g.sink;
    Cost start=infinity, finish=infinity;
    for (int v : g.adj[s]) start=std::min(start,c1[v]);
    for (int e=0;e<s;++e)
        if (!g.adj[e].empty() && g.adj[e][0]==t) finish=std::min(finish,c2[e]);
    auto length=[&](int u,int v)->Cost {
        if (u==s) return c1[v]-start;
        if (v==t) return c2[u]-finish;
        return g.selected[u] ? c1[v]-c1[u] : c2[u]-c2[v];
    };
    std::vector<Cost> d(t+1,infinity);
    RadixHeap pq(d);
    pq.decrease(s,0);
    while (!pq.empty()) {
        int u=pq.pop();
        if (u==t) break;
        for (int v : g.adj[u]) {
            Cost w=length(u,v);
            assert(w>=0);
            if (d[v]>d[u]+w) pq.decrease(v,d[u]+w);
        }
    }
    if (d[t]==infinity) {
        reached.resize(s);
        for (int e=0;e<s;++e) reached[e]=d[e]!=infinity;
        return {};
    }
    Ids path=bfs(g,[&](int u,int v) {
        return d[v]<=d[t] && d[u]+length(u,v)==d[v];
    },reached);
    assert(!path.empty());
    for (int e=0;e<s;++e) {
        Cost shift=std::min(d[e],d[t]);
        c1[e]-=shift;
        c2[e]+=shift;
    }
    return path;
}

// 分割同士は交換グラフを左右のグループに圧縮した最小費用 b-マッチングになる．
// 始点から左，右から終点への逆辺は単純増加路で使わないので省略する．
template<class Record>
void partition_paths(const PartitionMatroid& a,const PartitionMatroid& b,
                     const Mask& banned,const std::vector<Cost>& cost,
                     int limit,bool unweighted,MatroidIntersectionResult& z,Record record) {
    int n=a.size(), s=a.k+b.k, t=s+1;
    Ids cap1=a.r,cap2=b.r,pos(n,-1);
    std::vector<Ids> out(a.k),matched(b.k);
    std::vector<Cost> potential(t+1);
    Cost lowest=0;
    for (int e=0;e<n;++e) {
        if (z.initial[e]) {
            --cap1[a.part[e]];
            --cap2[b.part[e]];
        } else if (!banned[e]) {
            out[a.part[e]].push_back(e);
            lowest=std::min(lowest,cost[e]);
        }
    }
    // 重みがないときは辺を順に取って極大な割り当てから始める．
    if (unweighted) for (int e=0;e<n && z.max_size<limit;++e) {
        int x=a.part[e], y=b.part[e];
        if (z.initial[e] || banned[e] || !cap1[x] || !cap2[y]) continue;
        --cap1[x]; --cap2[y];
        pos[e]=int(matched[y].size());
        matched[y].push_back(e);
        record({e});
    }
    for (int v=0;v<b.k;++v) potential[a.k+v]=lowest;
    potential[t]=lowest;
    while (z.max_size<limit || limit==n) {
        std::vector<Cost> d(t+1,infinity);
        Ids prev(t+1,-1), via(t+1,-1);
        RadixHeap pq(d);
        pq.decrease(s,0);
        while (!pq.empty()) {
            int u=pq.pop();
            if (u==t) break;
            auto relax=[&](int v,Cost w,int e) {
                Cost nd=d[u]+w+potential[u]-potential[v];
                assert(nd>=d[u]);
                if (nd<d[v]) {
                    pq.decrease(v,nd);
                    prev[v]=u; via[v]=e;
                }
            };
            if (u==s) {
                for (int v=0;v<a.k;++v) if (cap1[v]>0) relax(v,0,-1);
            } else if (u<a.k) {
                for (int e : out[u]) if (pos[e]<0) relax(a.k+b.part[e],cost[e],e);
            } else {
                int v=u-a.k;
                if (cap2[v]>0) relax(t,0,-1);
                for (int e : matched[v]) relax(a.part[e],-cost[e],e);
            }
        }
        if (prev[t]<0) {
            // X は右端が到達不能の辺．到達可能な左から X へ出る辺は全て採用済み．
            z.complete=true;
            z.certificate.assign(n,false);
            for (int e=0;e<n;++e) if (!z.initial[e] && !banned[e]) {
                z.certificate[e]=(d[a.k+b.part[e]]==infinity);
                if (z.selected[e]) (z.certificate[e] ? z.rank1 : z.rank2)++;
            }
            return;
        }
        for (int v=0;v<=t;++v) potential[v]+=std::min(d[v],d[t]);
        Ids path;
        for (int v=t;v!=s;v=prev[v]) {
            int e=via[v];
            if (e<0) continue;
            path.push_back(e);
            int x=a.part[e], y=b.part[e];
            auto& adj=matched[y];
            if (pos[e]<0) {
                --cap1[x]; --cap2[y];
                pos[e]=int(adj.size());
                adj.push_back(e);
            } else {
                ++cap1[x]; ++cap2[y];
                int last=adj.back();
                adj[pos[e]]=last;
                pos[last]=pos[e];
                adj.pop_back();
                pos[e]=-1;
            }
        }
        std::reverse(path.begin(),path.end());
        record(std::move(path));
    }
}
} // namespace matroid_detail

template<class A,class B>
MatroidExchangeGraph matroid_exchange_graph(A a, B b, const std::vector<bool>& I,
        const MatroidIntersectionOptions& opt={}, bool full=true) {
    const int n=a.size();
    assert(n==b.size() && n==int(I.size()));
    return matroid_detail::exchange(a,b,I,matroid_detail::mask_of(n,opt.required),
                                  matroid_detail::mask_of(n,opt.forbidden),full);
}

template<class A,class B,class T=long long>
MatroidIntersectionResult matroid_intersection_solve(A a,B b,const std::vector<T>& w={},
                                                     const MatroidIntersectionOptions& opt={}) {
    using namespace matroid_detail;
    static_assert(std::is_integral_v<T> && sizeof(T)<=8, "use integer weights up to 64 bits");
    const int n=a.size();
    assert(n==b.size() && (w.empty() || int(w.size())==n) && opt.limit>=-1);
    MatroidIntersectionResult z;
    z.maximize=opt.maximize;
    z.slope.resize(n+1);
    z.initial=mask_of(n,opt.required);
    const auto banned=mask_of(n,opt.forbidden);
    const int limit=opt.limit<0 ? n : std::min(n,opt.limit);
    auto& I=z.selected;
    I=z.initial;
    z.min_size=matroid_detail::count(I);
    if (limit<z.min_size) return z;
    for (int e=0;e<n;++e) if (I[e] && banned[e]) return z;
    if (z.min_size && (basis(a,I)!=I || basis(b,I)!=I)) return z;
    z.feasible=true;
    z.max_size=z.min_size;
    std::vector<Cost> c1(n),c2(n);
    Cost total=0;
    if (!w.empty()) for (int e=0;e<n;++e) {
        c1[e]=opt.maximize ? -Cost(w[e]) : Cost(w[e]);
        if (I[e]) total+=Cost(w[e]);
    }
    z.slope[z.max_size]=total;
    auto augment=[&](Ids path) {
        for (int e : path) {
            if (!w.empty()) total+=I[e] ? -Cost(w[e]) : Cost(w[e]);
            I[e]=!I[e];
        }
        z.changes.push_back(std::move(path));
        z.slope[++z.max_size]=total;
    };
    if constexpr (std::is_same_v<A,PartitionMatroid> && std::is_same_v<B,PartitionMatroid>) {
        partition_paths(a,b,banned,c1,limit,w.empty(),z,augment);
        return z;
    }
    if (w.empty()) {
        a.set(I); b.set(I);
        for (int e=0;e<n && z.max_size<limit;++e) {
            if (I[e] || banned[e] || !a.circuit(e).empty() || !b.circuit(e).empty()) continue;
            augment({e});
            a.set(I); b.set(I);
        }
    }
    while (z.max_size<limit || limit==n) {
        auto g=exchange(a,b,I,z.initial,banned,false);
        Mask reached;
        Ids path=w.empty() ? bfs(g,[](int,int){return true;},reached)
                           : weighted_path(g,c1,c2,reached);
        if (path.empty()) {
            z.complete=true;
            z.certificate.assign(n,false);
            for (int e=0;e<n;++e) if (!z.initial[e] && !banned[e]) {
                z.certificate[e]=!reached[e];
                if (I[e]) (reached[e] ? z.rank2 : z.rank1)++;
            }
            break;
        }
        augment(std::move(path));
    }
    return z;
}

template<class A,class B,class T=long long>
std::optional<std::vector<bool>> matroid_intersection_exact(A a,B b,int k,
              const std::vector<T>& w={}, MatroidIntersectionOptions opt={}) {
    if (k<0 || k>a.size()) return std::nullopt;
    opt.limit=k;
    return matroid_intersection_solve(std::move(a),std::move(b),w,opt).restore(k);
}

template<class A,class B,class T=int>
std::vector<bool> MatroidIntersection(A a,B b,const std::vector<T>& weights={}) {
    return matroid_intersection_solve(std::move(a),std::move(b),weights).selected;
}

// 外部から任意の最適解を渡す従来の単発 API．重みと辺数を別々に最適化する．
template<class A,class B,class T=int>
bool matroid_intersection_augment(A& a,B& b,std::vector<bool>& I,const std::vector<T>& w={}) {
    using namespace matroid_detail;
    int n=a.size();
    assert(b.size()==n && int(I.size())==n && (w.empty() || int(w.size())==n));
    auto g=exchange(a,b,I,Mask(n),Mask(n),false);
    Mask reached;
    Ids path;
    if (w.empty()) path=bfs(g,[](int,int){return true;},reached);
    else {
        std::vector<Cost> d(n+2,infinity),delta(n+2);
        d[n]=0;
        for (int e=0;e<n;++e) delta[e]=I[e] ? -Cost(w[e]) : Cost(w[e]);
        for (int step=0;step<n+1;++step) {
            bool updated=false;
            for (int u=0;u<=n;++u) if (d[u]!=infinity)
                for (int v : g.adj[u]) if (d[v]>d[u]+delta[v]) {
                    d[v]=d[u]+delta[v];
                    updated=true;
                }
            if (!updated) break;
        }
        path=bfs(g,[&](int u,int v){return d[u]+delta[v]==d[v];},reached);
    }
    for (int e : path) I[e]=!I[e];
    return !path.empty();
}
#endif
