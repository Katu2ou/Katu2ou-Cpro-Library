// https://judge.yosupo.jp/problem/bipartitematching
#include "../transversal-matroid.cpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int l,r,n;
    std::cin>>l>>r>>n;
    std::vector<std::pair<int,int>> es(n);
    for (auto& [x,y] : es) std::cin>>x>>y;
    TransversalMatroid m(l,r,es);
    std::cout<<m.maximum_matching()<<'\n';
    for (int i=0;i<l;++i) if (m.matching()[i]>=0)
        std::cout<<i<<" "<<m.matching()[i]<<'\n';
}
