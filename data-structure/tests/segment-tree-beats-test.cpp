// 6 本を同時に読み込み，配列を直接更新する愚直解と比較する．
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../segment-tree-beats-div.cpp"
#include "../segment-tree-beats-mod.cpp"
#include "../segment-tree-beats-sqrt.cpp"
#include "../segment-tree-beats-bitwise.cpp"
#include "../segment-tree-beats-square-sum.cpp"
#include "../segment-tree-beats-historical-max.cpp"
#include <climits>
#include <iostream>
#include <random>
#include <utility>

using I = long long;
using U = std::uint64_t;
using Wide = __int128;
using std::vector;
using std::max;
using std::min;

constexpr I root = 3037000499LL;
constexpr I large = 10000000000000LL;
constexpr U top = U(1) << 63;
constexpr U full = ~U(0);
constexpr int trials = 200, steps = 2000;
std::mt19937_64 rng(20261217);

I isqrt_ref(I x) {
    I lo = 0, hi = 1LL << 32;
    while (hi-lo > 1) {
        I mid = (hi+lo)/2;
        if (Wide(mid)*mid <= x) lo = mid;
        else hi = mid;
    }
    return lo;
}

void edge_cases() {
    RangeDivSum d(0);
    RangeModSum m(0);
    RangeSqrtSum s(0);
    RangeBitwiseMax b(0);
    RangeChminChmaxSquareSum c(0);
    RangeHistoricalMax h(0);
    d.divide(0,0,1);
    m.mod(0,0,1);
    s.sqrt(0,0);
    b.bit_or(0,0,full);
    c.chmin(0,0,-1);
    h.add(0,0,10);
    assert(d.sum(0,0) == 0 && m.sum(0,0) == 0 && s.sum(0,0) == 0);
    assert(b.max(0,0) == 0 && c.sum_sq(0,0) == 0 && c.sum(0,0) == 0);
    assert(h.max(0,0) == LLONG_MIN && h.history_max(0,0) == LLONG_MIN);

    d = RangeDivSum(5,LLONG_MAX);
    d.divide(0,5,1);
    assert(d.sum(0,5) == Wide(5)*LLONG_MAX);
    d.divide(1,4,LLONG_MAX);
    d.divide(0,5,LLONG_MAX);
    assert(d.sum(0,5) == 2 && d.get(1) == 0);
    m = RangeModSum(vector<I>{LLONG_MAX,LLONG_MAX-1,LLONG_MAX-2,LLONG_MAX-3});
    m.mod(0,4,LLONG_MAX-4);
    m.mod(0,4,3);
    assert(m.get(0) == 1 && m.get(1) == 0 && m.sum(2,4) == 3);
    m.mod(1,4,1);
    assert(m.sum(0,4) == 1);
    vector<I> a = {0,1,2,3,4,8,9,10,root*root-1,root*root,root*root+1,LLONG_MAX};
    s = RangeSqrtSum(a);
    for (int it = 0; it < 6; ++it) {
        s.sqrt(0,s.size());
        for (int i = 0; i < s.size(); ++i) {
            a[i] = isqrt_ref(a[i]);
            assert(s.get(i) == a[i]);
        }
    }
    assert(s.sum(0,s.size()) == s.size()-1);
    s = RangeSqrtSum(vector<int>{3,4,3,4});
    s.sqrt(0,4);
    assert(s.sum(1,4) == 5);

    b = RangeBitwiseMax(vector<U>{top,top-1,0,1});
    b.bit_and(0,4,top-1);  // 最大値を取る位置が変わる
    assert(b.max(0,4) == top-1);
    b.bit_or(0,4,top);
    assert(b.max(0,4) == full);
    b.bit_and(0,4,0);
    b.bit_or(0,4,full);
    b.bit_and(2,3,1);
    assert(b.get(0) == full && b.get(2) == 1);

    c = RangeChminChmaxSquareSum(vector<int>{1,3,3,6,4,1});
    c.chmin(0,6,4);  // 第 2 最大値と一致
    c.chmax(0,6,3);  // 第 2 最小値と一致
    assert(c.sum_sq(0,6) == 4*9+2*16);
    c.assign(0,6,-large);
    c.add(1,5,large);
    assert(c.sum_sq(0,6) == Wide(2)*large*large && c.sum(0,6) == -2*large);

    h = RangeHistoricalMax(vector<int>{-25,-30,-40,1});
    h.add(0,4,10);
    h.add(0,4,-10);
    assert(h.history_max(0,1) == -15 && h.max(0,3) == -25);
    h.assign(0,4,-100);
    h.chmax(0,4,-10);
    h.add(0,4,6);
    h.assign(0,4,-200);
    h.set(0,-300);
    assert(h.history_max(0,3) == -4 && h.history_max(3,4) == 11);
    assert(h.max(0,4) == -200 && h.get(0) == -300);
}

