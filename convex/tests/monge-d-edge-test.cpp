#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../monge-d-edge-shortest-path.cpp"
#include <climits>
#include <iostream>
#include <random>

using namespace std;
using Wide = __int128;
using Matrix = vector<vector<long long>>;

long long checks = 0;

// O(n^3) の辺数別 DP．Monge 性は利用しない．
template <class Cost>
void check_all(int n, Cost cost) {
    auto w = [&](int i, int j) {
        assert(0 <= i && i < j && j < n);
        return cost(i, j);
    };
    vector<vector<Wide>> dp(n, vector<Wide>(n));
    for (int j = 1; j < n; ++j) dp[1][j] = w(0, j);
    for (int d = 2; d < n; ++d) {
        for (int j = d; j < n; ++j) {
            dp[d][j] = dp[d-1][d-1] + w(d-1, j);
            for (int i = d; i < j; ++i)
                dp[d][j] = min(dp[d][j], dp[d-1][i] + w(i, j));
        }
    }
    for (int d = n == 1 ? 0 : 1; d < n; ++d) {
        auto [dist, path] = monge_d_edge_shortest_path(n, d, w);
        assert(dist == dp[d][n-1]);
        assert(monge_d_edge_shortest_distance(n, d, w) == dist);
        assert(int(path.size()) == d + 1 && path.front() == 0 && path.back() == n-1);
        Wide sum = 0;
        for (int i = 0; i < d; ++i) sum += w(path[i], path[i+1]);
        assert(sum == dist);
        ++checks;
    }
}

bool monge(const Matrix& c) {
    const int n = int(c.size());
    for (int a = 0; a < n; ++a) for (int b = a+1; b < n; ++b)
        for (int i = b+1; i < n; ++i) for (int j = i+1; j < n; ++j)
            if (c[a][i] + c[b][j] > c[a][j] + c[b][i]) return false;
    return true;
}

void exhaustive() {
    int accepted = 0;
    for (int n = 1; n <= 6; ++n) {
        // n <= 5 は {-1,0,1}，n = 6 は {-1,1} の上三角行列を全列挙．
        const int base = n <= 5 ? 3 : 2;
        int total = 1;
        for (int i = 0; i < n*(n-1)/2; ++i) total *= base;
        Matrix c(n, vector<long long>(n));
        for (int mask = 0; mask < total; ++mask) {
            int v = mask;
            for (int i = 0; i < n; ++i) for (int j = i+1; j < n; ++j) {
                c[i][j] = (v % base) * (base == 3 ? 1 : 2) - 1;
                v /= base;
            }
            if (!monge(c)) continue;
            check_all(n, [&](int i, int j) { return c[i][j]; });
            ++accepted;
        }
    }
    cout << "Exhaustive: " << accepted << " Monge matrices, " << checks << " queries OK\n";
}

void random_cases() {
    mt19937 rng(20261218);
    const auto before = checks;
    for (int trial = 0; trial < 5000; ++trial) {
        const int n = 4 + int(rng() % 18);
        Matrix c(n, vector<long long>(n));
        const int range = trial % 2 ? 3 : 10001;
        auto sample = [&]() { return int(rng() % range) - range / 2; };
        for (int gap = 1; gap < n; ++gap) {
            for (int i = 0; i + gap < n; ++i) {
                const int j = i + gap;
                if (gap <= 2) {
                    c[i][j] = sample();
                } else {
                    // 隣接する 2 行 2 列の Monge 不等式の余裕を非負に選ぶ．
                    const int slack = trial % 3 == 0 ? 0 : int(rng() % range);
                    c[i][j] = c[i][j-1] + c[i+1][j] - c[i+1][j-1] + slack;
                }
            }
        }
        assert(monge(c));
        check_all(n, [&](int i, int j) { return c[i][j]; });
    }
    cout << "Random: 5000 Monge matrices, " << checks-before << " queries OK\n";
}

void special_cases() {
    const auto before = checks;
    // 最適辺数の飛び越し．全経路同額の場合と，途中の複数区間だけが同率の場合．
    check_all(36, [](int, int) { return 0; });
    check_all(36, [](int i, int j) { return (j-i)*3-7; });
    const vector<int> x{0,8,9,10,18,19,20,28};
    check_all(int(x.size()), [&](int i, int j) { return (x[j]-x[i])*(x[j]-x[i]); });
    // 経路和・利得・ペナルティの探索幅が long long を超える重み．
    check_all(12, [](int i, int) { return i%2 ? LLONG_MIN : LLONG_MAX; });
    check_all(12, [](int, int j) { return j%2 ? 0ULL : ULLONG_MAX; });
    check_all(12, [](int, int) { return LLONG_MIN; });
    check_all(12, [](int, int) { return LLONG_MAX; });
    check_all(12, [](int i, int j) { return Wide(j-i)*(j-i)*(Wide(1) << 85); });
    cout << "Ties / wide integers: " << checks-before << " queries OK\n";
}

void large_cases() {
    const int n = 200001, d = 731;
    long long calls = 0;
    auto square = [&](int i, int j) {
        assert(0 <= i && i < j && j < n);
        ++calls;
        return 1LL * (j-i) * (j-i);
    };
    auto [dist, path] = monge_d_edge_shortest_path(n, d, square);
    const long long len = (n-1)/d, rem = (n-1)%d;
    assert(dist == (d-rem)*len*len + rem*(len+1)*(len+1));
    assert(path.size() == d+1 && path.front() == 0 && path.back() == n-1);
    for (int i = 1; i <= d; ++i) {
        const int gap = path[i] - path[i-1];
        assert(gap == len || gap == len+1);
    }
    auto [zero, p] = monge_d_edge_shortest_path(n, n/2, [](int, int) { return 0; });
    assert(zero == 0 && int(p.size()) == n/2+1 && p.front() == 0 && p.back() == n-1);
    for (int i = 1; i < int(p.size()); ++i) assert(p[i-1] < p[i]);
    cout << "Large: n=" << n << " square (" << calls << " cost evaluations), zero OK\n";
}

int main() {
    exhaustive();
    random_cases();
    special_cases();
    large_cases();
    cout << "Monge d-edge shortest path: " << checks << " oracle comparisons OK\n";
}
