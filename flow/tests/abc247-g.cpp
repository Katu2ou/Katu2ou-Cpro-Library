// https://atcoder.jp/contests/abc247/tasks/abc247_g
#include "../mincostflow-negative.cpp"
#include <iostream>

int main() {
    int n;
    std::cin >> n;
    constexpr int s = 300, t = 301;
    LowerBoundMinCostFlow<int, long long> g(t + 1);
    for (int i = 0; i < 150; ++i) {
        g.add_edge(s, i, 1, 0);
        g.add_edge(i + 150, t, 1, 0);
    }
    while (n--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        g.add_edge(a - 1, b - 1 + 150, 1, -c);
    }
    auto curve = g.slope(s, t);
    int k = curve.back().first;
    std::cout << k << '\n';
    for (int i = 1; i <= k; ++i)
        std::cout << -g.cost_at_flow(curve, i).value() << '\n';
}
