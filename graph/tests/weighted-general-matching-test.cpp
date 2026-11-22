// weighted-general-matching.cpp のテスト。
//   g++ -std=c++17 -O2 tests/weighted-general-matching-test.cpp && ./a.out
// 比較相手:
//   - n <= 16: bitmask DP による厳密解 (最大重み、本数優先の最大重み、最小重み完全マッチング)
//   - 二部グラフ (片側 <= 250): ハンガリアン法による最大重み割当て
//   - 全辺が同じ重み: 重みなしの最大マッチング (general-matching.cpp) の本数
#include <algorithm>
#include <chrono>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
#include "../general-matching.cpp"
#include "../weighted-general-matching.cpp"
using namespace std;
using ll = long long;
using WEdges = vector<tuple<int, int, ll>>;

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

ll rand_in(ll lo, ll hi) { return lo + ll(rng() % uint64_t(hi - lo + 1)); }

// マッチングであることを確かめ、(本数, 重みの和) を返す。
pair<int, ll> validate(int n, const WEdges& edges, bool card, const string& name) {
    auto idx = weighted_general_matching_indices(n, edges, card);
    auto [weight, list] = weighted_general_matching(n, edges, card);
    CHECK(idx.size() == list.size(), name);
    vector<int> used(n, 0);
    ll sum = 0;
    for (size_t k = 0; k < idx.size(); ++k) {
        int i = idx[k];
        CHECK(0 <= i && i < (int)edges.size(), name);
        CHECK(k == 0 || idx[k - 1] < i, name + " indices not increasing");
        CHECK(list[k] == edges[i], name + " edge differs from edges[index]");
        auto [u, v, w] = edges[i];
        CHECK(u != v, name + " self loop");
        CHECK(!used[u] && !used[v], name + " vertex used twice");
        used[u] = used[v] = 1;
        if (!card) CHECK(w > 0, name + " non-positive edge used");
        sum += w;
    }
    CHECK(sum == weight, name + " weight sum");
    ++checks;
    return {(int)idx.size(), sum};
}

// 厳密解。card なら (本数, 重み) の辞書順最大、そうでなければ重み最大 (正の辺のみ)。
pair<int, ll> brute(int n, const WEdges& edges, bool card) {
    const ll NONE = LLONG_MIN / 4;
    vector<vector<ll>> w(n, vector<ll>(n, NONE));
    for (auto [u, v, x] : edges)
        if (u != v) w[u][v] = w[v][u] = max(w[u][v], x);
    vector<pair<int, ll>> f(1 << n, {0, 0});
    for (int mask = 1; mask < (1 << n); ++mask) {
        int i = __builtin_ctz(mask), rest = mask & ~(1 << i);
        pair<int, ll> best = f[rest];
        for (int j = i + 1; j < n; ++j) {
            if (!(rest >> j & 1) || w[i][j] == NONE) continue;
            if (!card && w[i][j] <= 0) continue;
            auto sub = f[rest & ~(1 << j)];
            pair<int, ll> cand = {sub.first + 1, sub.second + w[i][j]};
            if (card ? cand > best : cand.second > best.second) best = cand;
        }
        f[mask] = best;
    }
    return f[(1 << n) - 1];
}

