// https://atcoder.jp/contests/abc289/tasks/abc289_g
#include "../monotone-cht.cpp"
#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<long long> b(n);
    for (auto& x : b) std::cin >> x;
    std::sort(b.rbegin(), b.rend());
    MonotoneCHT<long long, false> cht;
    for (int k = 1; k <= n; ++k) cht.add_line(k, k*b[k-1], k);
    for (int i = 0; i < m; ++i) {
        long long x;
        std::cin >> x;
        std::cout << cht.get_any(x) << (i+1 == m ? '\n' : ' ');
    }
}