std::pair<int,int> interval(int n) {
    int l = int(rng()%(n+1)), r = int(rng()%(n+1));
    switch (rng()%6) {
        case 0: return {0,n};
        case 1: return {l,l};
        case 2: return {l%n,l%n+1};
        default: return {min(l,r),max(l,r)};
    }
}

I natural() {
    switch (rng()%5) {
        case 0: return LLONG_MAX - I(rng()%8);
        case 1: return I(rng()%10);
        case 2: return I(rng() & LLONG_MAX);
        default: return I(rng()%100000);
    }
}

U mask() {
    U x = U(1) << (rng()%64);
    switch (rng()%6) {
        case 0: return 0;
        case 1: return full;
        case 2: return x;
        case 3: return ~x;
        default: return rng();
    }
}

I number() {
    return rng()%2 ? I(rng()%21)-10 : I(rng()%20000000001LL)-10000000000LL;
}

void random_case(int n) {
    vector<I> a(n), u(n);
    vector<U> bits(n);
    for (int i = 0; i < n; ++i) {
        a[i] = natural();
        u[i] = number();
        bits[i] = rng();
    }
    auto rem = a, sq = a, cur = u, ever = u;
    RangeDivSum d(a);
    RangeModSum m(rem);
    RangeSqrtSum s(sq);
    RangeBitwiseMax b(bits);
    RangeChminChmaxSquareSum c(u);
    RangeHistoricalMax h(cur);
    assert(d.size() == n && m.size() == n && s.size() == n);
    assert(b.size() == n && c.size() == n && h.size() == n);
    auto check = [&](int l, int r) {
        Wide divsum = 0, modsum = 0, rootsum = 0, sum = 0, sumsq = 0;
        U bitmax = 0;
        I mx = LLONG_MIN, hist = LLONG_MIN;
        for (int i = l; i < r; ++i) {
            divsum += a[i];
            modsum += rem[i];
            rootsum += sq[i];
            bitmax = max(bitmax,bits[i]);
            sum += u[i];
            sumsq += Wide(u[i])*u[i];
            mx = max(mx,cur[i]);
            hist = max(hist,ever[i]);
        }
        assert(d.sum(l,r) == divsum);
        assert(m.sum(l,r) == modsum);
        assert(s.sum(l,r) == rootsum);
        assert(b.max(l,r) == bitmax);
        assert(c.sum(l,r) == sum);
        assert(c.sum_sq(l,r) == sumsq);
        assert(h.max(l,r) == mx);
        assert(h.history_max(l,r) == hist);
    };
    check(0,n);
    for (int it = 0; it < steps; ++it) {
        auto [l,r] = interval(n);
        int j = int(rng()%n);
        I v = natural(), x = rng()%2 ? I(1+rng()%10) : max(1LL,natural());
        switch (rng()%8) {
            case 0:
                d.set(j,v); m.set(j,v); s.set(j,v);
                a[j] = rem[j] = sq[j] = v;
                break;
            case 1: case 2:
                d.assign(l,r,v); m.assign(l,r,v); s.assign(l,r,v);
                for (int i = l; i < r; ++i) a[i] = rem[i] = sq[i] = v;
                break;
            default:
                d.divide(l,r,x); m.mod(l,r,x); s.sqrt(l,r);
                for (int i = l; i < r; ++i) {
                    a[i] /= x;
                    rem[i] %= x;
                    sq[i] = isqrt_ref(sq[i]);
                }
        }

        U w = mask();
        switch (rng()%8) {
            case 0:
                b.set(j,w); bits[j] = w;
                break;
            case 1:
                b.assign(l,r,w);
                for (int i = l; i < r; ++i) bits[i] = w;
                break;
            case 2: case 3: case 4:
                b.bit_and(l,r,w);
                for (int i = l; i < r; ++i) bits[i] &= w;
                break;
            default:
                b.bit_or(l,r,w);
                for (int i = l; i < r; ++i) bits[i] |= w;
        }

        v = number();
        switch (rng()%12) {
            case 0:
                c.set(j,v); u[j] = v;
                break;
            case 1:
                c.assign(l,r,v);
                for (int i = l; i < r; ++i) u[i] = v;
                break;
            case 2: case 3: case 4:
                c.chmin(l,r,v);
                for (int i = l; i < r; ++i) u[i] = min(u[i],v);
                break;
            case 5: case 6: case 7:
                c.chmax(l,r,v);
                for (int i = l; i < r; ++i) u[i] = max(u[i],v);
                break;
            default:
                c.add(l,r,v);
                for (int i = l; i < r; ++i) u[i] += v;
        }

        switch (rng()%8) {
            case 0:
                h.set(j,v); cur[j] = v;
                ever[j] = max(ever[j],v);
                break;
            case 1: case 2:
                h.assign(l,r,v);
                for (int i = l; i < r; ++i) cur[i] = v;
                break;
            case 3: case 4:
                h.chmax(l,r,v);
                for (int i = l; i < r; ++i) cur[i] = max(cur[i],v);
                break;
            default:
                h.add(l,r,v);
                for (int i = l; i < r; ++i) cur[i] += v;
        }
        for (int i = l; i < r; ++i) ever[i] = max(ever[i],cur[i]);

        // 全体の集約値は毎回確認．部分区間は連続更新後にも調べて遅延作用の合成を検査する．
        check(0,n);
        if (it%4 == 0) {
            auto [p,q] = interval(n);
            check(p,q);
        }
    }
    for (int i = 0; i < n; ++i) {
        assert(d.get(i) == a[i] && m.get(i) == rem[i] && s.get(i) == sq[i]);
        assert(b.get(i) == bits[i] && c.get(i) == u[i] && h.get(i) == cur[i]);
        assert(h.history_max(i,i+1) == ever[i]);
    }
}

