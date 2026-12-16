// g++ -std=c++17 -O2 -I ~/ac-library tests/flow-test.cpp -o /tmp/flow-test && /tmp/flow-test
#include "../lower-bound-maxflow.cpp"
#include "../mincostflow-negative.cpp"
#include "check-decomposition.hpp"
#include <climits>
#include <iostream>
#include <map>
#include <random>
using namespace std;

struct Edge {
    int u, v, l, r, c;
};
using Graph = vector<Edge>;
using Balance = vector<int>;
using Answers = map<Balance, long long>;

// 独立な愚直解．各辺に流す整数を全列挙し，需給ベクトルごとの最小費用を記録する．
Answers brute(int n, const Graph& es) {
    Answers best;
    Balance b(n);
    auto dfs = [&](auto&& self, int i, long long cost) -> void {
        if (i == int(es.size())) {
            auto it = best.emplace(b, cost).first;
            it->second = min(it->second, cost);
            return;
        }
        auto [u, v, l, r, c] = es[i];
        for (int x = l; x <= r; ++x) {
            b[u] += x;
            b[v] -= x;
            self(self, i + 1, cost + x * c);
            b[u] -= x;
            b[v] += x;
        }
    };
    dfs(dfs, 0, 0);
    return best;
}

template <class Flow>
void check_edges(const Flow& g, const Graph& es, const Balance& b) {
    Balance actual(b.size());
    assert(g.edges().size() == es.size());
    for (int i = 0; i < int(es.size()); ++i) {
        auto e = g.get_edge(i);
        auto [u, v, l, r, c] = es[i];
        assert(e.from == u && e.to == v && e.lower == l && e.upper == r);
        assert(e.flow == g.edges()[i].flow && l <= e.flow && e.flow <= r);
        actual[u] += e.flow;
        actual[v] -= e.flow;
    }
    assert(actual == b);
}

void check_cost(const LowerBoundMinCostFlow<int>& g, const Graph& es, const Balance& b, long long cost) {
    check_edges(g, es, b);
    auto p = g.potential();
    long long total = 0;
    for (int i = 0; i < int(es.size()); ++i) {
        auto e = g.get_edge(i);
        assert(e.cost == es[i].c);
        total += e.flow * e.cost;
        auto w = e.cost + p[e.from] - p[e.to];
        if (e.flow < e.upper) assert(w >= 0);
        if (e.flow > e.lower) assert(w <= 0);
    }
    assert(total == cost);
}

int checks = 0;
void check(int n, const Graph& es, int s, int t) {
    ++checks;
    LowerBoundMaxFlow<int> mf(n);
    LowerBoundMinCostFlow<int> mcf(n);
    for (int i = 0; i < int(es.size()); ++i) {
        auto [u, v, l, r, c] = es[i];
        int a = mf.add_edge(u, v, l, r);
        int b = mcf.add_edge(u, v, l, r, c);
        assert(a == i && b == i);
    }
    auto best = brute(n, es);
    auto balance = [&](int f) {
        Balance b(n);
        b[s] = f;
        b[t] = -f;
        return b;
    };
    auto expected = [&](const Balance& b) -> optional<long long> {
        auto it = best.find(b);
        if (it == best.end()) return nullopt;
        return it->second;
    };
    for (const auto& b : {Balance(n), best.begin()->first, best.rbegin()->first}) {
        auto cost = expected(b);
        assert(mf.circulation(b) == cost.has_value());
        assert(mcf.circulation(b) == cost);
        if (cost) {
            check_edges(mf, es, b);
            check_cost(mcf, es, b, *cost);
        }
    }
    // 同一のオブジェクトで流量上限や固定流量を変えて解き直す．
    map<int, long long> costs;
    for (const auto& [b, c] : best)
        if (b[s] >= 0 && b == balance(b[s])) costs[b[s]] = c;
    for (int limit : {INT_MAX, 0, 1, 3}) {
        // 折れ線の端点と傾きの変わる点を愚直解から直接作る．
        LowerBoundMinCostFlow<int>::Curve curve;
        for (auto [f, c] : costs) {
            if (f > limit) break;
            if (!curve.empty()) assert(curve.back().first + 1 == f);
            if (curve.size() >= 2) {
                auto [x, y] = curve[curve.size() - 2];
                auto [u, v] = curve.back();
                if (v - y == (u - x) * (c - v)) curve.pop_back();
            }
            curve.emplace_back(f, c);
        }
        auto points = mcf.slope(s, t, limit);
        assert(points == curve);
        auto range = mf.flow_range(s, t, limit);
        assert(range.has_value() == !points.empty());
        int f = points.empty() ? -1 : points.back().first;
        if (range) {
            assert(range->first == points.front().first && range->second == f);
            check_edges(mf, es, balance(f));
            check_cost(mcf, es, balance(f), costs.at(f));
            check_decomposition(mf, s, t, f);
            check_decomposition(mcf, s, t, f);
        }
        for (int k = -1; k <= f + 1; ++k) {
            optional<long long> ans;
            if (k <= limit && costs.count(k)) ans = costs.at(k);
            assert(mcf.cost_at_flow(points, k) == ans);
        }
        auto low = mf.min_flow(s, t, limit);
        assert(low.has_value() == range.has_value());
        if (low) {
            assert(*low == range->first);
            check_edges(mf, es, balance(*low));
        }
        auto x = limit == INT_MAX ? mf.flow(s, t) : mf.flow(s, t, limit);
        assert(x == mf.max_flow(s, t, limit));
        auto y = limit == INT_MAX ? mcf.flow(s, t) : mcf.flow(s, t, limit);
        assert(x.has_value() == (f >= 0) && y.has_value() == (f >= 0));
        if (f >= 0) {
            auto b = balance(f);
            assert(*x == f && y->first == f && y->second == best.at(b));
            check_edges(mf, es, b);
            check_cost(mcf, es, b, y->second);
        }
        if (limit == INT_MAX) continue;
        auto cost = mcf.flow_exact(s, t, limit);
        assert(cost == expected(balance(limit)));
        assert(mf.flow_exact(s, t, limit) == cost.has_value());
        if (cost) check_edges(mf, es, balance(limit));
        if (cost) check_cost(mcf, es, balance(limit), *cost);
    }
}

