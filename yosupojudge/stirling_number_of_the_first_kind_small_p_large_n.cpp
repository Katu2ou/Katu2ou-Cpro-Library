/*
  <Stirling Number of the First Kind (Small p, Large n)>
    小さな素数 p に対し，符号付き第 1 種スターリング数を p で割った余りを高速に求める．

    [利用方法]
    法を設定して前計算を共有し，複数の (n,k) に答える．n,k は 64 bit で扱う．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/sequence/stirling_number1_small_prime_mod/stirling_number_of_the_first_kind_small_p_large_n.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_small_p_large_n

    [関数の引数と返り値]
      main() → int  各 n,k に対する第一種スターリング数の剰余を出力する．正常終了時は 0．

    suisen::inv_mods
      inv_mods()  既定の初期状態を作る．
      inv_mods(int n)  上限 n までの値を前計算する．
      operator[](int i) → const mint&  指定した整数の逆元．
      ensure(int n) → void  n までの逆元表を用意する．

    suisen
      get_invs(const vector<mint>& vs) → vector<mint>  vs の各要素の逆元の列．
      stirling_number1_reversed(int n) → vector<typename FPSType::value_type>
        第一種スターリング数の列を逆順で求めたもの．
      stirling_number1(int n) → vector<typename FPSType::value_type>  n を固定した第一種スターリング数の列．
      stirling_number1_reversed(const long long n, const int k) → vector<mint>
        第一種スターリング数の列を逆順で求めたもの．
      stirling_number1_table(int n) → vector<vector<mint>>  n までの第一種スターリング数の表．

    suisen::factorial
      factorial()  既定の初期状態を作る．
      factorial(int n)  上限 n までの値を前計算する．
      ensure(const int n) → void  n までの階乗と逆階乗を準備する．
      fac(const int i) → T  i!．
      operator()(int i) → T  i!．
      fac_inv(const int i) → U  i! の逆元．
      binom(const int n, const int r) → U  二項係数 C(n,r)．
      polynom(const int n, const Ds& ...ds) → U  総数 n と各群の大きさ ds に対応する多項係数．
      perm(const int n, const int r) → U  n 個から r 個を順に選ぶ方法の数．

    suisen::BinomialCoefficientSmallPrimeMod
      operator()(long long n, long long r) → mint  上段と下段を指定した二項係数を設定した法で割った余り．
      binom(long long n, long long r) → mint  上段と下段を指定した二項係数を設定した法で割った余り．

    suisen::StirlingNumber1SmallPrimeMod
      operator()(long long n, long long k) → mint  n,k に対応する第一種スターリング数の剰余．
      s1(long long n, long long k) → mint  n,k に対応する第一種スターリング数の剰余．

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

    atcoder::static_modint
      mod() → int  現在の法．
      raw(int v) → mint  既に [0,法) にある v から剰余を取らずに作る値．
      static_modint()  既定の初期状態を作る．
      static_modint(T v)  指定した整数から剰余類を作る．
      val() → int  通常の整数表示に戻した非負の剰余．
      pow(long long n) → mint  自身を指定された非負整数乗にした剰余．
      inv() → mint  法と互いに素な値の乗法逆元．
      umod() → unsigned int  現在の法．
      operator++() → mint&  1 つ進める．前置なので更新後を返す．
      operator--() → mint&  1 つ戻す．前置なので更新後を返す．
      operator++(int) → mint  1 つ進める．後置なので更新前を返す．
      operator--(int) → mint  1 つ戻す．後置なので更新前を返す．
      operator+= / operator-= / operator*= / operator/=(const mint& rhs) → mint&  左辺を更新してその参照を返す．
      operator+() → mint  自身と同じ値．
      operator-() → mint  符号を反転した値．
      operator+ / operator- / operator* / operator/(const mint& lhs, const mint& rhs) → mint  法の下での演算結果．
      operator== / operator!=(const mint& lhs, const mint& rhs) → bool  左右の値を比較した真偽値．

    atcoder::dynamic_modint
      mod() → int  現在の法．
      set_mod(int m) → void  法を設定する．変更前の値は再利用しない．
      raw(int v) → mint  既に [0,法) にある v から剰余を取らずに作る値．
      dynamic_modint()  既定の初期状態を作る．
      dynamic_modint(T v)  指定した整数から剰余類を作る．
      val() → int  通常の整数表示に戻した非負の剰余．
      pow(long long n) → mint  自身を指定された非負整数乗にした剰余．
      inv() → mint  法と互いに素な値の乗法逆元．
      umod() → unsigned int  現在の法．
      operator++() → mint&  1 つ進める．前置なので更新後を返す．
      operator--() → mint&  1 つ戻す．前置なので更新後を返す．
      operator++(int) → mint  1 つ進める．後置なので更新前を返す．
      operator--(int) → mint  1 つ戻す．後置なので更新前を返す．
      operator+= / operator-= / operator*= / operator/=(const mint& rhs) → mint&  左辺を更新してその参照を返す．
      operator+() → mint  自身と同じ値．
      operator-() → mint  符号を反転した値．
      operator+ / operator- / operator* / operator/(const mint& lhs, const mint& rhs) → mint  法の下での演算結果．
      operator== / operator!=(const mint& lhs, const mint& rhs) → bool  左右の値を比較した真偽値．
*/

