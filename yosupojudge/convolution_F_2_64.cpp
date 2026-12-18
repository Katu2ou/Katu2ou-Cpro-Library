/*
  <Convolution ($\mathbb{F}_{2^{64}}$)>
    二元体の 64 次拡大体上で加法 FFT を用いて多項式を乗算する．
    体の加算は XOR，乗算は繰り上がりなしの積を既約多項式で割った余りである．

    [利用方法]
    conv::convolve(a,b) は Field_64::Field の配列を受け取り，係数列を返す．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    専用命令のない環境向けにシフトと XOR による乗算を追加した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/convolution/convolution_F_2_64/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/convolution_F_2_64

    [関数の引数と返り値]
      main() → int  2^64 元体上での多項式積の係数列を出力する．正常終了時は 0．

    my::span
      span()  既定の初期状態を作る．
      span(T* beg, T* end)  連続領域を複製せずに参照する．
      span(T* beg, size_t cnt)  連続領域を複製せずに参照する．
      span(vector<T>& vec)  連続領域を複製せずに参照する．
      span(typename vector<T>::iterator beg, typename vector<T>::iterator end)  連続領域を複製せずに参照する．
      subspan(size_t beg, size_t cnt = 1e18) → span  beg から cnt 要素を参照する部分範囲．
      operator[](size_t ind) → T&  指定位置の要素．
      begin() → T*  先頭を指すイテレータ．
      end() → T*  末尾の次を指すイテレータ．
      size() → size_t  要素数．

    Field_64
      clmul_vec(u64 a, u64 b) → __m128i  ビット列 a,b を F₂ 多項式とみなした繰り上がりなしの積．
      clmul(u64 a, u64 b) → u128  ビット列 a,b を F₂ 多項式とみなした繰り上がりなしの積．
      clmul_constexpr(u64 a, u64 b) → u128  ビット列 a,b を F₂ 多項式とみなした繰り上がりなしの積．
      lg_u128(u128 val) → int  ビット多項式 val の次数．
      take_mod(u128 val, u128 mod) → u128  val を多項式 mod で割った余り．
      pow_mod(u128 b, u128 exp, u128 mod) → u128  b^exp を多項式 mod で割った余り．
      poly_gcd(u128 a, u128 b) → u128  F₂ 多項式 a,b の最大公約多項式．
      is_irreducible_naive(u128 mod) → bool  多項式 mod が F₂ 上で既約か．
      is_irreducible(u128 mod) → bool  多項式 mod が F₂ 上で既約か．
      get(int k)（is_irreducible 内） → auto  x^(2^k)−x を mod で割った余り．
      find_irreducible_poly(int deg) → u128  次数 deg の既約多項式のビット表現．

    Field_64::aux
      pow(int exp) → auto  指定指数 exp に対するべき乗．

    Field_64::Field
      reduce(u128 val) → u64  val を定義多項式で還元したビット列．
      Field(u64 val, int)  ビット列 val を体の元として格納する．
      Field()  既定の初期状態を作る．
      Field(u64 val)  ビット列 val を体の元として格納する．
      n(int64_t n) → Field  整数 n を標数 2 の体に写した値．
      power(u64 exp) → Field  体の元の exp 乗．
      inverse() → Field  非零元の乗法逆元．
      get() → u64  体の元の 64 bit 表現．
      operator-() → Field  符号を反転した値．
      operator+= / operator-= / operator*=(const Field& other) → Field&  左辺を更新してその参照を返す．
      operator+ / operator- / operator*(Field a, Field b) → Field  標数 2 の有限体上の演算結果．
      operator== / operator!=(const Field& other) → bool  左右の値を比較した真偽値．

    conv
      convolve_naive(const vector<R>& a, const vector<R>& b) → vector<R>  F₂ の拡大体上での a,b の積の係数列．
      gen(vector<F> bs) → vector<F>  基底 bs の部分集合和の列．
      taylor(span<F> f) → void  f の係数を Taylor 展開用に並べ替える．
      fft(span<F> f) → void  配列 f に加法 FFT またはその逆変換を施す．
      convolve(vector<F> a, vector<F> b) → vector<F>  F₂ の拡大体上での a,b の積の係数列．

    conv::FFT::Data
      init() → void  変換に使う定数表を初期化する．

    conv::FFT
      prepare(int lg) → void  長さ 2^lg の変換に必要な表を用意する．
*/

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <random>
#include <type_traits>
#include <vector>
// #include <span>

