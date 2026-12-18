// https://judge.yosupo.jp/problem/assignment
// 行・列をそれぞれ容量 1 の分割マトロイドにする．汎用交差ソルバーの正当性の検査用．
#include "../matroid-intersection.cpp"
#include "../partition-matroid.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin>>n;
    int m=n*n;
    std::vector<int> row(m),col(m),cap(n,1),w(m),ans(n,-1);
    for (int e=0;e<m;++e) {
        row[e]=e/n;
        col[e]=e%n;
        std::cin>>w[e];
    }
    auto z=matroid_intersection_solve(PartitionMatroid(m,n,cap,row),PartitionMatroid(m,n,cap,col),w);
    assert(z.max_size==n);
    for (int e=0;e<m;++e) if (z.selected[e]) ans[row[e]]=col[e];
    std::cout<<static_cast<long long>(*z.slope[n])<<'\n';
    for (int i=0;i<n;++i) std::cout<<ans[i]<<(i+1<n?' ':'\n');
}