#include <bits/stdc++.h>

#include <iostream>

// acl/atcoder/modint

// acl/atcoder/modint.hpp
#ifndef ATCODER_MODINT_HPP
#define ATCODER_MODINT_HPP 1

#include <cassert>
#include <numeric>
#include <type_traits>

#ifdef _MSC_VER
#include <intrin.h>
#endif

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

// acl/atcoder/internal_type_traits

// acl/atcoder/internal_type_traits.hpp
#ifndef ATCODER_INTERNAL_TYPE_TRAITS_HPP
#define ATCODER_INTERNAL_TYPE_TRAITS_HPP 1

#include <cassert>
#include <numeric>
#include <type_traits>

namespace atcoder {

namespace internal {

#ifndef _MSC_VER
template <class T>
using is_signed_int128 =
    typename std::conditional<std::is_same<T, __int128_t>::value ||
                                  std::is_same<T, __int128>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using is_unsigned_int128 =
    typename std::conditional<std::is_same<T, __uint128_t>::value ||
                                  std::is_same<T, unsigned __int128>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using make_unsigned_int128 =
    typename std::conditional<std::is_same<T, __int128_t>::value,
                              __uint128_t,
                              unsigned __int128>;

template <class T>
using is_integral = typename std::conditional<std::is_integral<T>::value ||
                                                  is_signed_int128<T>::value ||
                                                  is_unsigned_int128<T>::value,
                                              std::true_type,
                                              std::false_type>::type;

template <class T>
using is_signed_int = typename std::conditional<(is_integral<T>::value &&
                                                 std::is_signed<T>::value) ||
                                                    is_signed_int128<T>::value,
                                                std::true_type,
                                                std::false_type>::type;

template <class T>
using is_unsigned_int =
    typename std::conditional<(is_integral<T>::value &&
                               std::is_unsigned<T>::value) ||
                                  is_unsigned_int128<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using to_unsigned = typename std::conditional<
    is_signed_int128<T>::value,
    make_unsigned_int128<T>,
    typename std::conditional<std::is_signed<T>::value,
                              std::make_unsigned<T>,
                              std::common_type<T>>::type>::type;

#else

template <class T> using is_integral = typename std::is_integral<T>;

template <class T>
using is_signed_int =
    typename std::conditional<is_integral<T>::value && std::is_signed<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using is_unsigned_int =
    typename std::conditional<is_integral<T>::value &&
                                  std::is_unsigned<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using to_unsigned = typename std::conditional<is_signed_int<T>::value,
                                              std::make_unsigned<T>,
                                              std::common_type<T>>::type;

#endif

template <class T>
using is_signed_int_t = std::enable_if_t<is_signed_int<T>::value>;

template <class T>
using is_unsigned_int_t = std::enable_if_t<is_unsigned_int<T>::value>;

template <class T> using to_unsigned_t = typename to_unsigned<T>::type;

}  // namespace internal

}  // namespace atcoder

#endif  // ATCODER_INTERNAL_TYPE_TRAITS_HPP