// #pragma once

namespace my {

template <typename T>
class span {
   public:
    span() : m_ptr(nullptr), m_size(0) { ; }
    span(T* beg, T* end) : m_ptr(beg), m_size(end - beg) { ; }
    span(T* beg, size_t cnt) : m_ptr(beg), m_size(cnt) { ; }
    span(std::vector<T>& vec) : span(vec.data(), vec.size()) { ; }

    span(typename std::vector<T>::iterator beg, typename std::vector<T>::iterator end) : m_ptr(0), m_size(0) {
        if (beg != end) {
            m_ptr = &*beg, m_size = end - beg;
        }
    }

    span subspan(size_t beg, size_t cnt = 1e18) const {
        return span(m_ptr + beg, m_ptr + std::min(beg + cnt, m_size));
    }

    T& operator[](size_t ind) const { return m_ptr[ind]; }
    T* begin() const { return m_ptr; }
    T* end() const { return m_ptr + m_size; }

    size_t size() const { return m_size; }

   private:
    T* m_ptr;
    size_t m_size;
};

};  // namespace my

using my::span;

namespace Field_64 {

using u64 = uint64_t;

#ifdef __x86_64__

using u128 = __uint128_t;

#pragma GCC target("pclmul")
#include <immintrin.h>

__m128i clmul_vec(u64 a, u64 b) {
    __m128i tmp = _mm_clmulepi64_si128(_mm_cvtsi64_si128(a), _mm_cvtsi64_si128(b), 0);
    return tmp;
}

u128 clmul(u64 a, u64 b) {
    __m128i tmp = clmul_vec(a, b);
    u128 res;
    memcpy(&res, &tmp, 16);
    return res;
}

#elif defined(__ARM_FEATURE_CRYPTO)

#include <arm_neon.h>

using u128 = poly128_t;

u128 clmul(u64 a, u64 b) {
    auto tmp = vmull_p64(a, b);
    u128 res;
    memcpy(&res, &tmp, 16);
    return res;
}

#else
using u128 = __uint128_t;
u128 clmul(u64 a, u64 b) {
    u128 res = 0;
    while (a) {
        res ^= u128(b) << __builtin_ctzll(a);
        a &= a - 1;
    }
    return res;
}
#endif

constexpr u128 clmul_constexpr(u64 a, u64 b) {
    u128 res = 0;
    for (int i = 0; i < 64; i++) {
        if (a >> i & 1) {
            res ^= u128(b) << i;
        }
    }
    return res;
}

int lg_u128(u128 val) {
    u64 a = val, b = val >> 64;
    return b ? 64 + (63 - __builtin_clzll(b)) : (a ? 63 - __builtin_clzll(a) : -1);
}

u128 take_mod(u128 val, u128 mod) {
    int lg = lg_u128(mod);
    for (int i = lg_u128(val); i >= lg; i = lg_u128(val)) {
        val ^= mod << (i - lg);
    }
    return val;
}

u128 pow_mod(u128 b, u128 exp, u128 mod) {
    assert(lg_u128(mod) <= 64);
    u128 r = 1;
    for (; exp; exp >>= 1) {
        if (exp & 1) {
            r = take_mod(clmul(r, b), mod);
        }
        b = take_mod(clmul(b, b), mod);
    }
    return r;
}

u128 poly_gcd(u128 a, u128 b) {
    while (b) {
        a = take_mod(a, b), std::swap(a, b);
    }
    return a;
}

bool is_irreducible_naive(u128 mod) {
    int lg = lg_u128(mod);
    for (u128 i = 2; i < (u128(1) << (lg / 2 + 1)) && i < mod; i++) {
        if (take_mod(mod, i) == 0) {
            return false;
        }
    }
    return true;
}

bool is_irreducible(u128 mod) {
    const int n = lg_u128(mod);
    auto get = [&](int k) {
        return take_mod(pow_mod(2, u128(1) << k, mod) ^ 2, mod);
    };
    bool result = true;
    if (poly_gcd(get(n), mod) != mod) {
        result = false;
    } else {
        for (int i = 1; i < n; i++) {
            if (n % i == 0 && poly_gcd(get(i), mod) != 1) {
                result = false;
                break;
            }
        }
    }
    // if (result != is_irreducible_naive(mod)) {
    //     std::cerr << result << " " << (u64)mod << "\n";
    // }
    // assert(result == is_irreducible_naive(mod));
    return result;
}

// std::mt19937_64 rnd_64;

u128 find_irreducible_poly(int deg) {
    // while (true) {
    //     u128 mod = rnd_64() | u128(rnd_64()) << 64;
    //     mod >>= 127 - deg;
    //     mod |= u128(1) << deg;
    //     if (is_irreducible(mod)) {
    //         return mod;
    //     }
    // }
    for (u128 mod = u128(1) << deg; (mod >> (deg + 1)) == 0; mod++) {
        if (is_irreducible(mod)) {
            return mod;
        }
    }
    assert(false);
}

namespace aux {
static constexpr u128 mod = 0b11011 | u128(1) << 64;

static constexpr u64 inv = [] {
    auto clmul = clmul_constexpr;
    u64 a = 1;
    for (int i = 0; i < 6; i++) {
        a = clmul(a, clmul(a, (u64)mod));
    }
    return a;
}();
static constexpr auto pow = [](int exp) {
    u128 r = 1;
    for (int i = 0; i < exp; i++) {
        r <<= 1;
        if (r >> 64 & 1) {
            r ^= mod;
        }
    }
    return (u64)r;
};

// static constexpr u64 r = pow(64);
static constexpr u64 r2 = pow(128);

static_assert((u64)clmul_constexpr(u64(mod), inv) == 1);

}  // namespace aux

using namespace aux;

struct Field {
   public:
    static u64 reduce(u128 val) {
        u64 f = clmul(val, inv);
        // return (val ^ clmul(f, (u64)mod) ^ u128(f) << 64) >> 64;
        return val >> 64 ^ clmul(f, (u64)mod) >> 64 ^ f;
    }

