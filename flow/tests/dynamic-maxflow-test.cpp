// g++ -std=c++17 -O2 -I ~/ac-library tests/dynamic-maxflow-test.cpp -o /tmp/dynamic-test && /tmp/dynamic-test
#include "../dynamic-maxflow.cpp"
#include "check-decomposition.hpp"
#include <atcoder/mincostflow>
#include <climits>
#include <iostream>
#include <random>
using namespace std;

struct Arc {
    int u, v, cap;
};

// すべての s-t カットを列挙する．更新前のフローにも ACL の実装にも依存しない．
int brute(int n, int s, int t, const vector<Arc>& es) {
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (!(mask >> s & 1) || (mask >> t & 1)) continue;
        int cut = 0;
        for (auto [u, v, cap] : es)
            if ((mask >> u & 1) && !(mask >> v & 1)) cut += cap;
        best = min(best, cut);
    }
    return best;
}

void check(DynamicMaxFlow<int>& g, int n, int s, int t, const vector<Arc>& es, int step) {
    int ans = brute(n, s, t, es);
    // flow を明示せず，各種問い合わせから更新する場合も確認．
    if (step % 4 == 1) g.min_cut();
    if (step % 4 == 2) g.edges();
    if (step % 4 == 3) g.get_edge(0);
    assert(g.flow() == ans && g.flow() == ans);
    auto cut = g.min_cut();
    assert(cut[s] && !cut[t]);
    auto actual = g.edges();
    assert(actual.size() == es.size());
    int crossing = 0;
    vector<int> b(n);
    for (int i = 0; i < int(es.size()); ++i) {
        auto [u, v, cap] = es[i];
        auto e = g.get_edge(i);
        assert(e.from == u && e.to == v && e.cap == cap);
        assert(0 <= e.flow && e.flow <= cap && e.flow == actual[i].flow);
        if (cut[u] && !cut[v]) crossing += cap;
        b[u] += e.flow;
        b[v] -= e.flow;
    }
    assert(crossing == ans);
    b[s] -= ans;
    b[t] += ans;
    for (int x : b) assert(x == 0);
    check_decomposition(g, s, t, ans);
}

int main() {
    // 使用中の辺を削除．迂回できる部分と総流量が減少する部分が混在する．
    DynamicMaxFlow<> g(4, 0, 3);
    int id = g.add_edge(0, 1, 10);
    g.add_edge(1, 3, 10);
    assert(g.flow() == 10);
    g.add_edge(0, 2, 6);
    g.add_edge(2, 1, 6);
    g.remove_edge(id);
    assert(g.flow() == 6);
    g.change_capacity(id, 10);
    assert(g.flow() == 10);
    g.change_capacity(id, 4);
    assert(g.flow() == 10 && g.get_edge(id).flow == 4);
    g.remove_edge(1);
    g.remove_edge(1);
    assert(g.flow() == 0);

    DynamicMaxFlow<> big(2, 0, 1);
    int e = big.add_edge(0, 1, LLONG_MAX);
    assert(big.flow() == LLONG_MAX);
    big.change_capacity(e, 1000000000000LL);
    check_decomposition(big, 0, 1, 1000000000000LL);
    big.remove_edge(e);
    assert(big.flow() == 0);

    mt19937 rng(20261216);
    auto rnd = [&](int n) { return int(rng() % n); };
    for (int trial = 0; trial < 500; ++trial) {
        int n = 2 + rnd(6), s = rnd(n), t = (s + 1 + rnd(n - 1)) % n;
        DynamicMaxFlow<int> graph(n, s, t);
        vector<Arc> es;
        for (int step = 0; step < 100; ++step) {
            int op = rnd(5);
            if (es.empty() || op < 2) {
                int u = rnd(n), v = rnd(n), cap = rnd(11);
                int index = graph.add_edge(u, v, cap);
                assert(index == int(es.size()));
                es.push_back({u, v, cap});
            } else {
                int index = rnd(int(es.size()));
                if (op == 2) {
                    graph.remove_edge(index);
                    es[index].cap = 0;
                } else {
                    es[index].cap = rnd(11);
                    graph.change_capacity(index, es[index].cap);
                }
            }
            check(graph, n, s, t, es, step);
        }
    }
    cout << "dynamic: 50000 updates OK\n";

    // ACL の辺番号をそのまま使えること，閉路や自己ループが失われないことを確認．
    atcoder::mf_graph<int> mf(6);
    auto put = [&](int u, int v, int f) {
        int i = mf.add_edge(u, v, f);
        mf.change_edge(i, f, f);
    };
    put(0, 1, 5); put(0, 1, 4); put(1, 2, 9); put(2, 3, 9);
    put(2, 1, 3); put(1, 2, 3); put(4, 5, 2); put(5, 4, 2); put(4, 4, 8);
    check_decomposition(mf, 0, 3, 9);
    bool rejected = false;
    try {
        decompose_flow(mf, 0, 2);
    } catch (const invalid_argument&) {
        rejected = true;
    }
    assert(rejected);
    atcoder::mcf_graph<int, long long> mcf(3);
    mcf.add_edge(0, 1, 5, 4);
    mcf.add_edge(1, 2, 3, 1);
    mcf.flow(0, 2);
    check_decomposition(mcf, 0, 2, 3);

    // 長い道の分解で再帰の深さに依存しないことを確認．
    const int len = 200000;
    atcoder::mf_graph<int> path(len + 1);
    for (int i = 0; i < len; ++i) {
        path.add_edge(i, i + 1, 1);
        path.change_edge(i, 1, 1);
    }
    check_decomposition(path, 0, len, 1);
    cout << "decomposition: ACL, cycles, long path OK\n";
}
