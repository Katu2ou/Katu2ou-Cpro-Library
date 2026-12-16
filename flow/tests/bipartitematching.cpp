// https://judge.yosupo.jp/problem/bipartitematching
#include "../dynamic-maxflow.cpp"
#include "../flow-decomposition.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int l, r, m;
    std::cin >> l >> r >> m;
    int s = l + r, t = s + 1;
    DynamicMaxFlow<int> g(t + 1, s, t);
    for (int i = 0; i < l; ++i) g.add_edge(s, i, 1);
    for (int i = 0; i < r; ++i) g.add_edge(l + i, t, 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g.add_edge(u, l + v, 1);
    }
    // 使用中の辺を一度削除し，最大化してから元の容量に戻す．
    int initial = g.flow();
    for (int i = l + r; i < l + r + m; ++i) {
        if (g.get_edge(i).flow == 0) continue;
        g.remove_edge(i);
        int reduced = g.flow();
        assert(initial - 1 <= reduced && reduced <= initial);
        g.change_capacity(i, 1);
        break;
    }
    auto [paths, cycles] = decompose_flow(g, s, t);
    assert(cycles.empty() && int(paths.size()) == initial);
    std::cout << paths.size() << '\n';
    for (const auto& [amount, ids] : paths) {
        assert(amount == 1 && ids.size() == 3);
        auto e = g.get_edge(ids[1]);
        std::cout << e.from << ' ' << e.to - l << '\n';
    }
}