    // private:
   public:
    u64 val;

   public:
    Field(u64 val, int) : val(val) { ; }

   public:
    explicit Field() : val(0) { ; }
    explicit Field(u64 val) : val(reduce(clmul(val, r2))) { ; }

    static Field n(int64_t n) { return Field(n & 1); }

    Field operator-() const { return Field() - *this; }
    Field& operator+=(const Field& other) { return val ^= other.val, *this; }
    Field& operator-=(const Field& other) { return val ^= other.val, *this; }
    Field& operator*=(const Field& other) {
        val = reduce(clmul(val, other.val));
        return *this;
    }

    friend Field operator+(Field a, Field b) { return a += b; }
    friend Field operator-(Field a, Field b) { return a -= b; }
    friend Field operator*(Field a, Field b) { return a *= b; }

    Field power(u64 exp) const {
        Field r = n(1);
        Field b = *this;
        for (; exp; exp >>= 1) {
            if (exp & 1) r *= b;
            b *= b;
        }
        return r;
    }

    Field inverse() const {
        Field res = power(~u64() - 1);
        assert(res * *this == n(1));
        return res;
    }

    // u64 get() const { return val; }
    u64 get() const { return reduce(val); }

    bool operator==(const Field& other) const { return val == other.val; }
    bool operator!=(const Field& other) const { return val != other.val; }

    // friend std::ostream& operator<<(std::ostream& out, const Field& val) { return out << val.val; }
};

};  // namespace Field_64