namespace atcoder {

namespace internal {

struct modint_base {};
struct static_modint_base : modint_base {};

template <class T> using is_modint = std::is_base_of<modint_base, T>;
template <class T> using is_modint_t = std::enable_if_t<is_modint<T>::value>;

}  // namespace internal

template <int m, std::enable_if_t<(1 <= m)>* = nullptr>
struct static_modint : internal::static_modint_base {
    using mint = static_modint;

  public:
    static constexpr int mod() { return m; }
    static mint raw(int v) {
        mint x;
        x._v = v;
        return x;
    }

    static_modint() : _v(0) {}
    template <class T, internal::is_signed_int_t<T>* = nullptr>
    static_modint(T v) {
        long long x = (long long)(v % (long long)(umod()));
        if (x < 0) x += umod();
        _v = (unsigned int)(x);
    }
    template <class T, internal::is_unsigned_int_t<T>* = nullptr>
    static_modint(T v) {
        _v = (unsigned int)(v % umod());
    }

    int val() const { return _v; }

    mint& operator++() {
        _v++;
        if (_v == umod()) _v = 0;
        return *this;
    }
    mint& operator--() {
        if (_v == 0) _v = umod();
        _v--;
        return *this;
    }
    mint operator++(int) {
        mint result = *this;
        ++*this;
        return result;
    }
    mint operator--(int) {
        mint result = *this;
        --*this;
        return result;
    }

    mint& operator+=(const mint& rhs) {
        _v += rhs._v;
        if (_v >= umod()) _v -= umod();
        return *this;
    }
    mint& operator-=(const mint& rhs) {
        _v -= rhs._v;
        if (_v >= umod()) _v += umod();
        return *this;
    }
    mint& operator*=(const mint& rhs) {
        unsigned long long z = _v;
        z *= rhs._v;
        _v = (unsigned int)(z % umod());
        return *this;
    }
    mint& operator/=(const mint& rhs) { return *this = *this * rhs.inv(); }

    mint operator+() const { return *this; }
    mint operator-() const { return mint() - *this; }

    mint pow(long long n) const {
        assert(0 <= n);
        mint x = *this, r = 1;
        while (n) {
            if (n & 1) r *= x;
            x *= x;
            n >>= 1;
        }
        return r;
    }
    mint inv() const {
        if (prime) {
            assert(_v);
            return pow(umod() - 2);
        } else {
            auto eg = internal::inv_gcd(_v, m);
            assert(eg.first == 1);
            return eg.second;
        }
    }

    friend mint operator+(const mint& lhs, const mint& rhs) {
        return mint(lhs) += rhs;
    }
    friend mint operator-(const mint& lhs, const mint& rhs) {
        return mint(lhs) -= rhs;
    }
    friend mint operator*(const mint& lhs, const mint& rhs) {
        return mint(lhs) *= rhs;
    }
    friend mint operator/(const mint& lhs, const mint& rhs) {
        return mint(lhs) /= rhs;
    }
    friend bool operator==(const mint& lhs, const mint& rhs) {
        return lhs._v == rhs._v;
    }
    friend bool operator!=(const mint& lhs, const mint& rhs) {
        return lhs._v != rhs._v;
    }