// 3 頂点，0～3 辺．端点，下限 0/1，上限 1，費用 -1/0/1 の多重集合を全列挙．
void enumerate(Graph& es, int first) {
    check(3, es, 0, 2);
    if (es.size() == 3) return;
    for (int i = first; i < 54; ++i) {
        es.push_back({i / 18, i / 6 % 3, i / 3 % 2, 1, i % 3 - 1});
        enumerate(es, i);
        es.pop_back();
    }
}

int main() {
    Graph es;
    enumerate(es, 0);
    cout << "exhaustive: " << checks << " graphs OK\n";
    mt19937 rng(20261216);
    auto rnd = [&](int n) { return int(rng() % n); };
    for (int k = 0; k < 10000; ++k) {
        int n = 2 + rnd(5), m = rnd(8), s = rnd(n), t = (s + 1 + rnd(n - 1)) % n;
        es.clear();
        for (int i = 0; i < m; ++i) {
            int l = rnd(4) - (k % 2 ? 2 : 0);
            es.push_back({rnd(n), rnd(n), l, l + rnd(4), rnd(17) - 8});
        }
        check(n, es, s, t);
    }
    cout << "random: 10000 graphs OK\n";

    // 幅が 2 のべき乗をまたぐ辺を含め，複数段階での流量の復元も調べる．
    for (int k = 0; k < 1000; ++k) {
        es.clear();
        for (int i = 0; i < 4; ++i) {
            int l = -rnd(6);
            es.push_back({rnd(3), rnd(3), l, l + rnd(17), rnd(101) - 50});
        }
        check(3, es, 0, 2);
    }
    cout << "multi-scale: 1000 graphs OK\n";

    // 流量 0 のときでも，s-t と無関係な負閉路と自己ループは最適化する．
    LowerBoundMinCostFlow<> g(4);
    g.add_edge(2, 3, 9, -7);
    g.add_edge(3, 2, 6, 2);
    g.add_edge(1, 1, 3, -5);
    assert(g.flow_exact(0, 1, 0) == -45);
    assert(!g.flow_exact(0, 1, 1));
    assert(g.circulation() == -45);
    auto points = g.slope(0, 1);
    assert(points.size() == 1 && points[0] == make_pair(0LL, -45LL));
    check_decomposition(g, 0, 1, 0);
    assert(!g.circulation({1, 0, 0, 0}));

    // 費用 -1 と実行不可能を区別し，辺を追加した後も再計算できる．
    g.add_edge(0, 1, 1, 2, 44);
    assert(g.flow_exact(0, 1, 1) == -1);
    assert(!g.flow(0, 1, 0));
    assert(g.flow(0, 1).value() == make_pair(2LL, 43LL));
    assert(LowerBoundMaxFlow<>(0).circulation());
    assert(LowerBoundMinCostFlow<>(0).circulation() == 0);

    // 64 bit を超える総費用，符号を反転すると long long に収まらない単価．
    LowerBoundMinCostFlow<long long, __int128_t> large(2);
    large.add_edge(0, 1, 1000000000000LL, LLONG_MIN);
    large.add_edge(1, 0, 999999999999LL, 1);
    assert(large.circulation() == (__int128_t(LLONG_MIN) + 1) * 999999999999LL);
    assert(large.get_edge(0).flow == 999999999999LL);
    // 長い区間を列挙せず，負の傾きと -1 の傾きの変化点を保つ．
    LowerBoundMinCostFlow<> wide(2);
    wide.add_edge(0, 1, 1, 1000000000000LL, -3);
    wide.add_edge(0, 1, 5, -1);
    wide.add_edge(0, 1, 3, -1);
    auto lines = wide.slope(0, 1);
    assert(lines.size() == 3 && lines.back() == make_pair(1000000000008LL, -3000000000008LL));
    assert(wide.cost_at_flow(lines, 987654321) == -2962962963LL);
    check_decomposition(wide, 0, 1, 1000000000008LL);
    LowerBoundMinCostFlow<> extreme(2);
    extreme.add_edge(0, 1, 1, LLONG_MIN);
    extreme.add_edge(0, 1, 1, LLONG_MAX);
    auto ends = extreme.slope(0, 1);
    assert(ends.size() == 3 && ends[1].second == LLONG_MIN && ends[2].second == -1);
    cout << "edge cases OK\n";
}
