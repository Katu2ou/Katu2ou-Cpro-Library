#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../min-plus-convolution.cpp"
#include "../larsch.cpp"
#include <algorithm>
#include <climits>
#include <iostream>
#include <random>

using namespace std;
using ll = long long;
using Wide = __int128;
mt19937 rng(232017);

int randint(int lo, int hi) {
    return uniform_int_distribution<int>(lo, hi)(rng);
}

// 出力の添字ごとに候補を全探索する．中間値は 128 bit．
template <class S, class T>
void check_conv(const vector<T>& a, const vector<T>& b) {
    const auto c = min_plus_convolution<S>(a, b);
    const int n = int(a.size()), m = int(b.size());
    if (!n || !m) {
        assert(c.empty());
        return;
    }
    assert(int(c.size()) == n + m - 1);
    for (int k = 0; k < int(c.size()); ++k) {
        Wide best = numeric_limits<Wide>::max();
        for (int i = max(0, k - m + 1); i <= min(k, n - 1); ++i)
            best = min(best, Wide(a[i]) + b[k-i]);
        assert(Wide(c[k]) == best);
    }
}

vector<int> sequence(int n, int mode) {
    vector<int> v;
    while (int(v.size()) < n) {
        int len = mode == 0 ? 1 : (mode == 1 ? n : randint(1, 65));
        int x = randint(-10000, 10000), slope = randint(-100, 0);
        while (len-- > 0 && int(v.size()) < n) {
            v.push_back(x);
            x += slope;
            slope += randint(0, 3);
        }
    }
    return v;
}

void convolutions() {
    vector<vector<int>> all{{}};
    for (int n = 1, count = 3; n <= 5; ++n, count *= 3) {
        for (int mask = 0; mask < count; ++mask) {
            vector<int> a(n);
            int t = mask;
            for (int& x : a) x = t % 3 - 1, t /= 3;
            all.push_back(a);
        }
    }
    for (auto& a : all) for (auto& b : all) check_conv<int>(a, b);
    for (int t = 0; t < 5000; ++t) {
        auto a = sequence(randint(0, 160), t % 3);
        auto b = sequence(randint(0, 160), t / 3 % 3);
        check_conv<ll>(a, b);
    }
    const vector<int> x{4, -1, 3, 0}, y{2, 7, -2};
    assert(min_plus_convolution(x, y) == vector<int>({6, 1, 2, -3, 1, -2}));
    check_conv<ll>(vector<int>{INT_MIN, INT_MAX}, vector<int>{INT_MAX, INT_MIN});
    vector<ll> a(65, LLONG_MIN), b(89, LLONG_MAX);
    a.front() = a.back() = LLONG_MAX;
    for (int i = 0; i < int(b.size()); i += 3) b[i] = LLONG_MIN;
    check_conv<Wide>(a, b);
    check_conv<Wide>(b, a);
    check_conv<ll>(vector<ll>(73, 0), b);
    vector<Wide> extreme(128, numeric_limits<Wide>::min());
    extreme.front() = extreme.back() = numeric_limits<Wide>::max();
    check_conv<Wide>(extreme, vector<Wide>(65, 0));
    check_conv<unsigned long long>(vector<unsigned>(33, UINT_MAX), vector<unsigned>(55, UINT_MAX));
    cout << "min-plus: " << all.size() * all.size()
         << " exhaustive, 5000 random, boundary cases OK\n";
}

using Matrix = vector<vector<int>>;

void check_rows(const Matrix& a) {
    int n = int(a.size()), done = 0, calls = 0;
    Larsch solver(n, [&](int i, int j) {
        assert(0 <= j && j <= i && i < n && j <= done);
        ++calls;
        return a[i][j];
    });
    for (; done < n; ++done) {
        const auto& row = a[done];
        int expected = int(min_element(row.begin(), row.begin() + done + 1) - row.begin());
        assert(solver.get_argmin() == expected);
    }
    assert(calls <= 16 * n);
}

bool totally_monotone(const Matrix& a) {
    for (int r = 0; r < int(a.size()); ++r)
        for (int s = r+1; s < int(a.size()); ++s)
            for (int j = 1; j <= r; ++j)
                for (int k = 0; k < j; ++k)
                    if (a[r][j] < a[r][k] && a[s][j] >= a[s][k]) return false;
    return true;
}

void row_minima() {
    int count = 0;
    for (int n = 0; n <= 5; ++n) {
        Matrix a(n, vector<int>(n));
        for (int mask = 0; mask < (1 << (n*(n+1)/2)); ++mask) {
            int bit = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j <= i; ++j)
                    a[i][j] = (mask >> bit++) & 1;
            if (totally_monotone(a)) {
                ++count;
                check_rows(a);
            }
        }
    }
    cout << "LARSCH: " << count << " totally monotone binary triangles OK\n";
}

void dynamic_programming() {
    for (int t = 0; t < 10000; ++t) {
        int n = randint(0, 85);
        Matrix a(n, vector<int>(n));
        // 行ごとの差分を列に関して広義単調減少にする．
        for (int i = 0; i < n; ++i) {
            int d = randint(-40, 50);
            for (int j = 0; j < n; ++j) {
                d -= randint(0, 2);
                a[i][j] = i ? a[i-1][j] + d : randint(-1000, 1000);
            }
        }
        check_rows(a);
        const ll initial = 1LL << 45;
        auto [dp, prev] = larsch_dp(n+1, [&](int j, int i) {
            assert(0 <= j && j < i && i <= n);
            return a[i-1][j];
        }, initial);
        vector<ll> dist(n+1, initial);
        assert(dp[0] == initial && prev[0] == -1);
        for (int i = 1; i <= n; ++i) {
            int best = 0;
            dist[i] = dist[0] + a[i-1][0];
            for (int j = 1; j < i; ++j) {
                ll v = dist[j] + a[i-1][j];
                if (v < dist[i]) dist[i] = v, best = j;
            }
            assert(prev[i] == best && dp[i] == dist[i]);
        }
    }
    auto empty = larsch_dp(0, [](int, int) { return 0; });
    assert(empty.first.empty() && empty.second.empty());
    const int n = 1000000;
    ll calls = 0;
    auto [dp, prev] = larsch_dp(n, [&](int j, int i) {
        ++calls;
        return 1LL * (i - j) * (i - j);
    }, 0);
    static_assert(is_same_v<decltype(dp), vector<ll>>);
    for (int i = 0; i < n; ++i) assert(dp[i] == i && prev[i] == i - 1);
    assert(calls < 17LL * n);
    cout << "LARSCH: 10000 random matrices and DPs, n=" << n
         << " (" << calls << " cost calls) OK\n";
}

int main() {
    convolutions();
    row_minima();
    dynamic_programming();
}