  private:
    unsigned int _v;
    static constexpr unsigned int umod() { return m; }
    static constexpr bool prime = internal::is_prime<m>;
};

template <int id> struct dynamic_modint : internal::modint_base {
    using mint = dynamic_modint;

  public:
    static int mod() { return (int)(bt.umod()); }
    static void set_mod(int m) {
        assert(1 <= m);
        bt = internal::barrett(m);
    }
    static mint raw(int v) {
        mint x;
        x._v = v;
        return x;
    }

    dynamic_modint() : _v(0) {}
    template <class T, internal::is_signed_int_t<T>* = nullptr>
    dynamic_modint(T v) {
        long long x = (long long)(v % (long long)(mod()));
        if (x < 0) x += mod();
        _v = (unsigned int)(x);
    }
    template <class T, internal::is_unsigned_int_t<T>* = nullptr>
    dynamic_modint(T v) {
        _v = (unsigned int)(v % mod());
    }

    int val() const { return _v; }

    mint& operator++() {
        _v++;
        if (_v == umod()) _v = 0;
        return *this;
    }
    mint& operator--() {
        if (_v == 0) _v = umod();
        _v--;
        return *this;
    }
    mint operator++(int) {
        mint result = *this;
        ++*this;
        return result;
    }
    mint operator--(int) {
        mint result = *this;
        --*this;
        return result;
    }

    mint& operator+=(const mint& rhs) {
        _v += rhs._v;
        if (_v >= umod()) _v -= umod();
        return *this;
    }
    mint& operator-=(const mint& rhs) {
        _v += mod() - rhs._v;
        if (_v >= umod()) _v -= umod();
        return *this;
    }
    mint& operator*=(const mint& rhs) {
        _v = bt.mul(_v, rhs._v);
        return *this;
    }
    mint& operator/=(const mint& rhs) { return *this = *this * rhs.inv(); }

    mint operator+() const { return *this; }
    mint operator-() const { return mint() - *this; }

    mint pow(long long n) const {
        assert(0 <= n);
        mint x = *this, r = 1;
        while (n) {
            if (n & 1) r *= x;
            x *= x;
            n >>= 1;
        }
        return r;
    }
    mint inv() const {
        auto eg = internal::inv_gcd(_v, mod());
        assert(eg.first == 1);
        return eg.second;
    }

    friend mint operator+(const mint& lhs, const mint& rhs) {
        return mint(lhs) += rhs;
    }
    friend mint operator-(const mint& lhs, const mint& rhs) {
        return mint(lhs) -= rhs;
    }
    friend mint operator*(const mint& lhs, const mint& rhs) {
        return mint(lhs) *= rhs;
    }
    friend mint operator/(const mint& lhs, const mint& rhs) {
        return mint(lhs) /= rhs;
    }
    friend bool operator==(const mint& lhs, const mint& rhs) {
        return lhs._v == rhs._v;
    }
    friend bool operator!=(const mint& lhs, const mint& rhs) {
        return lhs._v != rhs._v;
    }

  private:
    unsigned int _v;
    static internal::barrett bt;
    static unsigned int umod() { return bt.umod(); }
};
template <int id> internal::barrett dynamic_modint<id>::bt(998244353);

using modint998244353 = static_modint<998244353>;
using modint1000000007 = static_modint<1000000007>;
using modint = dynamic_modint<-1>;

namespace internal {

template <class T>
using is_static_modint = std::is_base_of<internal::static_modint_base, T>;

template <class T>
using is_static_modint_t = std::enable_if_t<is_static_modint<T>::value>;

template <class> struct is_dynamic_modint : public std::false_type {};
template <int id>
struct is_dynamic_modint<dynamic_modint<id>> : public std::true_type {};

template <class T>
using is_dynamic_modint_t = std::enable_if_t<is_dynamic_modint<T>::value>;

}  // namespace internal

}  // namespace atcoder

#endif  // ATCODER_MODINT_HPP

using mint = atcoder::modint;

// suisen/library/sequence/stirling_number1_small_prime_mod.hpp
#ifndef SUISEN_STIRLING_NUMBER1_SMALL_P
#define SUISEN_STIRLING_NUMBER1_SMALL_P

// suisen/library/sequence/stirling_number1.hpp
#ifndef SUISEN_STIRLING_NUMBER_1
#define SUISEN_STIRLING_NUMBER_1

#include <algorithm>

// suisen/library/math/inv_mods.hpp
#ifndef SUISEN_INV_MOD
#define SUISEN_INV_MOD

#include <vector>

namespace suisen {
    template <typename mint>
    class inv_mods {
    public:
        inv_mods() = default;
        inv_mods(int n) { ensure(n); }
        const mint& operator[](int i) const {
            ensure(i);
            return invs[i];
        }
        static void ensure(int n) {
            int sz = invs.size();
            if (sz < 2) invs = { 0, 1 }, sz = 2;
            if (sz < n + 1) {
                invs.resize(n + 1);
                for (int i = sz; i <= n; ++i) invs[i] = mint(mod - mod / i) * invs[mod % i];
            }
        }
    private:
        static std::vector<mint> invs;
        static constexpr int mod = mint::mod();
    };
    template <typename mint>
    std::vector<mint> inv_mods<mint>::invs{};

