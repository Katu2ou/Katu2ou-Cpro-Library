#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../slope-trick.cpp"
#include "../min-plus-convolution.cpp"
#include <array>
#include <climits>
#include <iostream>
#include <numeric>

using namespace std;
using ll = long long;
using Wide = __int128;
using ST = SlopeTrick<ll>;
mt19937 engine(217127);
int rnd(int lo, int hi) { return uniform_int_distribution<int>(lo, hi)(engine); }

// 1 関数では折れ点は [-5,5] から最大 7 回，1 回につき高々 2 だけ動く．
// 畳み込み後も全折れ点は [-38,38] に収まるので端での等号は無限遠まで続く．
template <class F>
void check(const ST& f, int bound, F expected) {
    ll best = LLONG_MAX;
    int l = 0, r = 0;
    for (int i = -bound; i <= bound; ++i) {
        ll v = expected(i);
        assert(f.eval(i) == v);
        if (best > v) l = r = i, best = v;
        else if (best == v) r = i;
    }
    auto [lo, hi] = f.argmin();
    assert(f.get_min() == best);
    assert(lo == (l == -bound ? nullopt : optional<ll>(l)));
    assert(hi == (r == bound ? nullopt : optional<ll>(r)));
    for (ll hint : {-100LL, 0LL, 100LL}) {
        ll x = f.minimizer(hint);
        assert(f(x) == best);
        assert(x == clamp(hint, lo.value_or(LLONG_MIN), hi.value_or(LLONG_MAX)));
    }
}

struct Stage {
    int type, a, b, pos, wl, wr, constant;
    ll cost(ll x) const {
        return constant + wl*max(0LL, pos-x) + wr*max(0LL, x-pos);
    }
    bool allowed(ll y, ll x) const {
        if (type == 0) return y <= x;
        if (type == 1) return y >= x;
        return a <= x-y && x-y <= b;
    }
};

struct BruteDP {
    static constexpr int B = 24;
    ST f;
    vector<Stage> ops;
    vector<ST::Step> steps;
    array<ll, 2*B+1> dp{};

    ll at(int x) const {
        if (x < -B) return dp[0] + (-B-x) * (dp[0]-dp[1]);
        if (x > B) return dp[2*B] + (x-B) * (dp[2*B]-dp[2*B-1]);
        return dp[x+B];
    }
    void advance() {
        Stage s{rnd(0,3), rnd(-2,2), rnd(-2,2), rnd(-5,5),
                rnd(0,5), rnd(0,5), rnd(-8,8)};
        if (s.a > s.b) swap(s.a, s.b);
        if (s.type == 3) s.b = s.a;
        ops.push_back(s);
        if (s.type == 0) steps.push_back(f.clear_right());
        if (s.type == 1) steps.push_back(f.clear_left());
        if (s.type == 2) steps.push_back(f.shift(s.a, s.b));
        if (s.type == 3) steps.push_back(f.shift(s.a));
        f.add_all(s.constant);
        if (s.wl == s.wr) f.add_abs(s.pos, s.wl);
        else {
            f.add_a_minus_x(s.pos, s.wl);
            f.add_x_minus_a(s.pos, s.wr);
        }
        auto next = dp;
        for (int x = -B; x <= B; ++x) {
            ll v = LLONG_MAX;
            for (int y = -B-2; y <= B+2; ++y)
                if (s.allowed(y, x)) v = min(v, at(y));
            next[x+B] = v + s.cost(x);
            ll y = steps.back().previous(x);
            assert(s.allowed(y,x) && at(int(y)) == v);
        }
        dp = next;
        check(f, B, [&](int x) { return at(x); });
    }
    void path(optional<ll> end) const {
        auto xs = f.restore(steps, end);
        assert(xs.size() == steps.size()+1);
        assert(xs.back() == end.value_or(f.minimizer()));
        ll cost = 0;
        for (size_t i = 0; i < ops.size(); ++i) {
            assert(ops[i].allowed(xs[i], xs[i+1]));
            cost += ops[i].cost(xs[i+1]);
        }
        assert(cost == at(int(xs.back())));
        if (!end) assert(cost == f.get_min());
    }
    BruteDP() {
        for (int i = rnd(0,7); i > 0; --i) advance();
        path(nullopt);
        path(rnd(-B,B));
    }
};

void random_tests() {
    for (int t = 0; t < 3000; ++t) {
        BruteDP a, b;
        ST sum = a.f;
        if (t%2) sum.merge(b.f);
        else sum.merge(ST(b.f));
        check(sum, 42, [&](int x) { return a.at(x) + b.at(x); });
        ST h = min_plus_convolution(a.f, b.f);
        check(h, 42, [&](int x) {
            ll v = LLONG_MAX;
            for (int y = -64; y <= 64; ++y) v = min(v, a.at(y) + b.at(x-y));
            auto [y, z] = a.f.optimal_split(b.f, x);
            assert(y + z == x && a.at(int(y)) + b.at(int(z)) == v);
            if (x == 3) a.path(y), b.path(z);
            return v;
        });
        assert(h.get_min() == a.f.get_min() + b.f.get_min());
        ST other;
        other = h;
        other.shift(1);
        other.add_abs(1, 7);
        for (int x = -39; x <= 39; ++x) assert(other(x) == h(x-1) + 7*abs(x-1));
        check(a.f, 24, [&](int x) { return a.at(x); });
        check(b.f, 24, [&](int x) { return b.at(x); });
    }
    cout << "3000 DP pairs: merge, convolution, 255000 splits and path recovery OK\n";
}