// 二部グラフの最大重み割当て (ハンガリアン法、O(n^3))。cost は左 i, 右 j の重み (辺なしは 0)。
ll hungarian_max(const vector<vector<ll>>& weight) {
    int n = (int)weight.size();
    const ll INF = LLONG_MAX / 4;
    vector<ll> u(n + 1, 0), v(n + 1, 0);
    vector<int> p(n + 1, 0), way(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<ll> minv(n + 1, INF);
        vector<char> used(n + 1, 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = 0;
            ll delta = INF;
            for (int j = 1; j <= n; ++j) {
                if (used[j]) continue;
                ll cur = -weight[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) minv[j] = cur, way[j] = j0;
                if (minv[j] < delta) delta = minv[j], j1 = j;
            }
            for (int j = 0; j <= n; ++j) {
                if (used[j]) u[p[j]] += delta, v[j] -= delta;
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    ll total = 0;
    for (int j = 1; j <= n; ++j) total += weight[p[j] - 1][j - 1];
    return total;
}

WEdges random_graph(int n, double prob, ll lo, ll hi) {
    WEdges e;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (uniform_real_distribution<double>(0, 1)(rng) < prob) {
                if (rng() & 1) e.push_back({i, j, rand_in(lo, hi)});
                else e.push_back({j, i, rand_in(lo, hi)});
            }
    shuffle(e.begin(), e.end(), rng);
    return e;
}

WEdges relabel(int n, WEdges e) {
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end(), rng);
    for (auto& [u, v, w] : e) {
        u = perm[u], v = perm[v];
        if (rng() & 1) swap(u, v);
    }
    shuffle(e.begin(), e.end(), rng);
    return e;
}

void expect(int n, const WEdges& e, bool card, pair<int, ll> want, const string& name) {
    auto got = validate(n, e, card, name);
    if (card) CHECK(got == want, name + ": got (" + to_string(got.first) + "," + to_string(got.second) +
                                     "), want (" + to_string(want.first) + "," + to_string(want.second) + ")");
    else CHECK(got.second == want.second,
               name + ": got " + to_string(got.second) + ", want " + to_string(want.second));
}

void compare_brute(int n, const WEdges& e, const string& name) {
    expect(n, e, false, brute(n, e, false), name + " [max weight]");
    expect(n, e, true, brute(n, e, true), name + " [max cardinality]");
}

int main() {
    // 既知の値
    expect(0, {}, false, {0, 0}, "empty");
    expect(1, {}, true, {0, 0}, "single vertex");
    expect(2, {{0, 0, 5}, {1, 1, 7}}, false, {0, 0}, "self loops only");
    expect(4, {{0, 1, 5}, {1, 2, 4}, {2, 3, 5}, {0, 3, 1}}, false, {2, 10}, "usage example");
    expect(4, {{0, 1, 5}, {1, 2, 4}, {2, 3, 5}, {0, 3, 1}}, true, {2, 10}, "usage example card");
    // 本数を優先すると重みが下がる例: 道 0-1-2-3 で中央が重い
    expect(4, {{0, 1, 1}, {1, 2, 10}, {2, 3, 1}}, false, {1, 10}, "heavy middle");
    expect(4, {{0, 1, 1}, {1, 2, 10}, {2, 3, 1}}, true, {2, 2}, "heavy middle card");
    // 負の重みと多重辺
    expect(3, {{0, 1, -5}, {1, 2, -1}}, false, {0, 0}, "negative only");
    expect(3, {{0, 1, -5}, {1, 2, -1}}, true, {1, -1}, "negative card");
    {
        WEdges multi = {{0, 1, 3}, {1, 0, 9}, {0, 1, 9}, {0, 1, -2}};
        auto idx = weighted_general_matching_indices(2, multi);
        CHECK(idx == vector<int>({1}), "multi edge: heaviest with smallest index");
        idx = weighted_general_matching_indices(2, multi, true);
        CHECK(idx == vector<int>({1}), "multi edge card");
    }
    // 三角形 + 尾: 花の中の辺と外の辺の取り合い
    expect(4, {{0, 1, 6}, {1, 2, 6}, {2, 0, 6}, {2, 3, 1}}, false, {2, 7}, "triangle tail");
    // 最小重み完全マッチング (符号反転)
    {
        WEdges e = {{0, 1, 4}, {2, 3, 4}, {0, 2, 1}, {1, 3, 1}, {0, 3, 3}, {1, 2, 3}};
        for (auto& t : e) get<2>(t) = -get<2>(t);
        auto [w, list] = weighted_general_matching(4, e, true);
        CHECK(list.size() == 2 && -w == 2, "min weight perfect");
    }

    // 小さいランダムグラフ: 重みの範囲を変える (狭いと同点・花が多い)
    vector<pair<ll, ll>> ranges = {{1, 1}, {1, 2}, {1, 3}, {1, 10}, {1, 1000000}, {-5, 5},
                                   {-1000000, 1000000}, {0, 2}, {1, 1000000000000LL}};
    for (int iter = 0; iter < 15000; ++iter) {
        int n = rng() % 17;
        auto [lo, hi] = ranges[rng() % ranges.size()];
        double prob = uniform_real_distribution<double>(0.05, 1.0)(rng);
        WEdges e = random_graph(n, prob, lo, hi);
        if (n > 0 && rng() % 4 == 0) {
            int extra = rng() % 6;
            for (int k = 0; k < extra; ++k) {
                if (rng() % 2 && !e.empty()) {
                    auto t = e[rng() % e.size()];
                    get<2>(t) = rand_in(lo, hi);
                    e.push_back(t);
                } else {
                    int v = rng() % n;
                    e.push_back({v, v, rand_in(lo, hi)});
                }
            }
            shuffle(e.begin(), e.end(), rng);
        }
        compare_brute(n, e, "random small n=" + to_string(n));
    }
    // 奇閉路が多い疎なグラフ (n = 14..16)
    for (int iter = 0; iter < 3000; ++iter) {
        int n = 14 + rng() % 3;
        WEdges e = random_graph(n, (2.0 + rng() % 3) / n, 1, 1 + rng() % 6);
        compare_brute(n, e, "random sparse n=" + to_string(n));
    }
    // 奇閉路を連ねた構造に重みを付ける
    for (int iter = 0; iter < 3000; ++iter) {
        int n = 0;
        WEdges e;
        while (n < 13) {
            int len = 3 + 2 * (rng() % 2);
            int s = n;
            for (int k = 0; k < len; ++k) e.push_back({s + k, s + (k + 1) % len, rand_in(1, 5)});
            if (s) e.push_back({(int)(rng() % s), s + (int)(rng() % len), rand_in(1, 5)});
            n += len;
        }
        e = relabel(n, e);
        compare_brute(n, e, "odd cycle chain");
    }

    // 二部グラフとハンガリアン法の比較
    for (int iter = 0; iter < 60; ++iter) {
        int a = 1 + rng() % (iter < 50 ? 60 : 250);
        int b = 1 + rng() % (iter < 50 ? 60 : 250);
        double prob = uniform_real_distribution<double>(0.02, 1.0)(rng);
        ll hi = iter % 3 == 0 ? 3 : 1000000;
        int sz = max(a, b);
        vector<vector<ll>> w(sz, vector<ll>(sz, 0));
        WEdges e;
        for (int i = 0; i < a; ++i)
            for (int j = 0; j < b; ++j)
                if (uniform_real_distribution<double>(0, 1)(rng) < prob) {
                    ll x = rand_in(1, hi);
                    w[i][j] = x;
                    e.push_back({i, a + j, x});
                }
        e = relabel(a + b, e);
        expect(a + b, e, false, {0, hungarian_max(w)}, "bipartite a=" + to_string(a) + " b=" + to_string(b));
    }

    // 全辺が同じ重み: 重みなしの最大マッチングと本数が一致する
    for (int iter = 0; iter < 60; ++iter) {
        int n = 1 + rng() % 300;
        double prob = iter % 2 ? 3.0 / n : uniform_real_distribution<double>(0.01, 0.5)(rng);
        WEdges e = random_graph(n, prob, 7, 7);
        vector<pair<int, int>> plain;
        for (auto [u, v, w] : e) plain.push_back({u, v});
        int want = (int)general_matching(n, plain).size();
        auto got = validate(n, e, false, "equal weights");
        CHECK(got.first == want && got.second == 7LL * want, "equal weights vs unweighted");
        got = validate(n, e, true, "equal weights card");
        CHECK(got.first == want, "equal weights card vs unweighted");
    }

    // 時間の目安
    auto timed = [&](const string& name, int n, const WEdges& e, bool card) {
        auto t0 = chrono::steady_clock::now();
        auto [w, list] = weighted_general_matching(n, e, card);
        double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        printf("  %-44s n=%d m=%zu |M|=%zu W=%lld %.3f s\n", name.c_str(), n, e.size(), list.size(), w, sec);
    };
    timed("complete, w in [1, 1e6]", 500, random_graph(500, 1.0, 1, 1000000), false);
    timed("complete, w in [1, 1e6], max cardinality", 500, random_graph(500, 1.0, 1, 1000000), true);
    timed("complete, w in [1, 3]", 500, random_graph(500, 1.0, 1, 3), false);
    timed("complete, all w = 1", 500, random_graph(500, 1.0, 1, 1), false);
    timed("p = 0.01, w in [1, 1e6]", 500, random_graph(500, 0.01, 1, 1000000), false);
    timed("p = 0.1, w in [1, 10]", 500, random_graph(500, 0.1, 1, 10), false);
    {
        // 重みが i + j に比例: 貪欲に取ると大きく外れ、双対の更新が多い
        WEdges e;
        for (int i = 0; i < 500; ++i)
            for (int j = i + 1; j < 500; ++j) e.push_back({i, j, (ll)(i + 1) * (j + 1)});
        timed("complete, w = (i+1)(j+1)", 500, e, false);
    }
    printf("All weighted general matching tests passed (%d checks).\n", checks);
}
