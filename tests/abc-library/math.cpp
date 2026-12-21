#include "../../math/floor-sum-monoid.cpp"
#include "../../math/stern-brocot-tree.cpp"
#include "../../math/min-25-sieve.cpp"
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
using namespace std;
using I=long long;
using S=SternBrocotTree;
using U=unsigned long long;

string encode(I a,I b) {
    string path;
    while (a!=b) {
        if (a>b) { a-=b; path+='R'; }
        else { b-=a; path+='L'; }
    }
    return path;
}
string expand(const S& t) {
    string s;
    for (auto [c,len]:t.path) s.append(len,c);
    return s;
}

int main() {
    mt19937 rng(516310);
    for (int q=0;q<6000;++q) {
        I a=1+rng()%100,b=1+rng()%100,c=1+rng()%100,d=1+rng()%100;
        S t(a,b),u(c,d);
        auto path=encode(a,b),other=encode(c,d);
        auto value=make_pair(a/gcd(a,b),b/gcd(a,b));
        assert(expand(t)==path && t.depth()==I(path.size()) && t.value()==value);
        assert(S(t.path).value()==value);
        auto [l,r]=t.range();
        assert(l.second*r.first-l.first*r.second==1);
        assert(l.first+r.first==value.first && l.second+r.second==value.second);
        int p=1+rng()%12,limit=1+rng()%12;
        auto [lower,upper]=t.bounds(p,limit);
        auto le=[](S::Fraction x,S::Fraction y) { return x.first*y.second<=x.second*y.first; };
        assert(le(lower,value) && le(value,upper));
        assert(lower.first<=p && upper.first<=p && lower.second<=limit && upper.second<=limit);
        for (int i=1;i<=p;++i) for (int j=1;j<=limit;++j) {
            if (le({i,j},value)) assert(le({i,j},lower));
            if (le(value,{i,j})) assert(le(upper,{i,j}));
        }
        int j=0;
        while (j<int(min(path.size(),other.size())) && path[j]==other[j]) ++j;
        assert(expand(t.lca(u))==path.substr(0,j));
        assert(t.dist(u)==I(path.size()+other.size())-2*j);
        assert(!t.ancestor(-1) && !t.ancestor(t.depth()+1));
        for (int k=0;k<=t.depth();++k) {
            auto z=t.ancestor(k).value();
            assert(encode(z.first,z.second)==path.substr(0,k));
        }
    }
    auto cat=[](const string& a,const string& b){return a+b;};
    for (int q=0;q<12000;++q) {
        int n=rng()%40,m=1+rng()%60,a=rng()%100,b=rng()%100;
        string path;
        int y=0;
        for (int i=0;i<n;++i) {
            while (y<(a*i+b)/m) { ++y; path+='U'; }
            path+='R';
        }
        auto got=floor_sum_monoid<string>(n,m,a,b,"R","U",cat,"");
        assert(got==path);
    }
    struct Node { U right,up,sum; };
    auto product=[](Node x,Node y) {
        return Node{x.right+y.right,x.up+y.up,x.sum+y.sum+x.up*y.right};
    };
    auto z=floor_sum_monoid<Node>(ULLONG_MAX,ULLONG_MAX,ULLONG_MAX,0,
                                    {1,0,0},{0,1,0},product,{});
    assert(z.right==ULLONG_MAX && z.up==ULLONG_MAX-1);
    assert(z.sum==ULLONG_MAX*((ULLONG_MAX-1)/2));
    vector<I> cnt(30001),tot(30001),sums(30001);
    for (int x=1;x<=30000;++x) {
        I v=1;
        int a=x;
        for (int p=2;p*p<=a;++p) if (a%p==0) {
            int e=0;
            while (a%p==0) { a/=p; ++e; }
            v*=p-2*e;
        }
        if (a>1) v*=a-2;
        cnt[x]=cnt[x-1]+(a==x && x>1);
        tot[x]=tot[x-1]+(a==x && x>1 ? x : 0);
        sums[x]=sums[x-1]+v;
    }
    for (int q=0;q<1000;++q) {
        int n=q<400 ? q : int(rng()%30001);
        Min25Sieve s(n);
        auto prime=s.prime_sums<I>([](I x){return x;});
        auto sum=s.prime_sums<I>([](I x){return x*(x+1)/2;});
        for (int j=0;j<int(s.xs.size());++j) {
            auto x=s.xs[j];
            assert(s.index(x)==j && prime[j]==cnt[x] && sum[j]==tot[x]);
            sum[j]-=2*prime[j];
        }
        assert(s.sum(sum,[](I p,int e){return p-2*e;})==sums[n]);
    }
    cout<<"math OK\n";
}