namespace conv {

using F = Field_64::Field;

template <typename R>
std::vector<R> convolve_naive(const std::vector<R>& a, const std::vector<R>& b) {
    if (a.empty() || b.empty()) {
        return {};
    }
    using namespace Field_64;
    // if constexpr (std::is_same_v<R, Field>) {
    //     size_t sz = a.size() + b.size() - 1;
    //     __m128i* ptr = (__m128i*)_mm_malloc(16 * sz, 16);
    //     memset(ptr, 0, 16 * sz);

    //     for (size_t i = 0; i < a.size(); i++) {
    //         for (size_t j = 0; j < b.size(); j++) {
    //             ptr[i + j] ^= clmul_vec(a[i].val, b[j].val);
    //         }
    //     }

    //     std::vector<R> c(sz);
    //     for (size_t i = 0; i < sz; i++) {
    //         c[i] = R(R::reduce((u128)ptr[i]), 0);
    //     }
    //     _mm_free(ptr);
    //     return c;
    // }
    std::vector<R> c(a.size() + b.size() - 1);
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < b.size(); j++) {
            c[i + j] += a[i] * b[j];
        }
    }
    return c;
}

std::vector<F> gen(std::vector<F> bs) {
    int lg = bs.size();
    std::vector<F> G(1 << lg);
    G[0] = F();
    for (int k = 0; k < lg; k++) {
        for (int i = 0; i < (1 << k); i++) {
            G[(1 << k) + i] = G[i] + bs[k];
        }
    }
    return G;
}

struct FFT {
    struct Data {
        std::vector<F> bt, gm, dt;
        std::vector<F> G;

        std::vector<F> pw, pw_inv;

        F bt_m_inv;

        mutable std::vector<F> aux;

        void init() {
            int lg = bt.size();

            aux.resize(1 << lg);

            F b = bt.back(), b_inv = bt.back().inverse();

            gm.assign(lg - 1, F());
            for (int i = 0; i < lg - 1; i++) {
                gm[i] = bt[i] * b_inv;
            }
            dt.assign(lg - 1, F());
            for (int i = 0; i < lg - 1; i++) {
                dt[i] = gm[i] * gm[i] + gm[i];
            }

            G = gen(gm);

            pw.assign(1 << lg, F());
            pw_inv.assign(1 << lg, F());
            F x = F::n(1), y = F::n(1);
            for (int i = 0; i < (1 << lg); i++, x *= b, y *= b_inv) {
                pw[i] = x, pw_inv[i] = y;
            }
            bt_m_inv = b_inv;
        }
    };

    std::vector<Data> data;

    void prepare(int lg) {
        if ((int)data.size() > lg) {
            return;
        }

        // data.resize(lg + 1);
        // data[lg].bt.resize(lg);
        // for (int i = 0; i < lg; i++) {
        //     data[lg].bt[i] = F(1 << i);
        // }
        // for (int k = lg; k > 0; k--) {
        //     data[k].init();
        //     data[k - 1].bt = data[k].dt;
        // }
        // return;

        {
            std::mt19937_64 rnd;
            std::vector<F> vec;
            while ((int)vec.size() < lg) {
                vec.clear();
                for (F x = F(rnd()); x != F(); x = x * x + x) {
                    vec.push_back(x);
                }
            }
            vec.erase(vec.begin(), vec.begin() + (vec.size() - lg));

            data.resize(lg + 1);
            data[lg].bt = vec;

            for (int k = lg; k > 0; k--) {
                data[k].init();
                data[k - 1].bt = data[k].dt;
            }
        }
    }
};

FFT fft_aux;

template <bool inverse = false>
// __attribute__((optimize("O3")))
// __attribute__((optimize("O3"), target("avx2")))
void taylor(span<F> f) {
    for (size_t n = inverse ? 1 : f.size() / 4; inverse ? n * 4 <= f.size() : n >= 1; inverse ? n *= 2 : n /= 2) {
        for (size_t t = 0; t < f.size(); t += 4 * n) {
            for (size_t i = 0; i < n; i++) {
                F b = f[t + 1 * n + i], c = f[t + 2 * n + i], d = f[t + 3 * n + i];
                f[t + 1 * n + i] = (inverse ? b + c : b + c + d), f[t + 2 * n + i] = c + d;
            }
        }
    }
}