void exhaustive() {
    int cases = 0;
    for (int p = -2; p <= 2; ++p) for (int q = -2; q <= 2; ++q)
    for (int a = 0; a <= 2; ++a) for (int b = 0; b <= 2; ++b)
    for (int c = 0; c <= 2; ++c) for (int d = 0; d <= 2; ++d) {
        ST f, g;
        f.add_a_minus_x(p, a);
        f.add_x_minus_a(p, b);
        g.add_a_minus_x(q, c);
        g.add_x_minus_a(q, d);
        ST h = f.min_plus_convolution(g);
        check(h, 7, [&](int x) {
            return min(a,c)*max(0, p+q-x) + min(b,d)*max(0, x-p-q);
        });
        f.merge(std::move(g));
        check(f, 7, [&](int x) {
            return a*max(0,p-x) + b*max(0,x-p) + c*max(0,q-x) + d*max(0,x-q);
        });
        ++cases;
    }
    cout << cases << " exhaustive weighted hinge pairs OK\n";
}

void edge_cases() {
    ST f;
    vector<ST::Step> steps;
    f.add_abs(3, 2);
    steps.push_back(f.shift(-2, 2));
    f.add_abs(8);
    assert(f.restore(steps) == vector<ll>({3, 5}) && f.get_min() == 3);
    f.merge(f);
    assert(f.get_min() == 6);
    ST flat;
    assert(!flat.argmin().first && !flat.argmin().second);
    flat.add_all(-12);
    auto h = min_plus_convolution(flat, f);
    assert(h.get_min() == -6 && h.size() == 0);
    assert(min_plus_convolution(vector<int>{3, 1}, vector<int>{2}) == vector<int>({5,3}));

    // 最適区間が型の端をまたいでも，両方の座標が表せる組を選ぶ．
    for (ll x : {LLONG_MIN, LLONG_MAX}) {
        ST u;
        u.add_abs(x < 0 ? 1 : -1);
        u.add_all(-8);
        auto [i,j] = u.optimal_split(u,x);
        assert(Wide(i)+j == x && u(i)+u(j) == min_plus_convolution(u,u)(x));
    }

    using Big = SlopeTrick<Wide>;
    Big a, b;
    const Wide w = Wide(1000000000000000000LL);
    a.add_abs(LLONG_MIN, w);
    b.add_abs(LLONG_MAX, 2*w);
    auto sum = a;
    sum.merge(b);
    assert(sum.get_min() == (Wide(LLONG_MAX)-LLONG_MIN)*w);
    assert(sum.minimizer() == LLONG_MAX);
    assert(sum(0) == (2*Wide(LLONG_MAX)-LLONG_MIN)*w);
    auto conv = min_plus_convolution(a, b);
    assert(conv.size() == 2 && conv.minimizer() == -1 && conv(5) == 6*w);
    auto [y,z] = a.optimal_split(b, LLONG_MIN);
    assert(y+z == LLONG_MIN && a(y)+b(z) == conv(LLONG_MIN));
    for (int i = 0; i < 1000; ++i) a.add_abs(LLONG_MIN, 1);
    assert(a.size() == 2);

    // 片方の傾きが先に尽きる場合．複数の折れ点をまとめてまたぐ大きな重み．
    Big s, t;
    for (int i = 0; i < 100; ++i) s.add_abs(i);
    s.add_abs(300, w);
    t.add_abs(-300, w/2);
    auto c = s.min_plus_convolution(t);
    assert(c(4) == s.get_min() + 2*w && c(-4) == c(4));
    assert(c.minimizer() == 0);
    cout << "wide weights, unbounded intervals, copies and duplicate points OK\n";
}

void stress() {
    const int n = 200000;
    SlopeTrick<Wide> f;
    constexpr Wide w = 1000000000;
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    shuffle(order.begin(), order.end(), engine);
    for (int i : order) f.add_abs(i, w);
    assert(f.size() == n && f.get_min() == Wide(n/2)*(n/2)*w);
    auto [l,r] = f.argmin();
    assert(l == n/2-1 && r == n/2);
    for (Wide x : order) {
        Wide v = x*(x+1)/2 + (n-1-x)*(n-x)/2;
        assert(f(x) == w*v);
    }
    cout << n << " weighted additions and point queries OK\n";
}

int main() {
    edge_cases();
    exhaustive();
    random_tests();
    stress();
}
