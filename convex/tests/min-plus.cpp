// Library Checker の Min Plus Convolution（Convex and Arbitrary，Convex and Convex）
#include "../min-plus-convolution.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n), b(m);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;
    auto c = min_plus_convolution<long long>(a, b);
    for (int i = 0; i < int(c.size()); ++i)
        std::cout << c[i] << (i + 1 == int(c.size()) ? '\n' : ' ');
}
