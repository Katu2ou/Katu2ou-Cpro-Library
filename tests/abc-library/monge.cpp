#include "../../convex/monotone-minima.cpp"
#include "../../convex/smawk.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
using namespace std;
int main() {
    mt19937 rng(614867);
    for (int run=0;run<3000;++run) {
        int n=rng()%65,m=rng()%65;
        vector<vector<int>> a(n,vector<int>(m));
        vector<int> expected(n,-1);
        for (int i=0;i<n;++i) for (int j=0;j<m;++j) {
            // 隣り合う 2×2 の Monge 不等式を保つように要素を作る．
            if (i && j) a[i][j]=a[i-1][j]+a[i][j-1]-a[i-1][j-1]-int(rng()%3);
            else a[i][j]=rng()%17;
            if (run%10==0) a[i][j]=42;
            if (j==0 || a[i][j]<a[i][expected[i]]) expected[i]=j;
        }
        auto cost=[&](int i,int j){ return a.at(i).at(j); };
        auto neg=[&](int i,int j){ return -a[i][j]; };
        assert(monotone_minima(n,m,cost)==expected);
        assert(smawk(n,m,cost)==expected);
        assert(monotone_minima(n,m,neg,greater<>())==expected);
        assert(smawk(n,m,neg,greater<>())==expected);
        if (!m) continue;
        for (int& col:expected) col=rng()%m;
        sort(expected.begin(),expected.end());
        for (int i=0;i<n;++i) {
            for (int& x:a[i]) x=rng()%50;
            a[i][expected[i]]=-1;
        }
        assert(monotone_minima(n,m,cost)==expected);
    }
    cout<<"monge OK\n";
}
