// https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum
#include "../segment-tree-beats-square-sum.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    RangeChminChmaxSquareSum st(a);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 3) {
            std::cout << (long long)st.sum(l,r) << '\n';
        } else {
            long long x;
            std::cin >> x;
            if (t == 0) st.chmin(l,r,x);
            if (t == 1) st.chmax(l,r,x);
            if (t == 2) st.add(l,r,x);
        }
    }
}
