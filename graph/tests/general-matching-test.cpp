// general-matching.cpp のテスト。
//   g++ -std=c++17 -O2 tests/general-matching-test.cpp && ./a.out
// 小さいグラフは bitmask DP による厳密解、大きいグラフは乱数 Tutte 行列の階数
// (= 2 * 最大マッチングの大きさ、乱数を変えて 2 回) と比較する。
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include "../general-matching.cpp"
using namespace std;
using Edges = vector<pair<int, int>>;

static mt19937_64 rng(20261113);
static int checks = 0;

#define CHECK(cond, msg)                                                         \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "FAILED %s:%d %s : %s\n", __FILE__, __LINE__, #cond, \
                    string(msg).c_str());                                       \
            exit(1);                                                             \
        }                                                                        \
    } while (0)

// 返り値が edges の辺からなるマッチングであることを確かめ、大きさを返す。
int validate(int n, const Edges& edges, const string& name) {
    auto idx = general_matching_indices(n, edges);
    auto pairs = general_matching(n, edges);
    auto mate = general_matching_mate(n, edges);
    CHECK(idx.size() == pairs.size(), name);
    vector<int> used(n, 0);
    for (size_t k = 0; k < idx.size(); ++k) {
        int i = idx[k];
        CHECK(0 <= i && i < (int)edges.size(), name);
        CHECK(k == 0 || idx[k - 1] < i, name + " indices not increasing");
        CHECK(pairs[k] == edges[i], name + " pair differs from edges[index]");
        auto [u, v] = edges[i];
        CHECK(u != v, name + " self loop");
        CHECK(!used[u] && !used[v], name + " vertex used twice");
        used[u] = used[v] = 1;
        CHECK(mate[u] == v && mate[v] == u, name + " mate inconsistent");
    }
    int matched = 0;
    for (int v = 0; v < n; ++v) {
        if (mate[v] == -1) { CHECK(!used[v], name); continue; }
        CHECK(0 <= mate[v] && mate[v] < n && mate[mate[v]] == v, name);
        ++matched;
    }
    CHECK(matched == 2 * (int)idx.size(), name);
    ++checks;
    return (int)idx.size();
}

// 頂点数 n <= 20 程度の厳密解。最小の頂点を使わないか、隣接頂点と組にする。
int brute(int n, const Edges& edges) {
    vector<int> adj(n, 0);
    for (auto [u, v] : edges)
        if (u != v) adj[u] |= 1 << v, adj[v] |= 1 << u;
    vector<int> memo(1 << n, -1);
    function<int(int)> f = [&](int mask) -> int {
        if (mask == 0) return 0;
        int& r = memo[mask];
        if (r >= 0) return r;
        int i = __builtin_ctz(mask), rest = mask & ~(1 << i);
        r = f(rest);
        for (int c = adj[i] & rest; c; c &= c - 1) r = max(r, 1 + f(rest & ~(c & -c)));
        return r;
    };
    return f((1 << n) - 1);
}

// 乱数を入れた Tutte 行列の mod p での階数 / 2。誤る確率は n/p 以下。
int tutte_rank(int n, const Edges& edges, uint64_t seed) {
    const uint64_t p = 998244353;
    mt19937_64 r(seed);
    vector<vector<uint64_t>> a(n, vector<uint64_t>(n, 0));
    for (auto [u, v] : edges) {
        if (u == v) continue;
        uint64_t x = r() % (p - 1) + 1;
        a[u][v] = (a[u][v] + x) % p;
        a[v][u] = (a[v][u] + p - x) % p;
    }
    auto power = [&](uint64_t b, uint64_t e) {
        uint64_t s = 1;
        for (b %= p; e; e >>= 1, b = b * b % p)
            if (e & 1) s = s * b % p;
        return s;
    };
    int rank = 0;
    for (int col = 0; col < n && rank < n; ++col) {
        int piv = -1;
        for (int i = rank; i < n; ++i)
            if (a[i][col]) { piv = i; break; }
        if (piv < 0) continue;
        swap(a[piv], a[rank]);
        uint64_t inv = power(a[rank][col], p - 2);
        for (int i = rank + 1; i < n; ++i) {
            if (!a[i][col]) continue;
            uint64_t m = a[i][col] * inv % p;
            for (int j = col; j < n; ++j) a[i][j] = (a[i][j] + (p - m) * a[rank][j]) % p;
        }
        ++rank;
    }
    return rank / 2;
}