    template <typename mint>
    std::vector<mint> get_invs(const std::vector<mint>& vs) {
        const int n = vs.size();

        mint p = 1;
        for (auto& e : vs) {
            p *= e;
            assert(e != 0);
        }
        mint ip = p.inv();

        std::vector<mint> rp(n + 1);
        rp[n] = 1;
        for (int i = n - 1; i >= 0; --i) {
            rp[i] = rp[i + 1] * vs[i];
        }
        std::vector<mint> res(n);
        for (int i = 0; i < n; ++i) {
            res[i] = ip * rp[i + 1];
            ip *= vs[i];
        }
        return res;
    }
}

#endif // SUISEN_INV_MOD

// suisen/library/math/factorial.hpp
#ifndef SUISEN_FACTORIAL
#define SUISEN_FACTORIAL

#include <cassert>
#include <vector>

namespace suisen {
    template <typename T, typename U = T>
    struct factorial {
        factorial() = default;
        factorial(int n) { ensure(n); }

        static void ensure(const int n) {
            int sz = _fac.size();
            if (n + 1 <= sz) return;
            int new_size = std::max(n + 1, sz * 2);
            _fac.resize(new_size), _fac_inv.resize(new_size);
            for (int i = sz; i < new_size; ++i) _fac[i] = _fac[i - 1] * i;
            _fac_inv[new_size - 1] = U(1) / _fac[new_size - 1];
            for (int i = new_size - 1; i > sz; --i) _fac_inv[i - 1] = _fac_inv[i] * i;
        }

        T fac(const int i) {
            ensure(i);
            return _fac[i];
        }
        T operator()(int i) {
            return fac(i);
        }
        U fac_inv(const int i) {
            ensure(i);
            return _fac_inv[i];
        }
        U binom(const int n, const int r) {
            if (n < 0 or r < 0 or n < r) return 0;
            ensure(n);
            return _fac[n] * _fac_inv[r] * _fac_inv[n - r];
        }
        template <typename ...Ds, std::enable_if_t<std::conjunction_v<std::is_integral<Ds>...>, std::nullptr_t> = nullptr>
        U polynom(const int n, const Ds& ...ds) {
            if (n < 0) return 0;
            ensure(n);
            int sumd = 0;
            U res = _fac[n];
            for (int d : { ds... }) {
                if (d < 0 or d > n) return 0;
                sumd += d;
                res *= _fac_inv[d];
            }
            if (sumd > n) return 0;
            res *= _fac_inv[n - sumd];
            return res;
        }
        U perm(const int n, const int r) {
            if (n < 0 or r < 0 or n < r) return 0;
            ensure(n);
            return _fac[n] * _fac_inv[n - r];
        }
    private:
        static std::vector<T> _fac;
        static std::vector<U> _fac_inv;
    };
    template <typename T, typename U>
    std::vector<T> factorial<T, U>::_fac{ 1 };
    template <typename T, typename U>
    std::vector<U> factorial<T, U>::_fac_inv{ 1 };
} // namespace suisen

#endif // SUISEN_FACTORIAL

