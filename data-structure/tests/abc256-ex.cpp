// https://atcoder.jp/contests/abc256/tasks/abc256_h
#include "../segment-tree-beats-div.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    RangeDivSum st(a);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        --l;
        if (t == 3) {
            std::cout << (long long)st.sum(l,r) << '\n';
        } else {
            long long x;
            std::cin >> x;
            if (t == 1) st.divide(l,r,x);
            if (t == 2) st.assign(l,r,x);
        }
    }
}