Edges random_graph(int n, double prob) {
    Edges e;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (uniform_real_distribution<double>(0, 1)(rng) < prob) e.push_back({i, j});
    shuffle(e.begin(), e.end(), rng);
    for (auto& [u, v] : e)
        if (rng() & 1) swap(u, v);
    return e;
}

// 頂点番号を付け替え、辺の順番と向きも入れ替える。
Edges relabel(int n, Edges e) {
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end(), rng);
    for (auto& [u, v] : e) {
        u = perm[u], v = perm[v];
        if (rng() & 1) swap(u, v);
    }
    shuffle(e.begin(), e.end(), rng);
    return e;
}

// 花の中に花がある構造: 奇閉路の頂点をさらに奇閉路に置き換え、ところどころに尾を付ける。
Edges nested_blossoms(int depth, int& n) {
    n = 1;
    Edges e;
    vector<int> cur = {0};
    for (int d = 0; d < depth; ++d) {
        vector<int> next;
        for (int v : cur) {
            int len = 3 + 2 * (int)(rng() % 2);
            vector<int> cyc = {v};
            for (int k = 1; k < len; ++k) cyc.push_back(n++);
            for (int k = 0; k < len; ++k) e.push_back({cyc[k], cyc[(k + 1) % len]});
            for (int k = 1; k < len; ++k) next.push_back(cyc[k]);
        }
        cur = next;
    }
    int extra = n;
    for (int k = 0; k < extra / 3; ++k) {
        int v = rng() % n;
        e.push_back({v, n++});
    }
    return e;
}

void expect(int n, const Edges& e, int want, const string& name) {
    int got = validate(n, e, name);
    CHECK(got == want, name + ": got " + to_string(got) + ", want " + to_string(want));
}

