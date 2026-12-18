// 旧版での 2 件の誤答と，既存 3 種の 6 通りの組合せを再検査．
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../matroid-all.cpp"
#include "../matroid-all.cpp"
#include <random>
#include <iostream>
using namespace std;
using V = vector<int>;
using Edges = vector<pair<int,int>>;
using Table = vector<char>;
mt19937 rng(240617);
int rnd(int n) {return rng()%n;}
int pop(int m){return __builtin_popcount(unsigned(m));}
int circuits[3]{}, checks[2]{};
vector<bool> state(int n,int mask){
    vector<bool> v(n);
    for(int i=0;i<n;i++) v[i]=mask>>i&1;
    return v;
}

// 部分集合ごとに，分割の容量，無向閉路，異なる相手への割り当てを独立に判定．
Table feasible(const PartitionMatroid& p){
    Table ok(1<<p.n,1);
    for(int m=0;m<(int)ok.size();m++){
        V cap=p.r;
        for(int i=0;i<p.n;i++) if(m>>i&1) if(--cap[p.part[i]]<0) ok[m]=0;
    }
    return ok;
}
Table feasible(const GraphMatroid& g){
    Table ok(1<<g.size(),1);
    for(int m=0;m<(int)ok.size();m++){
        V label(g.V);iota(label.begin(),label.end(),0);
        for(int i=0;i<g.size();i++) if(m>>i&1){
            auto [x,y]=g.edges[i];
            int l=label[x],r=label[y];
            if(l==r) ok[m]=0;
            for(auto &v:label) if(v==l) v=r;
        }
    }
    return ok;
}
Table feasible(const TransversalMatroid& t){
    Table ok(1<<t.M);ok[0]=1;
    for(int j=0;j<t.W;j++){
        int neighbors=0;
        for(int i=0;i<t.M;i++) for(int x:t.to[i]) if(x==j)neighbors|=1<<i;
        for(int m=(1<<t.M)-1;m>=0;m--) if(ok[m]){
            for(int b=neighbors&~m;b;b&=b-1)ok[m|(b&-b)]=1;
        }
    }
    return ok;
}

template<class A> Table verify_circuit(A a, int id){
    Table ok=feasible(a);
    for(int m=0;m<(int)ok.size();m++) if(ok[m]){
        a.set(state(a.size(),m));
        for(int i=0;i<a.size();i++) if(!(m>>i&1)){
            int u=m|(1<<i),expect=0,ans=0;
            if(!ok[u]){
                for(int j=0;j<a.size();j++) if((u>>j&1) && ok[u^(1<<j)]) expect|=1<<j;
            }
            for(int j:a.circuit(i)){
                assert(0<=j&&j<a.size()&&!(ans>>j&1));
                ans|=1<<j;
            }
            assert(ans==expect);
            ++circuits[id];
        }
    }
    return ok;
}
template<class A,class B> void verify_pair(A a,B b,const vector<long long>& w){
    int n=a.size();
    auto x=feasible(a),y=feasible(b);
    V cost(1<<n);
    pair<int,int> best{0,0};
    for(int m=0;m<(1<<n);m++) if(x[m] && y[m]){
        for(int i=0;i<n;i++) if(m>>i&1) cost[m]+=w[i];
        best=max(best,make_pair(pop(m),-cost[m]));
    }
    for(int weighted:{0,1}){
        auto sel=weighted?MatroidIntersection(a,b,w):MatroidIntersection(a,b);
        assert(int(sel.size())==n);
        int chosen=0;
        for(int i=0;i<n;i++) if(sel[i]) chosen|=1<<i;
        assert(x[chosen] && y[chosen] && pop(chosen)==best.first);
        if(weighted) assert(cost[chosen]==-best.second);
        ++checks[weighted];
    }
}

PartitionMatroid partition_case(int n){
    int k=1+rnd(5);
    V p(n),c(k);
    for(int &v:p) v=rnd(k);
    for(int &v:c) v=rnd(4);
    return {n,k,c,p};
}
GraphMatroid graph_case(int n){
    int v=2+rnd(6);
    Edges es;
    for(int i=0;i<n;i++){
        int x=rnd(v), y=rnd(v-1);
        es.emplace_back(x,y+(y>=x)); // 多重辺あり，自己ループは別に検査
    }
    return {v,es};
}
TransversalMatroid transversal_case(int n){
    int r=rnd(7);
    Edges es;
    for(int i=0;i<n;i++)for(int j=0;j<r;j++)if(rnd(3)==0)es.emplace_back(i,j);
    return {n,r,es};
}
int main(){
    GraphMatroid g(1,{{0,0}});
    PartitionMatroid p(1,1,{1},{0});
    g.set({false});
    assert(g.circuit(0)==V{0});
    assert(!MatroidIntersection(g,p)[0]);
    assert(MatroidIntersection(p,p,vector<int>{600000000})[0]);
    assert(MatroidIntersection(p,p,vector<long long>{600000000})[0]);
    for(int i=0;i<2000;i++){
        int n=i%11;
        auto p1=partition_case(n),p2=partition_case(n);
        auto g1=graph_case(n),g2=graph_case(n);
        auto t1=transversal_case(n),t2=transversal_case(n);
        verify_circuit(p1,0); verify_circuit(g1,1); verify_circuit(t1,2);
        vector<long long> w(n);
        for(auto &z:w) z=rnd(31)-15;
        verify_pair(p1,p2,w);verify_pair(g1,g2,w);verify_pair(t1,t2,w);
        if(i%2){
            verify_pair(p1,g1,w);verify_pair(p1,t1,w);verify_pair(g1,t1,w);
        }else{
            verify_pair(g1,p1,w);verify_pair(t1,p1,w);verify_pair(t1,g1,w);
        }
    }
    cout<<"loop-free circuit checks, P/G/T: "<<circuits[0]<<" "<<circuits[1]<<" "<<circuits[2]<<endl;
    cout<<"intersection, unweighted / small signed long long: "<<checks[0]<<" / "<<checks[1]<<" OK"<<endl;
}
