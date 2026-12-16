#pragma once
#include "../flow-decomposition.cpp"
#include <cassert>
#include <set>

// 各成分の連続性・単純性を確認し，元の辺ごとの符号付き流量を復元する．
template <class Graph>
void check_decomposition(Graph& g, int s, int t, long long expected) {
    auto before = g.edges();
    auto [paths, cycles] = decompose_flow(g, s, t);
    assert(paths.size() + cycles.size() <= before.size() + 1);
    std::vector<long long> restored(before.size());
    long long total = 0;
    auto check = [&](const auto& parts, bool path) {
        for (const auto& [amount, ids] : parts) {
            assert(amount > 0 && !ids.empty());
            int start = -1, last = -1;
            std::set<int> visited;
            for (int id : ids) {
                int i = id < 0 ? -id - 1 : id;
                auto e = before.at(i);
                assert(id < 0 ? e.flow < 0 : e.flow > 0);
                if (id < 0) std::swap(e.from, e.to);
                if (start < 0) start = e.from;
                else assert(last == e.from);
                assert(visited.insert(e.from).second);
                last = e.to;
                restored[i] += id < 0 ? -amount : amount;
            }
            if (path) {
                assert(start == s && last == t && !visited.count(t));
                total += amount;
            } else {
                assert(last == start);
            }
        }
    };
    check(paths, true);
    check(cycles, false);
    assert(total == expected);
    const auto& after = g.edges();
    for (int i = 0; i < int(before.size()); ++i)
        assert(before[i].flow == restored[i] && after[i].flow == before[i].flow);
}
