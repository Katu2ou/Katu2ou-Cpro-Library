// https://judge.yosupo.jp/problem/min_cost_b_flow
#include "../mincostflow-negative.cpp"
#include <iostream>

void print(__int128_t x) {
    if (x < 0) {
        std::cout << '-';
        x = -x;
    }
    if (x >= 10) print(x / 10);
    std::cout << int(x % 10);
}

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<long long> b(n);
    for (auto& x : b) std::cin >> x;
    LowerBoundMinCostFlow<long long, __int128_t> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long l, r, c;
        std::cin >> u >> v >> l >> r >> c;
        g.add_edge(u, v, l, r, c);
    }
    auto cost = g.circulation(b);
    if (!cost) {
        std::cout << "infeasible\n";
        return 0;
    }
    print(*cost);
    std::cout << '\n';
    for (auto p : g.potential()) std::cout << (long long)p << '\n';
    for (auto e : g.edges()) std::cout << e.flow << '\n';
}
