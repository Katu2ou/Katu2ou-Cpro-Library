/*
  <Binomial Coefficient>
    素数冪ごとに二項係数を計算し，中国剰余定理で合成数の法にも対応する．

    [利用方法]
    binom_small_mod に法を渡し，同じ法で複数の (n,k) を処理する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/sequence/binomial_coefficient/binomial_coefficient.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/binomial_coefficient

    [関数の引数と返り値]
      main() → int  各 n,k に対する C(n,k) の指定した法での剰余を出力する．正常終了時は 0．

    suisen::barrett
      barrett()  既定の初期状態を作る．
      barrett(uint32_t M)  法 m と高速除算の補助定数を保存する．
      mod() → int32_t  現在の法．
      umod() → uint32_t  現在の法．
      quo(uint64_t x) → uint64_t  x を法で割った商．
      rem(uint64_t x) → uint32_t  x を法で割った余り．
      quorem(uint64_t x) → pair<uint64_t, uint32_t>  x を法で割った (商, 余り)．
      mul(uint32_t a, uint32_t b) → uint32_t  ab を法で割った余り．

    suisen
      binom_table(int n) → vector<vector<T>>  n までの二項係数の三角表．

    suisen::binom_small_mod::binom_prime_power_mod
      binom_prime_power_mod()  既定の初期状態を作る．
      binom_prime_power_mod(uint32_t p, uint32_t q, uint32_t m)  素数 p の q 乗を法とする二項係数の表を準備する．
      operator()(int64_t n_, int64_t k_) → int32_t  上段と下段を指定した二項係数を設定した法で割った余り．
      invs(const vector<uint32_t>& vs) → vector<uint32_t>  列 vs の各要素の逆元を並べた列．

    suisen::binom_small_mod
      binom_small_mod()  既定の初期状態を作る．
      binom_small_mod(int m)  法 m を素因数分解し，各素数べきに対する表を準備する．
      operator()(long long n, long long k) → int  上段と下段を指定した二項係数を設定した法で割った余り．

    suisen::binom_small_mod::crt_
      crt_()  既定の初期状態を作る．
      crt_(vector<int>&& m)  法の列 m の剰余を結合するための係数を準備する．
      operator()(const vector<int>& r) → int  各法での剰余 r を中国剰余定理で復元した値．

    atcoder::internal
      safe_mod(long long x, long long m) → long long  x mod m を [0,m) に正規化した値．
      pow_mod_constexpr(long long x, long long n, int m) → long long  x^n mod m．
      is_prime_constexpr(int n) → bool  n が素数か．
      inv_gcd(long long a, long long b) → pair<long long, long long>
        g=gcd(a,b) と ax≡g (mod b) を満たす 0≤x<b/g の組 (g,x)．
      primitive_root_constexpr(int m) → int  素数 m を法とする原始根．
      floor_sum_unsigned(unsigned long long n, unsigned long long m, unsigned long long a, unsigned long long b) → unsigned long long
        0≤i<n について ⌊(ai+b)/m⌋ を符号なしで合計した値．

    atcoder::internal::barrett
      barrett(unsigned int m)  法 m と高速除算の補助定数を保存する．
      umod() → unsigned int  現在の法．
      mul(unsigned int a, unsigned int b) → unsigned int  ab を法で割った余り．

    atcoder
      pow_mod(long long x, long long n, int m) → long long  x^n mod m．
      inv_mod(long long x, long long m) → long long  m を法とする x の逆元．互いに素であることが必要．
      crt(const vector<long long>& r, const vector<long long>& m) → pair<long long, long long>
        各 x≡r[i] (mod m[i]) を満たす (最小非負解, 法の最小公倍数)．解なしは (0,0)．
      floor_sum(long long n, long long m, long long a, long long b) → long long  0≤i<n における ⌊(ai+b)/m⌋ の総和．
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/sequence/binomial_coefficient.hpp
#ifndef SUISEN_BINOMIAL_COEFFICIENT
#define SUISEN_BINOMIAL_COEFFICIENT

#include <algorithm>
#include <cassert>
#include <vector>

// acl/atcoder/math

// acl/atcoder/math.hpp
#ifndef ATCODER_MATH_HPP
#define ATCODER_MATH_HPP 1

#include <algorithm>
#include <cassert>
#include <tuple>
#include <vector>

// acl/atcoder/internal_math

// acl/atcoder/internal_math.hpp
#ifndef ATCODER_INTERNAL_MATH_HPP
#define ATCODER_INTERNAL_MATH_HPP 1

#include <utility>

#ifdef _MSC_VER
#include <intrin.h>
#endif

namespace atcoder {

namespace internal {

// @param m `1 <= m`
// @return x mod m
constexpr long long safe_mod(long long x, long long m) {
    x %= m;
    if (x < 0) x += m;
    return x;
}

// Fast modular multiplication by barrett reduction
// Reference: https://en.wikipedia.org/wiki/Barrett_reduction
// NOTE: reconsider after Ice Lake
struct barrett {
    unsigned int _m;
    unsigned long long im;

    // @param m `1 <= m`
    explicit barrett(unsigned int m) : _m(m), im((unsigned long long)(-1) / m + 1) {}

    // @return m
    unsigned int umod() const { return _m; }

    // @param a `0 <= a < m`
    // @param b `0 <= b < m`
    // @return `a * b % m`
    unsigned int mul(unsigned int a, unsigned int b) const {
        // [1] m = 1
        // a = b = im = 0, so okay

        // [2] m >= 2
        // im = ceil(2^64 / m)
        // -> im * m = 2^64 + r (0 <= r < m)
        // let z = a*b = c*m + d (0 <= c, d < m)
        // a*b * im = (c*m + d) * im = c*(im*m) + d*im = c*2^64 + c*r + d*im
        // c*r + d*im < m * m + m * im < m * m + 2^64 + m <= 2^64 + m * (m + 1) < 2^64 * 2
        // ((ab * im) >> 64) == c or c + 1
        unsigned long long z = a;
        z *= b;
#ifdef _MSC_VER
        unsigned long long x;
        _umul128(z, im, &x);
#else
        unsigned long long x =
            (unsigned long long)(((unsigned __int128)(z)*im) >> 64);
#endif
        unsigned long long y = x * _m;
        return (unsigned int)(z - y + (z < y ? _m : 0));
    }
};

// @param n `0 <= n`
// @param m `1 <= m`
// @return `(x ** n) % m`
constexpr long long pow_mod_constexpr(long long x, long long n, int m) {
    if (m == 1) return 0;
    unsigned int _m = (unsigned int)(m);
    unsigned long long r = 1;
    unsigned long long y = safe_mod(x, m);
    while (n) {
        if (n & 1) r = (r * y) % _m;
        y = (y * y) % _m;
        n >>= 1;
    }
    return r;
}

// Reference:
// M. Forisek and J. Jancina,
// Fast Primality Testing for Integers That Fit into a Machine Word
// @param n `0 <= n`
constexpr bool is_prime_constexpr(int n) {
    if (n <= 1) return false;
    if (n == 2 || n == 7 || n == 61) return true;
    if (n % 2 == 0) return false;
    long long d = n - 1;
    while (d % 2 == 0) d /= 2;
    constexpr long long bases[3] = {2, 7, 61};
    for (long long a : bases) {
        long long t = d;
        long long y = pow_mod_constexpr(a, t, n);
        while (t != n - 1 && y != 1 && y != n - 1) {
            y = y * y % n;
            t <<= 1;
        }
        if (y != n - 1 && t % 2 == 0) {
            return false;
        }
    }
    return true;
}
template <int n> constexpr bool is_prime = is_prime_constexpr(n);

// @param b `1 <= b`
// @return pair(g, x) s.t. g = gcd(a, b), xa = g (mod b), 0 <= x < b/g
constexpr std::pair<long long, long long> inv_gcd(long long a, long long b) {
    a = safe_mod(a, b);
    if (a == 0) return {b, 0};

    // Contracts:
    // [1] s - m0 * a = 0 (mod b)
    // [2] t - m1 * a = 0 (mod b)
    // [3] s * |m1| + t * |m0| <= b
    long long s = b, t = a;
    long long m0 = 0, m1 = 1;

    while (t) {
        long long u = s / t;
        s -= t * u;
        m0 -= m1 * u;  // |m1 * u| <= |m1| * s <= b

        // [3]:
        // (s - t * u) * |m1| + t * |m0 - m1 * u|
        // <= s * |m1| - t * u * |m1| + t * (|m0| + |m1| * u)
        // = s * |m1| + t * |m0| <= b

        auto tmp = s;
        s = t;
        t = tmp;
        tmp = m0;
        m0 = m1;
        m1 = tmp;
    }
    // by [3]: |m0| <= b/g
    // by g != b: |m0| < b/g
    if (m0 < 0) m0 += b / s;
    return {s, m0};
}

// Compile time primitive root
// @param m must be prime
// @return primitive root (and minimum in now)
constexpr int primitive_root_constexpr(int m) {
    if (m == 2) return 1;
    if (m == 167772161) return 3;
    if (m == 469762049) return 3;
    if (m == 754974721) return 11;
    if (m == 998244353) return 3;
    int divs[20] = {};
    divs[0] = 2;
    int cnt = 1;
    int x = (m - 1) / 2;
    while (x % 2 == 0) x /= 2;
    for (int i = 3; (long long)(i)*i <= x; i += 2) {
        if (x % i == 0) {
            divs[cnt++] = i;
            while (x % i == 0) {
                x /= i;
            }
        }
    }
    if (x > 1) {
        divs[cnt++] = x;
    }
    for (int g = 2;; g++) {
        bool ok = true;
        for (int i = 0; i < cnt; i++) {
            if (pow_mod_constexpr(g, (m - 1) / divs[i], m) == 1) {
                ok = false;
                break;
            }
        }
        if (ok) return g;
    }
}
template <int m> constexpr int primitive_root = primitive_root_constexpr(m);

// @param n `n < 2^32`
// @param m `1 <= m < 2^32`
// @return sum_{i=0}^{n-1} floor((ai + b) / m) (mod 2^64)
unsigned long long floor_sum_unsigned(unsigned long long n,
                                      unsigned long long m,
                                      unsigned long long a,
                                      unsigned long long b) {
    unsigned long long ans = 0;
    while (true) {
        if (a >= m) {
            ans += n * (n - 1) / 2 * (a / m);
            a %= m;
        }
        if (b >= m) {
            ans += n * (b / m);
            b %= m;
        }

        unsigned long long y_max = a * n + b;
        if (y_max < m) break;
        // y_max < m * (n + 1)
        // floor(y_max / m) <= n
        n = (unsigned long long)(y_max / m);
        b = (unsigned long long)(y_max % m);
        std::swap(m, a);
    }
    return ans;
}

}  // namespace internal

}  // namespace atcoder

#endif  // ATCODER_INTERNAL_MATH_HPP

namespace atcoder {

long long pow_mod(long long x, long long n, int m) {
    assert(0 <= n && 1 <= m);
    if (m == 1) return 0;
    internal::barrett bt((unsigned int)(m));
    unsigned int r = 1, y = (unsigned int)(internal::safe_mod(x, m));
    while (n) {
        if (n & 1) r = bt.mul(r, y);
        y = bt.mul(y, y);
        n >>= 1;
    }
    return r;
}

long long inv_mod(long long x, long long m) {
    assert(1 <= m);
    auto z = internal::inv_gcd(x, m);
    assert(z.first == 1);
    return z.second;
}

// (rem, mod)
std::pair<long long, long long> crt(const std::vector<long long>& r,
                                    const std::vector<long long>& m) {
    assert(r.size() == m.size());
    int n = int(r.size());
    // Contracts: 0 <= r0 < m0
    long long r0 = 0, m0 = 1;
    for (int i = 0; i < n; i++) {
        assert(1 <= m[i]);
        long long r1 = internal::safe_mod(r[i], m[i]), m1 = m[i];
        if (m0 < m1) {
            std::swap(r0, r1);
            std::swap(m0, m1);
        }
        if (m0 % m1 == 0) {
            if (r0 % m1 != r1) return {0, 0};
            continue;
        }
        // assume: m0 > m1, lcm(m0, m1) >= 2 * max(m0, m1)

        // (r0, m0), (r1, m1) -> (r2, m2 = lcm(m0, m1));
        // r2 % m0 = r0
        // r2 % m1 = r1
        // -> (r0 + x*m0) % m1 = r1
        // -> x*u0*g = r1-r0 (mod u1*g) (u0*g = m0, u1*g = m1)
        // -> x = (r1 - r0) / g * inv(u0) (mod u1)

        // im = inv(u0) (mod u1) (0 <= im < u1)
        long long g, im;
        std::tie(g, im) = internal::inv_gcd(m0, m1);

        long long u1 = (m1 / g);
        // |r1 - r0| < (m0 + m1) <= lcm(m0, m1)
        if ((r1 - r0) % g) return {0, 0};

        // u1 * u1 <= m1 * m1 / g / g <= m0 * m1 / g = lcm(m0, m1)
        long long x = (r1 - r0) / g % u1 * im % u1;

        // |r0| + |m0 * x|
        // < m0 + m0 * (u1 - 1)
        // = m0 + m0 * m1 / g - m0
        // = lcm(m0, m1)
        r0 += x * m0;
        m0 *= u1;  // -> lcm(m0, m1)
        if (r0 < 0) r0 += m0;
    }
    return {r0, m0};
}

long long floor_sum(long long n, long long m, long long a, long long b) {
    assert(0 <= n && n < (1LL << 32));
    assert(1 <= m && m < (1LL << 32));
    unsigned long long ans = 0;
    if (a < 0) {
        unsigned long long a2 = internal::safe_mod(a, m);
        ans -= 1ULL * n * (n - 1) / 2 * ((a2 - a) / m);
        a = a2;
    }
    if (b < 0) {
        unsigned long long b2 = internal::safe_mod(b, m);
        ans -= 1ULL * n * ((b2 - b) / m);
        b = b2;
    }
    return ans + internal::floor_sum_unsigned(n, m, a, b);
}

}  // namespace atcoder

#endif  // ATCODER_MATH_HPP

// suisen/library/number/barrett_reduction.hpp
#ifndef SUISEN_BARRETT_REDUCTION
#define SUISEN_BARRETT_REDUCTION

#include <array>
#include <cassert>
#include <cstdint>
#include <utility>

namespace suisen {
    struct barrett {
        constexpr barrett() : M(1), L(0) {}
        constexpr explicit barrett(uint32_t M) : M(M), L(uint64_t(-1) / M + 1) { assert(M); }
        constexpr int32_t mod() { return M; }
        constexpr uint32_t umod() const { return M; }
        // floor(x/M) (correctly works for all 0<=x<2^64)
        template <bool care_M1 = true> constexpr uint64_t quo(uint64_t x) const { return quorem<care_M1>(x).first; }
        // x%M (correctly works for all 0<=x<2^64)
        template <bool care_M1 = true> constexpr uint32_t rem(uint64_t x) const { return quorem<care_M1>(x).second; }
        // { floor(x/M), x%M } (correctly works for all 0<=x<2^64)
        template <bool care_M1 = true> constexpr std::pair<uint64_t, uint32_t> quorem(uint64_t x) const {
            if constexpr (care_M1) if (M == 1) return { x, 0 };
            uint64_t q = (__uint128_t(x) * L) >> 64;
            int32_t r = x - q * M;
            if (r < 0) --q, r += M;
            return { q, uint32_t(r) };
        }
        // a*b mod M
        template <bool care_M1 = true> constexpr uint32_t mul(uint32_t a, uint32_t b) const { return rem<care_M1>(uint64_t(a) * b); }
    private:
        uint32_t M; // mod
        uint64_t L; // ceil(2^K / M), where K = 64 (if M != 1)
    };
} // namespace suisen

#endif // SUISEN_BARRETT_REDUCTION

namespace suisen {
    template <typename T>
    std::vector<std::vector<T>> binom_table(int n) {
        std::vector<std::vector<T>> binom(n + 1, std::vector<T>(n + 1));
        for (int i = 0; i <= n; ++i) {
            binom[i][0] = binom[i][i] = 1;
            for (int j = 1; j < i; ++j) {
                binom[i][j] = binom[i - 1][j - 1] + binom[i - 1][j];
            }
        }
        return binom;
    }

    struct binom_small_mod {
        struct binom_prime_power_mod {
            static constexpr int MAX_MOD = 20000000;

            uint32_t p, q, m; // m = p ^ q
            std::vector<uint32_t> f, inv_f;

            barrett br_p, br_m;

            binom_prime_power_mod() = default;
            binom_prime_power_mod(uint32_t p, uint32_t q, uint32_t m): p(p), q(q), m(m), f(m), br_p(p), br_m(m) {
                assert(m <= MAX_MOD);
                f[0] = 1;
                for (uint32_t i = 1; i < m; ++i) f[i] = br_p.rem<false>(i) ? br_m.mul<false>(f[i - 1], i) : f[i - 1];
                inv_f = invs(f);
            }

            mutable uint32_t ns[64], ks[64], ls[64];
            int32_t operator()(int64_t n_, int64_t k_) const {
                if (k_ < 0 or k_ > n_) return 0;

                uint64_t n = n_, k = k_;

                uint64_t e1 = 0, eq = 0;
                size_t t = 0;
                for (bool borrow = false; n; ++t) {
                    std::tie(n, ns[t]) = br_p.quorem<false>(n);
                    std::tie(k, ks[t]) = br_p.quorem<false>(k);
                    ls[t] = ns[t] - ks[t] - borrow;
                    if (not (borrow = ns[t] < ks[t] + borrow)) continue;
                    ls[t] += p;
                    e1 += 1;
                    eq += t >= q - 1;
                }
                if (e1 >= q) return 0;

                uint32_t res = 1;
                while (e1--) res *= p;
                if ((p != 2 or q < 3) and (eq & 1)) res = m - res;

                uint32_t ni = 0, ki = 0, li = 0;
                for (size_t i = t; i--;) {
                    ni = br_m.rem<false>(uint64_t(p) * ni + ns[i]);
                    ki = br_m.rem<false>(uint64_t(p) * ki + ks[i]);
                    li = br_m.rem<false>(uint64_t(p) * li + ls[i]);
                    res = br_m.mul<false>(br_m.mul<false>(res, f[ni]), br_m.mul<false>(inv_f[ki], inv_f[li]));
                }
                return res;
            }
        private:
            std::vector<uint32_t> invs(const std::vector<uint32_t>& vs) const {
                const uint32_t n = vs.size();

                uint32_t prod = 1;
                for (const uint32_t& v : vs) prod = br_m.mul<false>(prod, v);
                uint32_t inv_prod = atcoder::inv_mod(prod, m);

                std::vector<uint32_t> suf_prod(n + 1);
                suf_prod[n] = 1;
                for (uint32_t i = n; i --> 0;) suf_prod[i] = br_m.mul<false>(suf_prod[i + 1], vs[i]);

                std::vector<uint32_t> res(n);
                for (uint32_t i = 0; i < n; ++i) {
                    res[i] = br_m.mul<false>(inv_prod, suf_prod[i + 1]);
                    inv_prod = br_m.mul<false>(inv_prod, vs[i]);
                }
                return res;
            }
        };

        std::vector<binom_prime_power_mod> binoms;

        binom_small_mod() : binom_small_mod(1) {}
        explicit binom_small_mod(int m) {
            for (int p = 2; p <= m; ++p) if (m % p == 0) {
                int q = 0, pq = 1;
                do m /= p, ++q, pq *= p; while (m % p == 0);
                binoms.push_back(binom_prime_power_mod(p, q, pq));
            }
            // decreasing order of p^q
            std::sort(binoms.begin(), binoms.end(), [](const binom_prime_power_mod& b1, const binom_prime_power_mod &b2) { return b1.m > b2.m; });
            std::vector<int> mods;
            for (const auto &b : binoms) mods.push_back(b.m);
            crt = crt_(std::move(mods));
        }

        int operator()(long long n, long long k) const {
            const int l = binoms.size();
            std::vector<int> rs(l);
            for (int i = 0; i < l; ++i) rs[i] = binoms[i](n, k);
            return crt(rs);
        }
    private:
        struct crt_ {
            int n;
            std::vector<int> mods, invs;
            crt_() = default;
            crt_(std::vector<int> &&m) : n(m.size()), mods(std::move(m)), invs(n) {
                if (n) for (int i = 1, mod = mods[0]; i < n; ++i) {
                    assert(mod > mods[i]);
                    invs[i] = atcoder::inv_mod(mod, mods[i]);
                    mod *= mods[i];
                }
            }
            int operator()(const std::vector<int>& r) const {
                if (n == 0) return 0;
                int rem = r[0];
                for (int i = 1, mod = mods[0]; i < n; ++i) {
                    rem += (r[i] - rem) * invs[i] % mods[i] * mod;
                    mod *= mods[i];
                    if (rem < 0) rem += mod;
                }
                return rem;
            }
        } crt;
    };
} // namespace suisen

#endif // SUISEN_BINOMIAL_COEFFICIENT

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t, m;
    std::cin >> t >> m;

    using suisen::binom_small_mod;

    binom_small_mod binom(m);
    for (int qid = 0; qid < t; ++qid) {
        long long n, k;
        std::cin >> n >> k;
        std::cout << binom(n, k) << '\n';
    }
}
