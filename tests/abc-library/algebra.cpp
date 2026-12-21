#include "../../matrix/semiring-matrix.cpp"
#include "../../fps-polynomial/multipoint-evaluation-geometric.cpp"
#include "../../fps-polynomial/set-power-series.cpp"
#include <iostream>
#include <random>
using namespace std;
using M=atcoder::modint998244353;
using V=vector<M>;
using SPS=SetPowerSeries<M>;

V slow(const V& a,const V& b) {
    V c(a.size());
    for (int s=0;s<int(a.size());++s) {
        for (int t=s;t;t=(t-1)&s) c[s]+=a[t]*b[s^t];
        c[s]+=a[0]*b[s];
    }
    return c;
}
int minimum(int x,int y) { return min(x,y); }
int maximum(int x,int y) { return max(x,y); }
int top_value() { return 1000000000; }
int bottom_value() { return -1; }
using Matrix=SemiringMatrix<int,minimum,maximum,top_value,bottom_value>;

int main() {
    mt19937 rng(8391035);
    for (int q=0;q<180;++q) {
        int n=q%8,N=1<<n;
        V a(N),b(N),one(N);
        one[0]=1;
        for (auto& x:a) x=rng();
        for (auto& x:b) x=rng();
        assert(subset_convolution(a,b)==slow(a,b));
        b[0]=0;
        SPS f(b);
        V exp=one,term=one;
        for (int i=1;i<=n;++i) {
            term=slow(term,b);
            for (int j=0;j<N;++j) { term[j]/=i; exp[j]+=term[j]; }
        }
        assert(f.exp().coef==exp && SPS(exp).log().coef==b);
        a[0]=q+1;
        SPS g(a);
        assert(slow(a,g.inv().coef)==one && (g/g).coef==one);
        assert(((g+f)-f).coef==a);
        V p=one,polynomial(10),composed(N);
        for (auto& x:polynomial) x=rng();
        for (int k=0;k<10;++k) {
            assert(g.pow(k).coef==p);
            for (int i=0;i<N;++i) composed[i]+=p[i]*polynomial[k];
            p=slow(p,a);
        }
        assert(g.compose(polynomial).coef==composed);
        assert(f.pow(0).coef==one && f.pow(n+1).coef==V(N));
        assert(f.pow(2).coef==slow(b,b));
    }
    for (int run=0;run<500;++run) {
        int n=rng()%130,m=rng()%120;
        V a(n);
        for (auto& v:a) v=rng();
        M x=run%5 ? rng() : 0, r=run%7<2 ? run%7 : rng();
        auto b=multipoint_geometric(a,m,x,r);
        for (int i=0;i<m;++i) {
            M y=0;
            for (int j=n-1;j>=0;--j) y=y*x+a[j];
            assert(y==b[i]);
            x*=r;
        }
    }
    for (int run=0;run<150;++run) {
        int n=1+rng()%8;
        Matrix a(n);
        for (int i=0;i<n;++i) for (int j=0;j<n;++j) if (rng()%3) a[i][j]=rng()%100;
        vector<int> d(n,top_value());
        d[0]=bottom_value();
        auto start=d;
        for (int k=0;k<10;++k) {
            assert((a.pow(k)*start)==d);
            vector<int> nxt(n,top_value());
            for (int i=0;i<n;++i) for (int j=0;j<n;++j) nxt[i]=min(nxt[i],max(a[i][j],d[j]));
            d=nxt;
        }
        assert((a+a)[0]==a[0]);
    }
    cout<<"algebra OK\n";
}
