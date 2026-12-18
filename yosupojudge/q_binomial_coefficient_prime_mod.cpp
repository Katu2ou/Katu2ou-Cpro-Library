/*
  <$q$-Binomial Coefficient (Prime Mod)>
    素数 m と q を固定して Gaussian 二項係数を求める．n は m 未満とする．
    q 整数 [d] が初めて 0 になる d で添字を分解し，q-Lucas の定理で通常の二項係数に帰着する．
    法を設定後，QBinomial(q,最大 n) で O(N) の前計算を行う．choose(n,k) は O(1)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/modint.cpp
    https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod

    [関数の引数と返り値]
      main() → int  各質問のガウス二項係数を出力する．正常終了時は 0．

    acl::static_modint
      mod() → int  現在の法．
      raw(int v) → mint  既に [0,法) にある v から剰余を取らずに作る値．
      static_modint()  既定の初期状態を作る．
      static_modint(T v)  指定した整数から剰余類を作る．
      val() → unsigned int  通常の整数表示に戻した非負の剰余．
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

    acl::dynamic_modint
      mod() → int  現在の法．
      set_mod(int m) → void  法を設定する．変更前の値は再利用しない．
      raw(int v) → mint  既に [0,法) にある v から剰余を取らずに作る値．
      dynamic_modint()  既定の初期状態を作る．
      dynamic_modint(T v)  指定した整数から剰余類を作る．
      val() → unsigned int  通常の整数表示に戻した非負の剰余．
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

    QBinomial
      QBinomial(mint q, int n)  q と上限 n を指定し，ガウス二項係数の計算を準備する．
      choose(int n, int k) → mint  設定した q でのガウス二項係数 [n,k]_q．

    acl::internal
      safe_mod(long long x, long long m) → long long  x mod m を [0,m) に正規化した値．
      pow_mod_constexpr(long long x, long long n, int m) → long long  x^n mod m．
      is_prime_constexpr(int n) → bool  n が素数か．
      inv_gcd(long long a, long long b) → pair<long long, long long>
        g=gcd(a,b) と ax≡g (mod b) を満たす 0≤x<b/g の組 (g,x)．
      primitive_root_constexpr(int m) → int  素数 m を法とする原始根．
      floor_sum_unsigned(unsigned long long n, unsigned long long m, unsigned long long a, unsigned long long b) → unsigned long long
        0≤i<n について ⌊(ai+b)/m⌋ を符号なしで合計した値．

    acl::internal::barrett
      barrett(unsigned int m)  法 m と高速除算の補助定数を保存する．
      umod() → unsigned int  現在の法．
      mul(unsigned int a, unsigned int b) → unsigned int  ab を法で割った余り．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


namespace acl {
/*
  <MinCostFlow>
    -

    [実装/関数]
        - using mint = atcoder::modint998244353
        - using mint = atcoder::modint1000000007
        - using mint = atcoder::modint
        (typedef atcoder::modint mint などでもよい)
        - using mint = static_modint<1000000009>
            : 他のmodが与えられた時

        - using mint0 = dynamic_modint<0>
        - using mint1 = dynamic_modint<1>
            : 複数modを使いたい時

        - modint x()
        - modint x<T>(T y)
            : yのmodをとってxに格納
        - atcoder::modint::set_mod(int m)
            : modを設定する
            (1<=m<=2*10^9+1000)
        - int modint::mod()
            : modを返す
        - int x.val()
            : xに格納されている値を返す
        - modint x.pow(ll n)
            : x^n を返す
            (0<=n)
        - modint x.inv()
            : xy=1 なるyを返す
        - modint atcoder::modint::raw(int x)
            : xに対してmodを取らずにmodint(x)を返す
                mint(x)と書くと%x演算が発生するので，こっちの方が早い

    [計算時間]


    [備考]


    [参照]
        -

    [verified at]
        -

    [使用例]


*/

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

        // @param m `1 <= m < 2^31`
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
            unsigned int v = (unsigned int)(z - x * _m);
            if (_m <= v) v += _m;
            return v;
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
 // namespace atcoder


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

        unsigned int val() const { return _v; }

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

        unsigned int val() const { return _v; }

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


} // namespace acl


using mint = acl::modint;
struct QBinomial {
    int d;
    vector<mint> f, fi, g, gi;
    QBinomial(mint q, int n) : d(n + 1), f(1, 1) {
        mint a = 0;
        for (int i = 1; i <= n; i++) {
            a = a * q + 1;
            if (!a.val()) {
                d = i;
                break;
            }
            f.push_back(f.back() * a);
        }
        fi.resize(d);
        fi.back() = f.back().inv();
        a = 0;
        vector<mint> numbers(d);
        for (int i = 1; i < d; i++) {
            a = a * q + 1;
            numbers[i] = a;
        }
        for (int i = d - 1; i >= 1; i--) fi[i - 1] = fi[i] * numbers[i];
        g.resize(n / d + 1, 1);
        gi.resize(n / d + 1);
        for (int i = 1; i <= n / d; i++) g[i] = g[i - 1] * i;
        gi.back() = g.back().inv();
        for (int i = n / d; i > 0; i--) gi[i - 1] = gi[i] * i;
    }
    mint choose(int n, int k) const {
        if (k < 0 || k > n || k % d > n % d) return 0;
        return g[n / d] * gi[k / d] * gi[n / d - k / d] * f[n % d] * fi[k % d] * fi[n % d - k % d];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t, m, q;
    cin >> t >> m >> q;
    mint::set_mod(m);
    vector<pair<int, int>> queries(t);
    int lim = 0;
    for (auto& [n, k] : queries) {
        cin >> n >> k;
        lim = max(lim, n);
    }
    QBinomial table(q, lim);
    for (auto [n, k] : queries) cout << table.choose(n, k).val() << '\n';
}
