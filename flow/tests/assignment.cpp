// https://judge.yosupo.jp/problem/assignment
#include "../mincostflow-negative.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    int s = 2 * n, t = s + 1;
    LowerBoundMinCostFlow<int, long long> g(t + 1);
    std::vector<long long> row(n);
    for (int i = 0; i < n; ++i) {
        for (auto& x : row) std::cin >> x;
        // 行ごとに必ず 1 回払う分を s -> i にまとめ，負辺を高々 n 本に抑える．
        long long low = *std::min_element(row.begin(), row.end());
        g.add_edge(s, i, 1, low);
        g.add_edge(n + i, t, 1, 0);
        for (int j = 0; j < n; ++j) g.add_edge(i, n + j, 1, row[j] - low);
    }
    auto curve = g.slope(s, t);
    std::cout << g.cost_at_flow(curve, n).value() << '\n';
    for (auto e : g.edges()) {
        if (e.from < n && e.flow) std::cout << e.to - n << (e.from + 1 == n ? '\n' : ' ');
    }
}