void large_cases() {
    constexpr int n = 200000;
    vector<I> a(n);
    for (int i = 0; i < n; ++i) a[i] = LLONG_MAX-i;
    {
        RangeDivSum d(a);
        for (int t = 0; t < 63; ++t) d.divide(0,n,2);
        assert(d.sum(0,n) == 0);
        d.assign(1,n-1,LLONG_MAX);
        assert(d.sum(0,n) == Wide(n-2)*LLONG_MAX);
    }
    {
        RangeModSum m(a);
        m.mod(0,n,n);
        assert(m.sum(0,n) == I(n)*(n-1)/2);
        for (int i = 0; i < n; ++i) assert(m.get(i) == a[i]%n);
    }
    {
        RangeSqrtSum s(a);
        for (int t = 0; t < 6; ++t) s.sqrt(0,n);
        assert(s.sum(0,n) == n);
    }
    {
        RangeBitwiseMax b(a);
        for (int t = 0; t < 64; ++t) b.bit_or(0,n,U(1)<<t);
        b.bit_and(1,n,top);
        assert(b.max(0,n) == full && b.max(1,n) == top);
    }
    {
        for (int i = 0; i < n; ++i) a[i] = i%2 ? large : -large;
        RangeChminChmaxSquareSum c(a);
        assert(c.sum_sq(0,n) == Wide(n)*large*large);
        c.chmin(0,n,5);
        c.chmax(0,n,-3);
        c.add(1,n-1,4);
        assert(c.sum_sq(0,n) == 9+25+Wide(n/2-1)*(1+81));
    }
    {
        RangeHistoricalMax h(n,-large);
        h.add(0,n,large);
        for (int i = 0; i < n; ++i) h.add(i,n,1);
        h.assign(0,n,-large);
        for (int i = 0; i < n; ++i) assert(h.history_max(i,i+1) == i+1);
    }
}

int main() {
    edge_cases();
    for (int i = 0; i < trials; ++i) random_case(i%20 == 0 ? 1 : 1+int(rng()%100));
    large_cases();
    std::cout << "6 trees OK (edge cases, " << trials*steps
              << " random updates per tree, n=200000)\n";
}