int main() {
    // 既知の値
    expect(0, {}, 0, "empty");
    expect(1, {}, 0, "single vertex");
    expect(3, {{0, 0}, {1, 1}}, 0, "self loops only");
    expect(2, {{0, 1}, {1, 0}, {0, 1}, {0, 0}}, 1, "multi edges");
    expect(5, {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}}, 2, "usage example");
    for (int k = 1; k <= 30; ++k) {
        int n = 2 * k + 1;
        Edges cyc;
        for (int i = 0; i < n; ++i) cyc.push_back({i, (i + 1) % n});
        expect(n, cyc, k, "odd cycle");
        // 奇閉路の各頂点に尾を付けると完全マッチングがある
        Edges tail = cyc;
        for (int i = 0; i < n; ++i) tail.push_back({i, n + i});
        expect(2 * n, relabel(2 * n, tail), n, "odd cycle with tails");
        // 2 つの奇閉路を 1 本の辺で結ぶ
        Edges two;
        for (int i = 0; i < n; ++i) two.push_back({i, (i + 1) % n}), two.push_back({n + i, n + (i + 1) % n});
        two.push_back({0, n});
        expect(2 * n, relabel(2 * n, two), n, "two odd cycles");
    }
    for (int n = 0; n <= 40; ++n) {
        Edges kn;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) kn.push_back({i, j});
        expect(n, relabel(n, kn), n / 2, "complete graph");
        Edges star;
        for (int i = 1; i < n; ++i) star.push_back({0, i});
        expect(n, relabel(n, star), n >= 2 ? 1 : 0, "star");
        Edges path;
        for (int i = 0; i + 1 < n; ++i) path.push_back({i, i + 1});
        expect(n, relabel(n, path), n / 2, "path");
    }
    {
        Edges petersen;
        for (int i = 0; i < 5; ++i) {
            petersen.push_back({i, (i + 1) % 5});
            petersen.push_back({i, i + 5});
            petersen.push_back({5 + i, 5 + (i + 2) % 5});
        }
        for (int t = 0; t < 50; ++t) expect(10, relabel(10, petersen), 5, "petersen");
    }

    // 小さいランダムグラフと bitmask DP の比較 (自己ループ・多重辺を含む)
    for (int iter = 0; iter < 30000; ++iter) {
        int n = rng() % 15;
        double prob = uniform_real_distribution<double>(0.05, 0.8)(rng);
        Edges e = random_graph(n, prob);
        if (n > 0 && rng() % 4 == 0) {
            int extra = rng() % 6;
            for (int k = 0; k < extra; ++k) {
                if (rng() % 2 && !e.empty()) e.push_back(e[rng() % e.size()]);
                else { int v = rng() % n; e.push_back({v, v}); }
            }
            shuffle(e.begin(), e.end(), rng);
        }
        expect(n, e, brute(n, e), "random small n=" + to_string(n));
    }
    // 疎で花ができやすいもの (平均次数 2〜3、n <= 20)
    for (int iter = 0; iter < 3000; ++iter) {
        int n = 16 + rng() % 5;
        Edges e = random_graph(n, (2.0 + rng() % 2) / n);
        expect(n, e, brute(n, e), "random sparse n=" + to_string(n));
    }
    // 入れ子の花
    for (int iter = 0; iter < 300; ++iter) {
        int n;
        Edges e = relabel(0, {});
        e = nested_blossoms(1 + rng() % 3, n);
        e = relabel(n, e);
        if (n <= 20) expect(n, e, brute(n, e), "nested blossoms (brute)");
        else expect(n, e, tutte_rank(n, e, rng()), "nested blossoms (tutte)");
    }

    // 大きいグラフと Tutte 行列の比較
    vector<pair<int, double>> large = {{60, 0.03}, {100, 0.02}, {150, 0.012}, {200, 0.01},
                                       {300, 0.006}, {300, 0.5}, {499, 0.004}, {500, 0.003},
                                       {500, 0.01}, {500, 0.2}, {500, 1.0}};
    for (int rep = 0; rep < 3; ++rep) {
        for (auto [n, prob] : large) {
            Edges e = random_graph(n, prob);
            int a = tutte_rank(n, e, rng()), b = tutte_rank(n, e, rng());
            CHECK(a == b, "tutte rank disagrees");
            expect(n, e, a, "random large n=" + to_string(n));
        }
    }
    {
        int n;
        Edges e = nested_blossoms(5, n);
        e = relabel(n, e);
        expect(n, e, tutte_rank(n, e, rng()), "deep nested blossoms n=" + to_string(n));
    }

    // 時間の目安: Library Checker の最大ケース (N = 500, 完全グラフ) とその類
    auto timed = [&](const string& name, int n, const Edges& e) {
        auto t0 = chrono::steady_clock::now();
        auto res = general_matching_indices(n, e);
        double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        printf("  %-40s n=%d m=%zu |M|=%zu %.3f s\n", name.c_str(), n, e.size(), res.size(), sec);
    };
    {
        Edges kn;
        for (int i = 0; i < 500; ++i)
            for (int j = i + 1; j < 500; ++j) kn.push_back({i, j});
        timed("complete graph K500", 500, kn);
        timed("complete graph K499 (relabeled)", 499, relabel(499, random_graph(499, 1.0)));
        timed("random p=0.01", 500, random_graph(500, 0.01));
        // 貪欲がほとんど役に立たない: 奇閉路の鎖
        Edges chain;
        int n = 0;
        for (int b = 0; b < 166; ++b) {
            int s = n;
            chain.push_back({s, s + 1}), chain.push_back({s + 1, s + 2}), chain.push_back({s + 2, s});
            if (b) chain.push_back({s - 1, s});
            n += 3;
        }
        timed("chain of triangles", n, chain);
        timed("chain of triangles (relabeled)", n, relabel(n, chain));
        // 自由頂点が多く残り、探索の多くが失敗する: 100 頂点の完全グラフに 400 頂点を全部つなぐ
        Edges hub;
        for (int i = 0; i < 100; ++i) {
            for (int j = i + 1; j < 100; ++j) hub.push_back({i, j});
            for (int j = 100; j < 500; ++j) hub.push_back({i, j});
        }
        expect(500, relabel(500, hub), 100, "hub K100 + K100,400");
        timed("hub K100 + K100,400", 500, hub);
        timed("hub K100 + K100,400 (relabeled)", 500, relabel(500, hub));
        // 同じく、奇閉路が多数ある疎な部分と密な部分の混在
        Edges mixed = random_graph(500, 0.004);
        for (int i = 0; i < 60; ++i)
            for (int j = 60; j < 500; j += 3) mixed.push_back({i, j});
        timed("sparse + hub mixed", 500, relabel(500, mixed));
    }
    printf("All general matching tests passed (%d checks).\n", checks);
}