namespace suisen {
    /**
     * return:
     *   vector<mint> v s.t. v[i] = S1[n,n-i] for i=0,...,k (unsigned)
     * constraints:
     *   0 <= n <= 10^6
     */
    template <typename FPSType>
    std::vector<typename FPSType::value_type> stirling_number1_reversed(int n) {
        using mint = typename FPSType::value_type;
        factorial<mint> fac(n);
        int l = 0;
        while ((n >> l) != 0) ++l;
        FPSType a{ 1 };
        int m = 0;
        while (l-- > 0) {
            FPSType f(m + 1), g(m + 1);
            mint powm = 1;
            for (int i = 0; i <= m; ++i, powm *= m) {
                f[i] = powm * fac.fac_inv(i);
                g[i] = a[i] * fac.fac(m - i);
            }
            f *= g, f.cut(m + 1);
            for (int i = 0; i <= m; ++i) f[i] *= fac.fac_inv(m - i);
            a *= f, m *= 2, a.cut(m + 1);
            if ((n >> l) & 1) {
                a.push_back(0);
                for (int i = m; i > 0; --i) a[i] += m * a[i - 1];
                ++m;
            }
        }
        return a;
    }
    template <typename FPSType>
    std::vector<typename FPSType::value_type> stirling_number1(int n) {
        std::vector<typename FPSType::value_type> a(stirling_number1_reversed<FPSType>(n));
        std::reverse(a.begin(), a.end());
        return a;
    }
    /**
     * return:
     *   vector<mint> v s.t. v[i] = S1[n,n-i] for i=0,...,k, where S1 is the stirling number of the first kind (unsigned).
     * constraints:
     * - 0 <= n <= 10^18
     * - 0 <= k <= 5000
     * - k < mod
     */
    template <typename mint>
    std::vector<mint> stirling_number1_reversed(const long long n, const int k) {
        inv_mods<mint> invs(k + 1);
        std::vector<mint> a(k + 1, 0);
        a[0] = 1;
        int l = 0;
        while (n >> l) ++l;
        mint m = 0;
        while (l-- > 0) {
            std::vector<mint> b(k + 1, 0);
            for (int j = 0; j <= k; ++j) {
                mint tmp = 1;
                for (int i = j; i <= k; ++i) {
                    b[i] += a[j] * tmp;
                    tmp *= (m - i) * invs[i - j + 1] * m;
                }
            }
            for (int i = k + 1; i-- > 0;) {
                mint sum = 0;
                for (int j = 0; j <= i; ++j) sum += a[j] * b[i - j];
                a[i] = sum;
            }
            m *= 2;
            if ((n >> l) & 1) {
                for (int i = k; i > 0; --i) a[i] += m * a[i - 1];
                ++m;
            }
        }
        return a;
    }
    template <typename mint>
    std::vector<std::vector<mint>> stirling_number1_table(int n) {
        std::vector dp(n + 1, std::vector<mint>{});
        for (int i = 0; i <= n; ++i) {
            dp[i].resize(i + 1);
            dp[i][0] = 0, dp[i][i] = 1;
            for (int j = 1; j < i; ++j) dp[i][j] = dp[i - 1][j - 1] + (i - 1) * dp[i - 1][j];
        }
        return dp;
    }
} // namespace suisen

#endif // SUISEN_STIRLING_NUMBER_1

// suisen/library/sequence/binomial_coefficient_small_prime_mod.hpp
#ifndef SUISEN_BINOMIAL_COEFFICIENT_SMALL_P
#define SUISEN_BINOMIAL_COEFFICIENT_SMALL_P

namespace suisen {
    template <typename mint>
    struct BinomialCoefficientSmallPrimeMod {
        mint operator()(long long n, long long r) const {
            return binom(n, r);
        }
        static mint binom(long long n, long long r) {
            factorial<mint> fac(mint::mod() - 1);

            if (r < 0 or n < r) return 0;
            r = std::min(r, n - r);
            // Lucas's theorem
            mint res = 1;
            while (r) {
                int ni = n % mint::mod(), ri = r % mint::mod();
                if (ni < ri) return 0;
                res *= fac.binom(ni, ri);
                n = n / mint::mod(), r = r / mint::mod();
            }
            return res;
        }
    };
} // namespace suisen

#endif // SUISEN_BINOMIAL_COEFFICIENT_SMALL_P

namespace suisen {
    template <typename mint>
    struct StirlingNumber1SmallPrimeMod {
        mint operator()(long long n, long long k) const {
            return s1(n, k);
        }
        static mint s1(long long n, long long k) {
            static const std::vector<std::vector<mint>> table = stirling_number1_table<mint>(mint::mod() - 1);
            static const BinomialCoefficientSmallPrimeMod<mint> binom{};
            static const int p = mint::mod();
            if (k < 0 or n < k) return 0;
            long long a = n / p, b = n % p;
            if (k < a) return 0;
            long long c = (k - a) / (p - 1), d = (k - a) % (p - 1);
            return ((a - c) & 1 ? -1 : 1) * (b == p - 1 and d == 0 ? -binom(a, c - 1) : d <= b ? table[b][d] * binom(a, c): 0);
        }
    };
} // namespace suisen

#endif // SUISEN_STIRLING_NUMBER1_SMALL_P

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t, p;
    std::cin >> t >> p;

    mint::set_mod(p);

    suisen::StirlingNumber1SmallPrimeMod<mint> s1;

    for (int i = 0; i < t; ++i) {
        long long n, k;
        std::cin >> n >> k;
        std::cout << (((n - k) & 1 ? -1 : 1) * s1(n, k)).val() << '\n';
    }

    return 0;
}
