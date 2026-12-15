// g++ -std=c++17 -O2 tests/eulerian-trail-test.cpp && ./a.out
#include <cassert>
#include <cstdio>
#include <random>
#include "../eulerian-trail.cpp"
using namespace std;
using Edges = vector<pair<int, int>>;

// 小さいグラフの厳密解．ends[S] は辺集合 S をちょうど 1 回ずつ使って
// 到達できる終点の集合．始点は自由に選び，最後の辺を全て試す．
bool brute(int n, const Edges& edges, bool directed) {
    int m = (int)edges.size();
    vector<int> ends(1 << m);
    ends[0] = (1 << n) - 1;
    for (int s = 1; s < (1 << m); ++s) {
        for (int i = 0; i < m; ++i) {
            if (!(s & (1 << i))) continue;
            auto [u, v] = edges[i];
            int prev = ends[s ^ (1 << i)];
            if (prev & (1 << u)) ends[s] |= 1 << v;
            if (!directed && (prev & (1 << v))) ends[s] |= 1 << u;
        }
    }
    return ends.back() != 0;
}

int checks = 0;
void check(int n, const Edges& edges, bool directed, bool exists) {
    ++checks;
    vector<int> ids = {-1};  // 前回の結果が残らないことも確認
    auto path = eulerian_trail(n, edges, directed, &ids);
    assert(path == eulerian_trail(n, edges, directed));
    assert(!path.empty() == exists);
    if (!exists) {
        assert(ids.empty());
        return;
    }
    assert(path.size() == edges.size() + 1 && ids.size() == edges.size());
    if (edges.empty()) assert(path[0] == 0);
    vector<char> seen(edges.size());
    for (int i = 0; i < (int)ids.size(); ++i) {
        int id = ids[i];
        assert(0 <= id && id < (int)edges.size() && !seen[id]);
        seen[id] = true;
        auto [u, v] = edges[id];
        if (!directed && path[i] == v) swap(u, v);
        assert(path[i] == u && path[i + 1] == v);
    }
}

// 順序対 (u, v) の多重集合を列挙．無向辺の両端の与え方も網羅する．
void enumerate(int n, Edges& edges, int first) {
    for (bool directed : {false, true}) check(n, edges, directed, brute(n, edges, directed));
    if (edges.size() == 6) return;
    for (int i = first; i < n * n; ++i) {
        edges.emplace_back(i / n, i % n);
        enumerate(n, edges, i);
        edges.pop_back();
    }
}

int main() {
    Edges edges;
    for (int n = 0; n <= 4; ++n) enumerate(n, edges, 0);
    printf("exhaustive: %d checks OK\n", checks);

    mt19937 rng(20261215);
    for (int t = 0; t < 10000; ++t) {
        int n = 1 + rng() % 8, m = rng() % 11;
        edges.clear();
        for (int i = 0; i < m; ++i) edges.emplace_back(rng() % n, rng() % n);
        for (bool directed : {false, true}) check(n, edges, directed, brute(n, edges, directed));
    }

    // 長い路と，同じ頂点を何度も通る閉路．辺のある成分を分けた場合も調べる．
    edges.clear();
    for (int i = 1; i <= 200000; ++i) edges.emplace_back(i, i + 1);
    shuffle(edges.begin(), edges.end(), rng);
    for (bool directed : {false, true}) check(200002, edges, directed, true);
    edges.assign(200000, {1, 1});
    for (bool directed : {false, true}) check(3, edges, directed, true);
    edges.back() = {2, 2};
    for (bool directed : {false, true}) check(3, edges, directed, false);
    printf("total: %d checks OK\n", checks);
}
