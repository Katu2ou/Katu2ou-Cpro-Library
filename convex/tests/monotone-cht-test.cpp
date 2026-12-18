#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../monotone-cht.cpp"
#include <algorithm>
#include <array>
#include <climits>
#include <iostream>
#include <random>

using namespace std;
using ll = long long;
using Wide = __int128;
struct Line { ll a, b; int id; };
mt19937_64 rng(289217);

template <bool Minimize>
pair<Wide, int> brute(const vector<Line>& lines, ll x) {
    assert(!lines.empty());
    Wide best = 0;
    int id = 0;
    bool first = true;
    for (auto [a, b, k] : lines) {
        Wide v = Wide(a) * x + b;
        if (first || (Minimize ? v < best : v > best) || (v == best && k < id)) {
            first = false;
            best = v;
            id = k;
        }
    }
    return {best, id};
}

// 傾き・切片が [-2,2] の単調な 3 直線と ID の全順列．各追加直後にも比較する．
template <bool Minimize>
int exhaustive(int slope_dir) {
    MonotoneCHT<ll, Minimize> cht;
    vector<Line> lines;
    int cases = 0;
    for (int a = -2; a <= 2; ++a)
    for (int b = a; b <= 2; ++b)
    for (int c = b; c <= 2; ++c)
    for (int mask = 0; mask < 125; ++mask) {
        array<int, 3> ids{0, 1, 2};
        do {
            cht.clear();
            lines.clear();
            assert(cht.empty() && cht.size() == 0);
            int t = mask;
            for (int slope : {a, b, c}) {
                int id = ids[lines.size()];
                int intercept = t % 5 - 2;
                t /= 5;
                assert(cht.add_line(slope_dir*slope, intercept, id) == id);
                lines.push_back({slope_dir*slope, intercept, id});
                for (int x = -6; x <= 6; ++x) {
                    auto [v, k] = cht.query_any(x);
                    auto ref = brute<Minimize>(lines, x);
                    assert(v == ref.first && k == ref.second);
                }
            }
            for (int x = -6; x <= 6; ++x) assert(cht.query(x) == cht.query_any(x));
            ++cases;
        } while (next_permutation(ids.begin(), ids.end()));
    }
    return cases;
}

template <bool Minimize>
int mixed(int slope_dir, int query_dir) {
    MonotoneCHT<ll, Minimize> cht;
    for (int t = 0; t < 1500; ++t) {
        cht.clear();
        vector<Line> lines;
        ll a = -slope_dir*60, x = -query_dir*100;
        for (int i = 0; i < 100; ++i) {
            if (i == 0 || rng() % 2 == 0) {
                a += slope_dir * int(rng()%4);
                ll b = ll(rng() % 2001) - 1000;
                bool automatic = (i == 0 || rng()%2 == 0);
                int id = automatic ? int(lines.size()) : int(rng()%100) - 50;
                int got = automatic ? cht.add_line(a,b) : cht.add_line(a,b,id);
                assert(got == id);
                lines.push_back({a,b,id});
            }
            x += query_dir * int(rng()%4);
            auto ref = brute<Minimize>(lines, x);
            auto [v, id] = cht.query(x);
            assert(v == ref.first && id == ref.second && cht.get(x) == v);
            ll other = ll(rng()%10001) - 5000;
            auto [w, k] = cht.query_any(other);
            auto check = brute<Minimize>(lines, other);
            assert(w == check.first && k == check.second && cht.get_any(other) == w);
        }
    }
    return 1500;
}

template <bool Minimize>
void extremes(int slope_dir) {
    MonotoneCHT<ll, Minimize, Wide> cht;
    vector<ll> values{LLONG_MIN, LLONG_MIN+1, -3, -1, 0, 1, 2, LLONG_MAX-1, LLONG_MAX};
    auto slopes = values;
    if (slope_dir < 0) reverse(slopes.begin(), slopes.end());
    for (ll b1 : values) for (ll b2 : values) {
        cht.clear();
        vector<Line> lines;
        for (int i = 0; i < int(slopes.size()); ++i) {
            ll b = i%2 == 0 ? b1 : b2;
            lines.push_back({slopes[i],b,-i});
            cht.add_line(slopes[i],b,-i);
            for (ll x : values) assert(cht.query_any(x) == brute<Minimize>(lines,x));
        }
        for (ll x : values) assert(cht.query(x) == brute<Minimize>(lines,x));
    }
}

void ties_and_reset() {
    MonotoneCHT<> cht;
    cht.add_line(2,-4,3);
    cht.add_line(1,-2,1);
    cht.add_line(0,0,2);
    assert(cht.query(1).second == 3);
    assert(cht.query(2).second == 1);  // 1 本目と 3 本目の交点でのみ勝つ
    assert(cht.query(3).second == 2);
    cht.clear();
    assert(cht.add_line(0,7) == 0);
    assert(cht.add_line(0,8) == 1);
    assert(cht.add_line(0,7,-1) == -1);
    assert(cht.size() == 1 && cht.query(0).second == -1);
    assert(cht.add_line(1,9) == 3);
    assert(cht.query(-3).second == 3);
    assert(cht.query_any(LLONG_MAX).first == 7);
}

void stress() {
    // i ごとの直線の値は (x-i)^2 - x^2．単調問い合わせの逆向き走査も検査．
    const int n = 500000;
    MonotoneCHT<ll> cht;
    for (ll i = 0; i < n; ++i) {
        cht.add_line(-2*i, i*i);
        assert(cht.query(i) == make_pair(-i*i, int(i)));
    }
    assert(cht.size() == n);
    for (ll i = n-1; i >= 0; --i)
        assert(cht.query(i) == make_pair(-i*i, int(i)));
    cht.add_line(-2LL*n, -1000000000000LL);
    assert(cht.get(0) == -1000000000000LL);
}

int main() {
    ties_and_reset();
    int small = 0, random_cases = 0;
    for (int a : {-1, 1}) {
        small += exhaustive<true>(a) + exhaustive<false>(a);
        extremes<true>(a);
        extremes<false>(a);
        for (int x : {-1, 1})
            random_cases += mixed<true>(a,x) + mixed<false>(a,x);
    }
    stress();
    cout << "MonotoneCHT: " << small << " exhaustive, " << random_cases
         << " mixed, 64-bit bounds and 500000-line stress OK\n";
}
