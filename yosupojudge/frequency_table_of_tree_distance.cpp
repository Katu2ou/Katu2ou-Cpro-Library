/*
  <Frequency Table of Tree Distance>
    木の重心分解と深さ別の個数の畳み込みを組み合わせ，距離ごとの頂点対の個数を求める．

    [利用方法]
    距離 1 から N−1 の順に，順序を区別しない個数を出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/tree/frequency_table_of_tree_distance/frequency_table_of_tree_distance.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/frequency_table_of_tree_distance

    [関数の引数と返り値]
      main() → int  各距離の無順序頂点対の数を出力する．正常終了時は 0．

    suisen::Graph::Edge
      operator int() → int  辺の行き先となる頂点番号．

    suisen::Graph::AdjacentList
      AdjacentList()  既定の初期状態を作る．
      size() → int  要素数．
      empty() → bool  空なら true．
      capacity() → int  確保済みの容量．
      operator[](int i) → value_type&  指定位置の要素．
      operator[](int i) → const value_type&  指定位置の要素．
      at(uint32_t i) → value_type&  添字 i の要素への参照．
      at(uint32_t i) → const value_type&  添字 i の要素への参照．
      data() → value_type*  隣接列の先頭へのポインタ．
      begin() → iterator  先頭を指すイテレータ．
      end() → iterator  末尾の次を指すイテレータ．
      cbegin() → const_iterator  先頭を指すイテレータ．
      cend() → const_iterator  末尾の次を指すイテレータ．
      rbegin() → reverse_iterator  末尾から読み始める逆イテレータ．
      rend() → reverse_iterator  先頭の手前を表す逆イテレータ．
      crbegin() → const_reverse_iterator  末尾から読み始める逆イテレータ．
      crend() → const_reverse_iterator  先頭の手前を表す逆イテレータ．
      erase(const_iterator pos) → void  指定位置またはイテレータ範囲の辺を削除する．
      erase(const_iterator first, const_iterator last) → void  指定位置またはイテレータ範囲の辺を削除する．
      pop_back() → void  末尾要素を取り除く．
      clear() → void  全要素を取り除く．
      back() → const value_type&  末尾要素．
      back() → value_type&  末尾要素．
      front() → const value_type&  先頭要素．
      front() → value_type&  先頭要素．
      push_back(const value_type& x) → void  末尾に要素を加える．
      emplace_back(Args &&...args) → void  引数から辺を構築して末尾に追加する．
      insert(const_iterator pos, const value_type& x) → void  pos の前に指定の辺を挿入する．
      insert(const_iterator pos, int num, const value_type& x) → void  pos の前に指定の辺を挿入する．
      insert(const_iterator pos, RandomAccessIterator first, RandomAccessIterator last) → void
        pos の前に指定の辺を挿入する．
      insert(const_iterator pos, initializer_list<value_type> il) → void  pos の前に指定の辺を挿入する．
      emplace(const_iterator pos, Args &&...args) → void  pos の前に指定の辺を挿入する．
      shift_back(iterator pos, int num = 1) → iterator  pos 以降を num 個分後ろに移して空いた位置を返す．

    suisen::Graph
      Graph()  既定の初期状態を作る．
      Graph(const int n, const vector<input_edge_type>& edges, GraphTag, vector<int> cap = {})
        指定されたグラフまたは辺リストを隣接リストに変換する．
      Graph(const vector<vector<edge_type>>& g)  指定されたグラフまたは辺リストを隣接リストに変換する．
      create_directed_graph(const int n, const vector<input_edge_type>& edges, const vector<int>& cap = {}) → Graph
        n 頂点と辺列 edges から作る有向グラフ．cap は領域の予約指定．
      create_undirected_graph(const int n, const vector<input_edge_type>& edges, const vector<int>& cap = {}) → Graph
        辺列を双方向に登録した n 頂点の無向グラフ．
      operator[](int i) → adjacent_list&  指定頂点の隣接リスト．
      operator[](int i) → const adjacent_list&  指定頂点の隣接リスト．
      size() → int  頂点数．
      shrink_to_fit() → void  各隣接リストの余分な領域を詰める．
      get_weight(const edge_type& edge) → weight_type_or_1  辺の重み．重みなしなら 1．
      reversed(const vector<int>& cap = {}) → Graph  全辺の向きを反転したグラフ．
      dfs_tree(int start = 0) → DFSTree  start を起点とする DFS 木の情報．
      make_edges(const vector<vector<edge_type>>& g) → vector<input_edge_type>  g から取り出した入力形式の辺列．
      make_edge(int i, const edge_type& e) → input_edge_type  始点 i と隣接要素 e を入力形式にした辺．

    suisen::GraphBuilder
      GraphBuilder(int n = 0)  指定された頂点数で辺のないグラフを作る．
      add_edge(const edge_type& edge) → void  辺 edge を登録する．
      emplace_edge(Args &&...args) → void  引数から辺を構築して追加する．
      add_edges(const EdgeContainer& edges) → void  辺列をまとめて追加する．
      build() → Graph<weight_type>  頂点数と辺列から構築したグラフ．内部の辺列は移動される．
      build_without_move() → Graph<weight_type>  内部の辺列を保持したまま構築したグラフ．
      build(const int n, const vector<edge_type>& edges) → Graph<weight_type>
        頂点数と辺列から構築したグラフ．内部の辺列は移動される．
      check_not_moved() → void  辺列がまだ移動されていないことを確認する．

    suisen::internal::CentroidDecomposition
      CentroidDecomposition(const graph_type& g)  グラフ g から重心分解の情報を作る．
      dct_parent(int i) → int  重心木での i の親．
      dct_depth(int i) → int  重心木での i の深さ．
      dct_size(int i) → int  i を重心に選んだ成分の大きさ．
      build() → void  木を重心で再帰分割して重心木を作る．

    suisen::internal::CentroidDecompositionUnweighted
      collect(int root, int root_val = 0) → vector<vector<pair<int, int>>>
        root から root_val を初期値としてたどった (頂点, 経路の値) を枝ごとにまとめた列．

    suisen::internal::CentroidDecompositionWeighted
      collect(int root, Op op, weight_type root_val) → vector<vector<pair<int, weight_type>>>
        root から root_val を初期値としてたどった (頂点, 経路の値) を枝ごとにまとめた列．

    suisen::Timer
      Timer()  既定の初期状態を作る．
      start() → void  計測の開始時刻を記録する．
      elapsed() → double  開始からの経過時間を TimeUnit で表した値．
      measure(Proc&& proc) → double  処理 proc を実行して測った経過時間．

    suisen
      frequency_table_of_tree_distance(const size_t n, const vector<pair<int, int>>& edges) → vector<long long>
        距離ごとの無順序頂点対の個数を並べた列．
      garner(mint1 x1, mint2 x2)（frequency_table_of_tree_distance 内） → long long
        2 つの法での剰余 x1,x2 を結合した整数値．

    atcoder::internal
      bit_ceil(unsigned int n) → unsigned int  n 以上の最小の 2 べき．
      countr_zero(unsigned int n) → int  非零整数の下位から連続する 0 の個数．
      countr_zero_constexpr(unsigned int n) → int  非零整数の下位から連続する 0 の個数．
      safe_mod(long long x, long long m) → long long  x mod m を [0,m) に正規化した値．
      pow_mod_constexpr(long long x, long long n, int m) → long long  x^n mod m．
      is_prime_constexpr(int n) → bool  n が素数か．
      inv_gcd(long long a, long long b) → pair<long long, long long>
        g=gcd(a,b) と ax≡g (mod b) を満たす 0≤x<b/g の組 (g,x)．
      primitive_root_constexpr(int m) → int  素数 m を法とする原始根．
      floor_sum_unsigned(unsigned long long n, unsigned long long m, unsigned long long a, unsigned long long b) → unsigned long long
        0≤i<n について ⌊(ai+b)/m⌋ を符号なしで合計した値．
      butterfly(vector<mint>& a) → void  係数列をその場で数論変換する．
      butterfly_inv(vector<mint>& a) → void  変換列をその場で逆変換する．長さによる除算は呼び出し側で行う．
      convolution_naive(const vector<mint>& a, const vector<mint>& b) → vector<mint>  係数を直接掛けて得る畳み込み．
      convolution_fft(vector<mint> a, vector<mint> b) → vector<mint>  高速変換による畳み込みの係数列．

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

    atcoder::internal::fft_info
      fft_info()  既定の初期状態を作る．

    atcoder
      convolution(vector<mint>&& a, vector<mint>&& b) → vector<mint>
        a と b の多項式積の係数列を指定した法で計算したもの．
      convolution(const vector<mint>& a, const vector<mint>& b) → vector<mint>
        a と b の多項式積の係数列を指定した法で計算したもの．
      convolution(const vector<T>& a, const vector<T>& b) → vector<T>
        a と b の多項式積の係数列を指定した法で計算したもの．
      convolution_ll(const vector<long long>& a, const vector<long long>& b) → vector<long long>
        a と b の整数畳み込み．各係数は long long に収まること．
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/tree/frequency_table_of_tree_distance.hpp
#ifndef SUISEN_FREQUENCY_TABLE_OF_TREE_DISTANCE
#define SUISEN_FREQUENCY_TABLE_OF_TREE_DISTANCE

#include <cmath>
#include <iostream>

// acl/atcoder/convolution

// acl/atcoder/convolution.hpp
#ifndef ATCODER_CONVOLUTION_HPP
#define ATCODER_CONVOLUTION_HPP 1

#include <algorithm>
#include <array>
#include <cassert>
#include <type_traits>
#include <vector>

// acl/atcoder/internal_bit

// acl/atcoder/internal_bit.hpp
#ifndef ATCODER_INTERNAL_BITOP_HPP
#define ATCODER_INTERNAL_BITOP_HPP 1

#ifdef _MSC_VER
#include <intrin.h>
#endif

#if __cplusplus >= 202002L
#include <bit>
#endif

namespace atcoder {

namespace internal {

#if __cplusplus >= 202002L

using std::bit_ceil;

#else

// @return same with std::bit::bit_ceil
unsigned int bit_ceil(unsigned int n) {
    unsigned int x = 1;
    while (x < (unsigned int)(n)) x *= 2;
    return x;
}

#endif

// @param n `1 <= n`
// @return same with std::bit::countr_zero
int countr_zero(unsigned int n) {
#ifdef _MSC_VER
    unsigned long index;
    _BitScanForward(&index, n);
    return index;
#else
    return __builtin_ctz(n);
#endif
}

// @param n `1 <= n`
// @return same with std::bit::countr_zero
constexpr int countr_zero_constexpr(unsigned int n) {
    int x = 0;
    while (!(n & (1 << x))) x++;
    return x;
}

}  // namespace internal

}  // namespace atcoder

#endif  // ATCODER_INTERNAL_BITOP_HPP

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

namespace atcoder {

namespace internal {

template <class mint,
          int g = internal::primitive_root<mint::mod()>,
          internal::is_static_modint_t<mint>* = nullptr>
struct fft_info {
    static constexpr int rank2 = countr_zero_constexpr(mint::mod() - 1);
    std::array<mint, rank2 + 1> root;   // root[i]^(2^i) == 1
    std::array<mint, rank2 + 1> iroot;  // root[i] * iroot[i] == 1

    std::array<mint, std::max(0, rank2 - 2 + 1)> rate2;
    std::array<mint, std::max(0, rank2 - 2 + 1)> irate2;

    std::array<mint, std::max(0, rank2 - 3 + 1)> rate3;
    std::array<mint, std::max(0, rank2 - 3 + 1)> irate3;

    fft_info() {
        root[rank2] = mint(g).pow((mint::mod() - 1) >> rank2);
        iroot[rank2] = root[rank2].inv();
        for (int i = rank2 - 1; i >= 0; i--) {
            root[i] = root[i + 1] * root[i + 1];
            iroot[i] = iroot[i + 1] * iroot[i + 1];
        }

        {
            mint prod = 1, iprod = 1;
            for (int i = 0; i <= rank2 - 2; i++) {
                rate2[i] = root[i + 2] * prod;
                irate2[i] = iroot[i + 2] * iprod;
                prod *= iroot[i + 2];
                iprod *= root[i + 2];
            }
        }
        {
            mint prod = 1, iprod = 1;
            for (int i = 0; i <= rank2 - 3; i++) {
                rate3[i] = root[i + 3] * prod;
                irate3[i] = iroot[i + 3] * iprod;
                prod *= iroot[i + 3];
                iprod *= root[i + 3];
            }
        }
    }
};

template <class mint, internal::is_static_modint_t<mint>* = nullptr>
void butterfly(std::vector<mint>& a) {
    int n = int(a.size());
    int h = internal::countr_zero((unsigned int)n);

    static const fft_info<mint> info;

    int len = 0;  // a[i, i+(n>>len), i+2*(n>>len), ..] is transformed
    while (len < h) {
        if (h - len == 1) {
            int p = 1 << (h - len - 1);
            mint rot = 1;
            for (int s = 0; s < (1 << len); s++) {
                int offset = s << (h - len);
                for (int i = 0; i < p; i++) {
                    auto l = a[i + offset];
                    auto r = a[i + offset + p] * rot;
                    a[i + offset] = l + r;
                    a[i + offset + p] = l - r;
                }
                if (s + 1 != (1 << len))
                    rot *= info.rate2[countr_zero(~(unsigned int)(s))];
            }
            len++;
        } else {
            // 4-base
            int p = 1 << (h - len - 2);
            mint rot = 1, imag = info.root[2];
            for (int s = 0; s < (1 << len); s++) {
                mint rot2 = rot * rot;
                mint rot3 = rot2 * rot;
                int offset = s << (h - len);
                for (int i = 0; i < p; i++) {
                    auto mod2 = 1ULL * mint::mod() * mint::mod();
                    auto a0 = 1ULL * a[i + offset].val();
                    auto a1 = 1ULL * a[i + offset + p].val() * rot.val();
                    auto a2 = 1ULL * a[i + offset + 2 * p].val() * rot2.val();
                    auto a3 = 1ULL * a[i + offset + 3 * p].val() * rot3.val();
                    auto a1na3imag =
                        1ULL * mint(a1 + mod2 - a3).val() * imag.val();
                    auto na2 = mod2 - a2;
                    a[i + offset] = a0 + a2 + a1 + a3;
                    a[i + offset + 1 * p] = a0 + a2 + (2 * mod2 - (a1 + a3));
                    a[i + offset + 2 * p] = a0 + na2 + a1na3imag;
                    a[i + offset + 3 * p] = a0 + na2 + (mod2 - a1na3imag);
                }
                if (s + 1 != (1 << len))
                    rot *= info.rate3[countr_zero(~(unsigned int)(s))];
            }
            len += 2;
        }
    }
}

template <class mint, internal::is_static_modint_t<mint>* = nullptr>
void butterfly_inv(std::vector<mint>& a) {
    int n = int(a.size());
    int h = internal::countr_zero((unsigned int)n);

    static const fft_info<mint> info;

    int len = h;  // a[i, i+(n>>len), i+2*(n>>len), ..] is transformed
    while (len) {
        if (len == 1) {
            int p = 1 << (h - len);
            mint irot = 1;
            for (int s = 0; s < (1 << (len - 1)); s++) {
                int offset = s << (h - len + 1);
                for (int i = 0; i < p; i++) {
                    auto l = a[i + offset];
                    auto r = a[i + offset + p];
                    a[i + offset] = l + r;
                    a[i + offset + p] =
                        (unsigned long long)((unsigned int)(l.val() - r.val()) + mint::mod()) *
                        irot.val();
                    ;
                }
                if (s + 1 != (1 << (len - 1)))
                    irot *= info.irate2[countr_zero(~(unsigned int)(s))];
            }
            len--;
        } else {
            // 4-base
            int p = 1 << (h - len);
            mint irot = 1, iimag = info.iroot[2];
            for (int s = 0; s < (1 << (len - 2)); s++) {
                mint irot2 = irot * irot;
                mint irot3 = irot2 * irot;
                int offset = s << (h - len + 2);
                for (int i = 0; i < p; i++) {
                    auto a0 = 1ULL * a[i + offset + 0 * p].val();
                    auto a1 = 1ULL * a[i + offset + 1 * p].val();
                    auto a2 = 1ULL * a[i + offset + 2 * p].val();
                    auto a3 = 1ULL * a[i + offset + 3 * p].val();

                    auto a2na3iimag =
                        1ULL *
                        mint((mint::mod() + a2 - a3) * iimag.val()).val();

                    a[i + offset] = a0 + a1 + a2 + a3;
                    a[i + offset + 1 * p] =
                        (a0 + (mint::mod() - a1) + a2na3iimag) * irot.val();
                    a[i + offset + 2 * p] =
                        (a0 + a1 + (mint::mod() - a2) + (mint::mod() - a3)) *
                        irot2.val();
                    a[i + offset + 3 * p] =
                        (a0 + (mint::mod() - a1) + (mint::mod() - a2na3iimag)) *
                        irot3.val();
                }
                if (s + 1 != (1 << (len - 2)))
                    irot *= info.irate3[countr_zero(~(unsigned int)(s))];
            }
            len -= 2;
        }
    }
}

template <class mint, internal::is_static_modint_t<mint>* = nullptr>
std::vector<mint> convolution_naive(const std::vector<mint>& a,
                                    const std::vector<mint>& b) {
    int n = int(a.size()), m = int(b.size());
    std::vector<mint> ans(n + m - 1);
    if (n < m) {
        for (int j = 0; j < m; j++) {
            for (int i = 0; i < n; i++) {
                ans[i + j] += a[i] * b[j];
            }
        }
    } else {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                ans[i + j] += a[i] * b[j];
            }
        }
    }
    return ans;
}

template <class mint, internal::is_static_modint_t<mint>* = nullptr>
std::vector<mint> convolution_fft(std::vector<mint> a, std::vector<mint> b) {
    int n = int(a.size()), m = int(b.size());
    int z = (int)internal::bit_ceil((unsigned int)(n + m - 1));
    a.resize(z);
    internal::butterfly(a);
    b.resize(z);
    internal::butterfly(b);
    for (int i = 0; i < z; i++) {
        a[i] *= b[i];
    }
    internal::butterfly_inv(a);
    a.resize(n + m - 1);
    mint iz = mint(z).inv();
    for (int i = 0; i < n + m - 1; i++) a[i] *= iz;
    return a;
}

}  // namespace internal

template <class mint, internal::is_static_modint_t<mint>* = nullptr>
std::vector<mint> convolution(std::vector<mint>&& a, std::vector<mint>&& b) {
    int n = int(a.size()), m = int(b.size());
    if (!n || !m) return {};

    int z = (int)internal::bit_ceil((unsigned int)(n + m - 1));
    assert((mint::mod() - 1) % z == 0);

    if (std::min(n, m) <= 60) return convolution_naive(std::move(a), std::move(b));
    return internal::convolution_fft(std::move(a), std::move(b));
}
template <class mint, internal::is_static_modint_t<mint>* = nullptr>
std::vector<mint> convolution(const std::vector<mint>& a,
                              const std::vector<mint>& b) {
    int n = int(a.size()), m = int(b.size());
    if (!n || !m) return {};

    int z = (int)internal::bit_ceil((unsigned int)(n + m - 1));
    assert((mint::mod() - 1) % z == 0);

    if (std::min(n, m) <= 60) return convolution_naive(a, b);
    return internal::convolution_fft(a, b);
}

template <unsigned int mod = 998244353,
          class T,
          std::enable_if_t<internal::is_integral<T>::value>* = nullptr>
std::vector<T> convolution(const std::vector<T>& a, const std::vector<T>& b) {
    int n = int(a.size()), m = int(b.size());
    if (!n || !m) return {};

    using mint = static_modint<mod>;

    int z = (int)internal::bit_ceil((unsigned int)(n + m - 1));
    assert((mint::mod() - 1) % z == 0);

    std::vector<mint> a2(n), b2(m);
    for (int i = 0; i < n; i++) {
        a2[i] = mint(a[i]);
    }
    for (int i = 0; i < m; i++) {
        b2[i] = mint(b[i]);
    }
    auto c2 = convolution(std::move(a2), std::move(b2));
    std::vector<T> c(n + m - 1);
    for (int i = 0; i < n + m - 1; i++) {
        c[i] = c2[i].val();
    }
    return c;
}

std::vector<long long> convolution_ll(const std::vector<long long>& a,
                                      const std::vector<long long>& b) {
    int n = int(a.size()), m = int(b.size());
    if (!n || !m) return {};

    static constexpr unsigned long long MOD1 = 754974721;  // 2^24
    static constexpr unsigned long long MOD2 = 167772161;  // 2^25
    static constexpr unsigned long long MOD3 = 469762049;  // 2^26
    static constexpr unsigned long long M2M3 = MOD2 * MOD3;
    static constexpr unsigned long long M1M3 = MOD1 * MOD3;
    static constexpr unsigned long long M1M2 = MOD1 * MOD2;
    static constexpr unsigned long long M1M2M3 = MOD1 * MOD2 * MOD3;

    static constexpr unsigned long long i1 =
        internal::inv_gcd(MOD2 * MOD3, MOD1).second;
    static constexpr unsigned long long i2 =
        internal::inv_gcd(MOD1 * MOD3, MOD2).second;
    static constexpr unsigned long long i3 =
        internal::inv_gcd(MOD1 * MOD2, MOD3).second;

    static constexpr int MAX_AB_BIT = 24;
    static_assert(MOD1 % (1ull << MAX_AB_BIT) == 1, "MOD1 isn't enough to support an array length of 2^24.");
    static_assert(MOD2 % (1ull << MAX_AB_BIT) == 1, "MOD2 isn't enough to support an array length of 2^24.");
    static_assert(MOD3 % (1ull << MAX_AB_BIT) == 1, "MOD3 isn't enough to support an array length of 2^24.");
    assert(n + m - 1 <= (1 << MAX_AB_BIT));

    auto c1 = convolution<MOD1>(a, b);
    auto c2 = convolution<MOD2>(a, b);
    auto c3 = convolution<MOD3>(a, b);

    std::vector<long long> c(n + m - 1);
    for (int i = 0; i < n + m - 1; i++) {
        unsigned long long x = 0;
        x += (c1[i] * i1) % MOD1 * M2M3;
        x += (c2[i] * i2) % MOD2 * M1M3;
        x += (c3[i] * i3) % MOD3 * M1M2;
        // B = 2^63, -B <= x, r(real value) < B
        // (x, x - M, x - 2M, or x - 3M) = r (mod 2B)
        // r = c1[i] (mod MOD1)
        // focus on MOD1
        // r = x, x - M', x - 2M', x - 3M' (M' = M % 2^64) (mod 2B)
        // r = x,
        //     x - M' + (0 or 2B),
        //     x - 2M' + (0, 2B or 4B),
        //     x - 3M' + (0, 2B, 4B or 6B) (without mod!)
        // (r - x) = 0, (0)
        //           - M' + (0 or 2B), (1)
        //           -2M' + (0 or 2B or 4B), (2)
        //           -3M' + (0 or 2B or 4B or 6B) (3) (mod MOD1)
        // we checked that
        //   ((1) mod MOD1) mod 5 = 2
        //   ((2) mod MOD1) mod 5 = 3
        //   ((3) mod MOD1) mod 5 = 4
        long long diff =
            c1[i] - internal::safe_mod((long long)(x), (long long)(MOD1));
        if (diff < 0) diff += MOD1;
        static constexpr unsigned long long offset[5] = {
            0, 0, M1M2M3, 2 * M1M2M3, 3 * M1M2M3};
        x -= offset[diff % 5];
        c[i] = x;
    }

    return c;
}

}  // namespace atcoder

#endif  // ATCODER_CONVOLUTION_HPP

// suisen/library/tree/centroid_decomposition.hpp
#ifndef SUISEN_CENTROID_DECOMPOSITION
#define SUISEN_CENTROID_DECOMPOSITION

#include <deque>
#include <limits>
#include <queue>
#include <tuple>
#include <vector>

// suisen/library/graph/csr_graph.hpp
#ifndef SUISEN_CSR
#define SUISEN_CSR

#include <algorithm>
#include <cassert>
#include <limits>
#include <optional>
#include <type_traits>
#include <tuple>
#include <utility>
#include <vector>

namespace suisen {
    namespace internal::csr_graph { struct graph_base_tag {}; }
    struct directed_graph_tag : internal::csr_graph::graph_base_tag {};
    struct undirected_graph_tag : internal::csr_graph::graph_base_tag {};
    template <typename T>
    struct is_graph_tag { static constexpr bool value = std::is_base_of_v<internal::csr_graph::graph_base_tag, T>; };
    template <typename T>
    constexpr bool is_graph_tag_v = is_graph_tag<T>::value;

    template <typename WeightType = void>
    struct Graph {
        template <typename GraphTag, typename, std::enable_if_t<is_graph_tag_v<GraphTag>, std::nullptr_t>>
        friend struct GraphBuilder;

        using weight_type = WeightType;
        static constexpr bool weighted = std::negation_v<std::is_same<weight_type, void>>;

        using weight_type_or_1 = std::conditional_t<weighted, weight_type, int>;

        using input_edge_type = std::conditional_t<weighted, std::tuple<int, int, weight_type>, std::pair<int, int>>;
    private:
        using internal_edge_type = std::conditional_t<weighted, std::pair<int, weight_type>, int>;
        struct Edge : public internal_edge_type {
            using internal_edge_type::internal_edge_type;
            operator int() const { return std::get<0>(*this); }
        };
    public:
        using edge_type = std::conditional_t<weighted, Edge, int>;
    private:
        struct AdjacentList {
            friend struct Graph;

            using value_type = edge_type;
            using iterator = typename std::vector<value_type>::iterator;
            using const_iterator = typename std::vector<value_type>::const_iterator;
            using reverse_iterator = typename std::vector<value_type>::reverse_iterator;
            using const_reverse_iterator = typename std::vector<value_type>::const_reverse_iterator;

            AdjacentList() = default;

            int size() const { return _siz; }
            bool empty() const { return _siz == 0; }
            int capacity() const { return _cap; }

            value_type& operator[](int i) { return *(begin() + i); }
            const value_type& operator[](int i) const { return *(cbegin() + i); }
            value_type& at(uint32_t i) { assert(i < _siz); return *(begin() + i); }
            const value_type& at(uint32_t i) const { assert(i < _siz); return *(cbegin() + i); }

            value_type* data() { return _g->_edges.data() + _offset; }
            const value_type* data() const { return _g->_edges.data() + _offset; }

            iterator begin() const { return _g->_edges.begin() + _offset; }
            iterator end() const { return begin() + _siz; }
            const_iterator cbegin() const { return _g->_edges.cbegin() + _offset; }
            const_iterator cend() const { return cbegin() + _siz; }
            reverse_iterator rbegin() const { return _g->_edges.rbegin() + (_g->_edges.size() - (_offset + _siz)); }
            reverse_iterator rend() const { return rbegin() + _siz; }
            const_reverse_iterator crbegin() const { return _g->_edges.crbegin() + (_g->_edges.size() - (_offset + _siz)); }
            const_reverse_iterator crend() const { return crbegin() + _siz; }

            void erase(const_iterator pos) {
                erase(pos, std::next(pos));
            }
            void erase(const_iterator first, const_iterator last) {
                const int num = last - first, k = first - cbegin();
                assert(num >= 0);
                if (num == 0) return;
                assert(0 <= k and k <= _siz - num);
                std::move(begin() + k + num, end(), begin() + k);
                _siz -= num;
            }
            void pop_back() {
                assert(_siz);
                --_siz;
            }
            void clear() { _siz = 0; }

            const value_type& back() const { return *--cend(); }
            value_type& back() { return *--end(); }
            const value_type& front() const { return *cbegin(); }
            value_type& front() { return *begin(); }

            void push_back(const value_type& x) {
                ++_siz;
                assert(_siz <= _cap);
                back() = x;
            }
            template <typename ...Args>
            void emplace_back(Args &&...args) {
                ++_siz;
                assert(_siz <= _cap);
                back() = value_type(std::forward<Args>(args)...);
            }

            void insert(const_iterator pos, const value_type& x) {
                emplace(pos, x);
            }
            void insert(const_iterator pos, int num, const value_type& x) {
                const int k = pos - cbegin();
                assert(0 <= k and k <= _siz);
                std::fill(begin() + k, shift_back(begin() + k, num), x);
            }
            template <class RandomAccessIterator>
            auto insert(const_iterator pos, RandomAccessIterator first, RandomAccessIterator last) -> decltype(*first++, last - first, void()) {
                const int num = last - first, k = pos - cbegin();
                assert(0 <= k and k <= _siz);
                shift_back(begin() + k, num);
                std::copy(first, last, begin() + k);
            }
            void insert(const_iterator pos, std::initializer_list<value_type> il) { insert(pos, il.begin(), il.end()); }
            template <typename ...Args>
            void emplace(const_iterator pos, Args &&...args) {
                const int k = pos - cbegin();
                assert(0 <= k and k <= _siz);
                *--shift_back(begin() + k) = value_type(std::forward<Args>(args)...);
            }
        private:
            mutable Graph* _g;
            int _cap;
            int _offset;
            int _siz;

            iterator shift_back(iterator pos, int num = 1) {
                _siz += num;
                assert(_siz <= _cap);
                return std::move_backward(pos, end() - num, end());
            }
        };
    public:
        using adjacent_list = AdjacentList;

        Graph() = default;

        template <typename GraphTag, std::enable_if_t<is_graph_tag_v<GraphTag>, std::nullptr_t> = nullptr>
        Graph(const int n, const std::vector<input_edge_type>& edges, GraphTag, std::vector<int> cap = {}) : _n(n), _adj(_n) {
            static constexpr bool undirected = std::is_same_v<undirected_graph_tag, GraphTag>;

            for (const auto& e : edges) {
                const int u = std::get<0>(e);
                ++_adj[u]._siz;
                if constexpr (undirected) {
                    const int v = std::get<1>(e);
                    ++_adj[v]._siz;
                }
            }
            if (cap.empty()) cap.resize(_n, std::numeric_limits<int>::max());
            int edge_num = 0;
            for (int i = 0; i < _n; ++i) {
                _adj[i]._g = this;
                _adj[i]._cap = std::min(_adj[i]._siz, cap[i]);
                _adj[i]._offset = edge_num;
                edge_num += _adj[i]._siz;
            }
            _edges.resize(edge_num);
            std::vector<typename std::vector<edge_type>::iterator> ptr(_n);
            for (int i = 0; i < _n; ++i) ptr[i] = _adj[i].begin();
            for (const auto& e : edges) {
                const int u = std::get<0>(e);
                const int v = std::get<1>(e);
                if constexpr (weighted) {
                    const weight_type& w = std::get<2>(e);
                    *ptr[u]++ = { v, w };
                    if constexpr (undirected) *ptr[v]++ = { u, w };
                } else {
                    *ptr[u]++ = v;
                    if constexpr (undirected) *ptr[v]++ = u;
                }
            }
        }
        Graph(const std::vector<std::vector<edge_type>>& g) : Graph(g.size(), make_edges(g), directed_graph_tag{}) {}

        static Graph create_directed_graph(const int n, const std::vector<input_edge_type>& edges, const std::vector<int>& cap = {}) {
            return Graph(n, edges, directed_graph_tag{}, cap);
        }
        static Graph create_undirected_graph(const int n, const std::vector<input_edge_type>& edges, const std::vector<int>& cap = {}) {
            return Graph(n, edges, undirected_graph_tag{}, cap);
        }

        adjacent_list& operator[](int i) {
            _adj[i]._g = this;
            return _adj[i];
        }
        const adjacent_list& operator[](int i) const {
            _adj[i]._g = const_cast<Graph*>(this);
            return _adj[i];
        }

        int size() const {
            return _n;
        }

        void shrink_to_fit() {
            int edge_num = 0;
            for (const auto& l : _adj) edge_num += l.size();

            std::vector<edge_type> new_edges(edge_num);
            auto it = new_edges.begin();
            for (int i = 0; i < _n; ++i) {
                int nl = it - new_edges.begin();
                it = std::move(_adj[i].begin(), _adj[i].end(), it);
                _adj[i]._offset = nl;
                _adj[i]._cap = _adj[i]._siz;
            }
            _edges.swap(new_edges);
        }

        static weight_type_or_1 get_weight(const edge_type& edge) {
            if constexpr (weighted) return std::get<1>(edge);
            else return 1;
        }

        Graph reversed(const std::vector<int>& cap = {}) const {
            std::vector<input_edge_type> edges;
            for (int i = 0; i < _n; ++i) {
                for (const auto& edge : (*this)[i]) {
                    if constexpr (weighted) edges.emplace_back(std::get<0>(edge), i, std::get<1>(edge));
                    else edges.emplace_back(edge, i);
                }
            }
            return Graph(_n, std::move(edges), directed_graph_tag{}, cap);
        }

        struct DFSTree {
            std::vector<int> par;
            std::vector<int> pre_ord, pst_ord;
            Graph tree, back;
        };

        DFSTree dfs_tree(int start = 0) const {
            std::vector<input_edge_type> tree_edge, back_edge;

            std::vector<int> pre(_n), pst(_n);
            auto pre_it = pre.begin(), pst_it = pst.begin();

            std::vector<int> eid(_n, -1), par(_n, -2);
            std::vector<std::optional<weight_type_or_1>> par_w(_n, std::nullopt);
            for (int i = 0; i < _n; ++i) {
                int cur = (start + i) % _n;
                if (par[cur] != -2) continue;
                par[cur] = -1;
                while (cur >= 0) {
                    ++eid[cur];
                    if (eid[cur] == 0) *pre_it++ = cur;
                    if (eid[cur] == _adj[cur].size()) {
                        *pst_it++ = cur;
                        cur = par[cur];
                    } else {
                        const auto &e = _adj[cur][eid[cur]];
                        weight_type_or_1 w = get_weight(e);
                        int nxt = e;
                        if (par[nxt] == -2) {
                            tree_edge.emplace_back(make_edge(cur, e));
                            par[nxt] = cur;
                            par_w[nxt] = std::move(w);
                            cur = nxt;
                        } else if (eid[nxt] != _adj[nxt].size()) {
                            if (par[cur] != nxt or par_w[cur] != w or not std::exchange(par_w[cur], std::nullopt).has_value()) {
                                back_edge.emplace_back(make_edge(cur, e));
                            }
                        }
                    }
                }
            }
            Graph tree = create_directed_graph(_n, tree_edge);
            Graph back = create_directed_graph(_n, back_edge);
            return DFSTree{ std::move(par), std::move(pre), std::move(pst), std::move(tree), std::move(back) };
        }

    private:
        int _n;
        std::vector<adjacent_list> _adj;
        std::vector<edge_type> _edges;

        static std::vector<input_edge_type> make_edges(const std::vector<std::vector<edge_type>>& g) {
            const int n = g.size();
            std::vector<input_edge_type> edges;
            for (int i = 0; i < n; ++i) for (const auto& e : g[i]) {
                edges.emplace_back(make_edge(i, e));
            }
            return edges;
        }
        static input_edge_type make_edge(int i, const edge_type& e) {
            if constexpr (weighted) return { i, std::get<0>(e), std::get<1>(e) };
            else return { i, e };
        }
    };

    template <typename GraphTag>
    Graph(int, std::vector<std::pair<int, int>>, GraphTag, std::vector<int> = {})->Graph<void>;
    template <typename WeightType, typename GraphTag>
    Graph(int, std::vector<std::tuple<int, int, WeightType>>, GraphTag, std::vector<int> = {})->Graph<WeightType>;

    Graph(std::vector<std::vector<int>>)->Graph<void>;
    template <typename WeightType>
    Graph(std::vector<std::vector<std::pair<int, WeightType>>>)->Graph<WeightType>;

    template <typename GraphTag, typename WeightType = void,
        std::enable_if_t<is_graph_tag_v<GraphTag>, std::nullptr_t> = nullptr>
    struct GraphBuilder {
        using graph_tag = GraphTag;
        using weight_type = WeightType;
        using edge_type = typename Graph<weight_type>::input_edge_type;

        GraphBuilder(int n = 0) : _n(n) {}

        void add_edge(const edge_type& edge) {
            check_not_moved();
            _edges.push_back(edge);
        }
        template <typename ...Args>
        void emplace_edge(Args &&...args) {
            check_not_moved();
            _edges.emplace_back(std::forward<Args>(args)...);
        }
        template <typename EdgeContainer, std::enable_if_t<std::is_constructible_v<edge_type, typename EdgeContainer::value_type>, std::nullptr_t> = nullptr>
        void add_edges(const EdgeContainer& edges) {
            for (const auto& edge : edges) add_edge(edge);
        }

        template <bool move_edges = true>
        Graph<weight_type> build() {
            if constexpr (move_edges) {
                _moved = true;
                return Graph<weight_type>(_n, std::move(_edges), graph_tag{});
            } else {
                return Graph<weight_type>(_n, _edges, graph_tag{});
            }
        }
        Graph<weight_type> build_without_move() {
            return build<false>();
        }

        static Graph<weight_type> build(const int n, const std::vector<edge_type>& edges) {
            GraphBuilder builder(n);
            builder.add_edges(edges);
            return builder.build();
        }
    private:
        int _n;
        std::vector<edge_type> _edges;
        bool _moved = false;

        void check_not_moved() {
            if (not _moved) return;
            std::cerr << "[\033[31mERROR\033[m] Edges are already moved. If you want to add edges after calling build() and build another graph, you should use build_without_move() instead." << std::endl;
            assert(false);
        }
    };
    template <typename WeightType = void>
    using DirectedGraphBuilder = GraphBuilder<directed_graph_tag, WeightType>;
    template <typename WeightType = void>
    using UndirectedGraphBuilder = GraphBuilder<undirected_graph_tag, WeightType>;

    template <typename Weight, std::enable_if_t<std::negation_v<std::is_same<Weight, void>>, std::nullptr_t> = nullptr>
    using WeightedGraph = Graph<Weight>;
    using UnweightedGraph = Graph<void>;

    template <typename T>
    struct is_weighted_graph { static constexpr bool value = false; };
    template <typename WeightType>
    struct is_weighted_graph<Graph<WeightType>> { static constexpr bool value = Graph<WeightType>::weighted; };
    template <typename T>
    constexpr bool is_weighted_graph_v = is_weighted_graph<T>::value;

    template <typename T>
    struct is_unweighted_graph { static constexpr bool value = false; };
    template <typename WeightType>
    struct is_unweighted_graph<Graph<WeightType>> { static constexpr bool value = not Graph<WeightType>::weighted; };
    template <typename T>
    constexpr bool is_unweighted_graph_v = is_unweighted_graph<T>::value;
} // namespace suisen

#endif // SUISEN_CSR

namespace suisen {
    namespace internal {
        template <typename WeightType = void>
        struct CentroidDecomposition : Graph<WeightType> {
            friend struct CentroidDecompositionUnweighted;
            template <typename WeightType_, std::enable_if_t<not std::is_same_v<WeightType_, void>, std::nullptr_t>>
            friend struct CentroidDecompositionWeighted;

            using graph_type = Graph<WeightType>;
            using weight_type = WeightType;

            CentroidDecomposition(const graph_type& g) : graph_type(g), n(this->size()), cpar(n, -1), cdep(n, std::numeric_limits<int>::max()), csiz(n) {
                build();
            }

            int dct_parent(int i) const { return cpar[i]; }
            int dct_depth(int i) const { return cdep[i]; }
            int dct_size(int i) const { return csiz[i]; }

        private:
            int n;
            std::vector<int> cpar;
            std::vector<int> cdep;
            std::vector<int> csiz;

            void build() {
                std::vector<int> eid(n, 0);

                cpar[0] = -1, csiz[0] = n;
                std::deque<std::tuple<int, int>> dq{ { 0, 0 } };

                while (dq.size()) {
                    const auto [r, dep] = dq.front();
                    const int siz = csiz[r], prev_ctr = cpar[r];
                    dq.pop_front();

                    int c = -1;
                    eid[r] = 0, csiz[r] = 1, cpar[r] = -1;
                    for (int cur = r;;) {
                        for (const int edge_num = int((*this)[cur].size());;) {
                            if (eid[cur] == edge_num) {
                                if (csiz[cur] * 2 > siz) {
                                    c = cur;
                                } else {
                                    const int nxt = cpar[cur];
                                    csiz[nxt] += csiz[cur];
                                    cur = nxt;
                                }
                                break;
                            }
                            const int nxt = (*this)[cur][eid[cur]++];
                            if (cdep[nxt] >= dep and nxt != cpar[cur]) {
                                eid[nxt] = 0, csiz[nxt] = 1, cpar[nxt] = cur;
                                cur = nxt;
                                break;
                            }
                        }
                        if (c >= 0) break;
                    }
                    for (int v : (*this)[c]) if (cdep[v] >= dep) {
                        if (cpar[c] == v) cpar[v] = c, csiz[v] = siz - csiz[c];
                        dq.emplace_back(v, dep + 1);
                    }
                    cpar[c] = prev_ctr, cdep[c] = dep, csiz[c] = siz;
                }
            }
        };

        struct CentroidDecompositionUnweighted : internal::CentroidDecomposition<void> {
            using base_type = internal::CentroidDecomposition<void>;
            using base_type::base_type;

            std::vector<std::vector<std::pair<int, int>>> collect(int root, int root_val = 0) const {
                std::vector<std::vector<std::pair<int, int>>> res{ { { root, root_val } } };
                for (int sub_root : (*this)[root]) if (this->cdep[sub_root] > this->cdep[root]) {
                    res.emplace_back();
                    std::deque<std::tuple<int, int, int>> dq{ { sub_root, root, root_val + 1 } };
                    while (dq.size()) {
                        auto [u, p, w] = dq.front();
                        dq.pop_front();
                        res.back().emplace_back(u, w);
                        for (int v : (*this)[u]) if (v != p and this->cdep[v] > this->cdep[root]) {
                            dq.emplace_back(v, u, w + 1);
                        }
                    }
                    std::copy(res.back().begin(), res.back().end(), std::back_inserter(res.front()));
                }
                return res;
            }
        };

        template <typename WeightType, std::enable_if_t<not std::is_same_v<WeightType, void>, std::nullptr_t> = nullptr>
        struct CentroidDecompositionWeighted : internal::CentroidDecomposition<WeightType> {
            using base_type = internal::CentroidDecomposition<WeightType>;
            using base_type::base_type;

            using weight_type = typename base_type::weight_type;

            template <typename Op, std::enable_if_t<std::is_invocable_r_v<weight_type, Op, weight_type, weight_type>, std::nullptr_t> = nullptr>
            std::vector<std::vector<std::pair<int, weight_type>>> collect(int root, Op op, weight_type root_val) const {
                std::vector<std::vector<std::pair<int, weight_type>>> res{ { { root, root_val } } };
                for (auto [sub_root, ew] : (*this)[root]) if (this->cdep[sub_root] > this->cdep[root]) {
                    res.emplace_back();
                    std::deque<std::tuple<int, int, weight_type>> dq{ { sub_root, root, op(root_val, ew) } };
                    while (dq.size()) {
                        auto [u, p, w] = dq.front();
                        dq.pop_front();
                        res.back().emplace_back(u, w);
                        for (auto [v, ew] : (*this)[u]) if (v != p and this->cdep[v] > this->cdep[root]) {
                            dq.emplace_back(v, u, op(w, ew));
                        }
                    }
                    std::copy(res.back().begin(), res.back().end(), std::back_inserter(res.front()));
                }
                return res;
            }
        };
    }

    using CentroidDecompositionUnweighted = internal::CentroidDecompositionUnweighted;
    template <typename WeightType, std::enable_if_t<not std::is_same_v<WeightType, void>, std::nullptr_t> = nullptr>
    using CentroidDecompositionWeighted = internal::CentroidDecompositionWeighted<WeightType>;

} // namespace suisen

#endif // SUISEN_CENTROID_DECOMPOSITION

// suisen/library/util/timer.hpp
#ifndef SUISEN_TIMER
#define SUISEN_TIMER

#include <chrono>

namespace suisen {
    struct Timer {
        using minutes_t = std::chrono::minutes;
        using seconds_t = std::chrono::seconds;
        using milliseconds_t = std::chrono::milliseconds;
        using microseconds_t = std::chrono::microseconds;
        using nanoseconds_t = std::chrono::nanoseconds;

        Timer() { start(); }

        void start() {
            _start = std::chrono::system_clock::now();
        }
        template <typename TimeUnit = std::chrono::milliseconds>
        double elapsed() const {
            return std::chrono::duration_cast<TimeUnit>(std::chrono::system_clock::now() - _start).count();
        }

        template <typename TimeUnit = std::chrono::milliseconds, typename Proc>
        static double measure(Proc &&proc) {
            Timer timer;
            proc();
            return timer.elapsed<TimeUnit>();
        }
    private:
        decltype(std::chrono::system_clock::now()) _start;
    };
} // namespace suisen

#endif // SUISEN_TIMER

namespace suisen {
    /**
     * @brief Given a tree with N vertices, calculates the number of unordered pair (u, v) s.t. dist(u, v) = k for k = 1, ..., N - 1.
     * @param n size of tree
     * @param edges edges of tree
     * @return std::vector<long long> v : v[k] is the number of unordered pair (u, v) s.t. dist(u, v) = k
     */
    std::vector<long long> frequency_table_of_tree_distance(const size_t n, const std::vector<std::pair<int, int>>& edges) {
        static constexpr long long MOD1 = 998244353;
        static constexpr long long MOD2 = 754974721;
        static constexpr long long INV_MOD1 = atcoder::internal::inv_gcd(MOD1, MOD2).second;

        using mint1 = atcoder::static_modint<MOD1>;
        using mint2 = atcoder::static_modint<MOD2>;

        auto garner = [](mint1 x1, mint2 x2) -> long long {
            long long v1 = x1.val(), v2 = x2.val();
            return mint2((v2 - v1) * INV_MOD1).val() * MOD1 + v1;
        };

        std::vector<long long> res(n);

        CentroidDecompositionUnweighted g(UnweightedGraph::create_undirected_graph(n, edges));

        const int garner_threshold = ::sqrt(MOD1);

        for (size_t root = 0; root < n; ++root) {
            std::vector<std::vector<std::pair<int, int>>> d = g.collect(root, 0);
            for (size_t i = 0; i < d.size(); ++i) {
                int max_dep = 0;
                for (auto [v, w] : d[i]) max_dep = std::max(max_dep, w);
                std::vector<int> f(max_dep + 1);
                for (auto [v, w] : d[i]) ++f[w];

                std::vector<int> sq_f1 = atcoder::convolution<mint1::mod()>(f, f);
                int coef = i == 0 ? +1 : -1;
                if (d[i].size() <= garner_threshold) {
                    for (size_t i = 0; i < std::min(n, sq_f1.size()); ++i) {
                        res[i] += coef * sq_f1[i];
                    }
                } else {
                    std::vector<int> sq_f2 = atcoder::convolution<mint2::mod()>(f, f);
                    for (size_t i = 0; i < std::min(n, sq_f1.size()); ++i) {
                        res[i] += coef * garner(sq_f1[i], sq_f2[i]);
                    }
                }
            }
        }

        for (size_t i = 1; i < n; ++i) {
            res[i] >>= 1;
        }
        return res;
    }
} // namespace suisen

#endif // SUISEN_FREQUENCY_TABLE_OF_TREE_DISTANCE

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    size_t n;
    std::cin >> n;

    std::vector<std::pair<int, int>> edges(n - 1);
    for (size_t i = 0; i < n - 1; ++i) {
        size_t u, v;
        std::cin >> u >> v;
        edges[i] = { u, v };
    }

    std::vector<long long> ans = suisen::frequency_table_of_tree_distance(n, edges);

    for (size_t d = 1; d < n; ++d) {
        std::cout << ans[d];
        if (d + 1 != n) std::cout << ' ';
    }
    std::cout << '\n';
    return 0;
}