template <bool inverse = false>
void fft(span<F> f) {
    if (f.size() == 1) {
        return;
    }
    size_t n = f.size();

    // int lg = std::__lg(n);
    int lg = 31 - __builtin_clz(n);

    const FFT::Data& d = fft_aux.data[lg];

    // F bt_m_inv = d.bt_m_inv;
    const std::vector<F>& G = d.G;

    if (n == 2) {
        if (!inverse) {
            // f[1] = f[0] + f[1] * d.bt.back();
            f[1] = f[0] + f[1];
        } else {
            // f[1] = (f[0] + f[1]) * bt_m_inv;
            f[1] = f[0] + f[1];
        }
        return;
    }

    span<F> u(d.aux.begin(), d.aux.begin() + n / 2);
    span<F> v(d.aux.begin() + n / 2, d.aux.begin() + n);

    if (!inverse) {
        // if (d.bt.back() != F::n(1)) {
        //     for (size_t i = 0; i < n; i++) f[i] *= d.pw[i];
        // }

        taylor(f);

        for (size_t i = 0; i < n / 2; i++) {
            u[i] = f[2 * i], v[i] = f[2 * i + 1];
        }

        fft(u);
        fft(v);

        for (size_t i = 0; i < n / 2; i++) {
            F a = u[i] + G[i] * v[i];
            F b = a + v[i];

            f[i] = a, f[i + n / 2] = b;
        }
    } else {
        for (size_t i = 0; i < n / 2; i++) {
            F a = f[i], b = f[n / 2 + i];

            v[i] = a + b;
            u[i] = a + G[i] * v[i];
        }

        fft<true>(u);
        fft<true>(v);

        for (size_t i = 0; i < n / 2; i++) {
            f[2 * i] = u[i], f[2 * i + 1] = v[i];
        }

        taylor<true>(f);

        // if (d.bt.back() != F::n(1)) {
        //     for (size_t i = 0; i < n; i++) f[i] *= d.pw_inv[i];
        // }
    }
}

std::vector<F> convolve(std::vector<F> a, std::vector<F> b) {
    if (a.empty() || b.empty()) {
        return {};
    }

    size_t n = a.size(), m = b.size();
    int lg = 0;
    while ((1 << lg) < int64_t(n + m - 1)) lg++;

    if (int64_t(n * m) <= int64_t(1 << lg) * (lg + 1) * (lg + 1)) {
        return convolve_naive(a, b);
    }

    if (3 < lg && int64_t(n + m - 1) == (1 << (lg - 1)) + 1) {
        std::vector<F> dlt(m);
        for (size_t i = 0; i < m; i++) {
            dlt[i] = a.back() * b[i];
        }
        a.pop_back();
        std::vector<F> res = convolve(std::move(a), std::move(b));
        res.push_back(F());
        for (size_t i = 0; i < m; i++) {
            res[(n - 1) + i] += dlt[i];
        }
        return res;
    }

    fft_aux.prepare(lg);

    a.resize(1 << lg), b.resize(1 << lg);

    fft(a);
    fft(b);

    for (int i = 0; i < (1 << lg); i++) a[i] *= b[i];

    fft<true>(a);

    a.resize(n + m - 1);
    return a;
}

};  // namespace conv

using u64 = uint64_t;
using F = Field_64::Field;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    size_t n, m;
    std::cin >> n >> m;
    size_t k = n + m - 1;

    std::vector<F> a(n), b(m);
    for (auto& i : a) {
        u64 x;
        std::cin >> x;
        i = F(x);
    }
    for (auto& i : b) {
        u64 x;
        std::cin >> x;
        i = F(x);
    }

    std::vector<F> c = conv::convolve(a, b);
    assert(c.size() == k);

    for (size_t i = 0; i < k; i++) {
        std::cout << c[i].get() << " \n"[i + 1 == k];
    }

    return 0;
}

/*
                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

   TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

   1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

   2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

   3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

   4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

   5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

   6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

   7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

   8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

   9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

   END OF TERMS AND CONDITIONS

   APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

   Copyright 2024 Kohei Morita

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.
*/
