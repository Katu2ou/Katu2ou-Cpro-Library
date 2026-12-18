/*
  <Point Set Tree Path Composite Sum (Fixed Root)>
    根を固定し，各頂点から根まで一次関数を作用させた値の総和を維持する．

    [利用方法]
    Static Top Tree に部分木の個数・和と経路の関数を載せ，頂点値または辺の変更後に全体を集約する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/hitonanode/cplib-cpp/blob/30eca5de7eb8e520cd13d5d7fd23d9edaeebe60e/data_structure/test/static_toptree.test.cpp (MIT)
    https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root

    [関数の引数と返り値]
      main() → int  更新後の固定根への経路の合成値の総和を出力する．正常終了時は 0．

    static_toptree_structure
      hld_dfs(int now, int prv) → int  親 prv を除いて now 以下の重い子を決定し部分木サイズを返す．
      create(int k, int l, int r, NodeType t) → int  種類 t，子 l,r の節点を作り番号を返す．
      merge(const vector<pair<int, int>>& a, NodeType t) → pair<int, int>
        節点列 a を型 t の演算で併合した (根番号, サイズ)．
      compress(int i) → pair<int, int>  i からの重いパスを縦に併合した (根番号, サイズ)．
      rake(int i) → pair<int, int>  i の軽い子を横に併合した (根番号, サイズ)．
      add_edge(int i) → pair<int, int>  枝を付ける操作の (節点番号, サイズ)．
      add_vertex(int i) → pair<int, int>  頂点 i を付ける操作の (節点番号, サイズ)．
      static_toptree_structure(const vector<vector<int>>& to, int root)
        隣接リスト to と根 root から静的な木の分解を構築する．
      size() → int  要素数．
      dfs_postorder(Callback f) → void  子から親への順に全節点で f を呼ぶ．
      rec(auto&& self, int now)（dfs_postorder 内） → void  now 以下を後行順に巡回する．
      path_to_root(int v, Callback f) → void  v から根までの各節点に f を適用する．

    static_toptree
      _update(int i) → void  節点 i の種類に応じて値を再計算する．
      static_toptree(const static_toptree_structure& stts, TreeDP& tree_dp)
        分解構造 stts と集約演算 tree_dp から各節点の値を作る．
      set(int i) → void  頂点 i の変更を根まで反映する．
      all_prod() → Path  木全体の集約値．
      get_subtree(int i) → Path  頂点 i を根とする部分木の集約値．

    tree_dp
      vertex(int i) → Path  頂点 i 単体のパス情報．
      compress(const Path& p, const Path& c) → Path  親側 p と子側 c を縦に連結したパス情報．
      rake(const Point& l, const Point& r) → Point  2 つの枝 l,r を横にまとめた情報．
      add_edge(const Path& d) → Point  パス d から親へ伝える枝の情報．
      add_vertex(const Point& d, int i) → Path  枝の集約値 d に頂点 i を加えたパス情報．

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

// hit/data_structure/static_toptree.hpp

#include <cassert>
#include <utility>
#include <vector>

// Structure of static top tree
// https://atcoder.jp/contests/abc351/submissions/52777033
struct static_toptree_structure {
    enum NodeType {
        Vertex,
        Compress,
        Rake,
        AddEdge,
        AddVertex,
    };

    const std::vector<std::vector<int>> &to;
    std::vector<int> par;
    std::vector<int> heavy_child; // heavy_child[i] = child of i on heavy path

    // toptree data
    int stt_root = -1;
    std::vector<int> P, L, R;
    std::vector<NodeType> T;

private:
    int hld_dfs(int now, int prv) {
        int sz = 1, max_sz = 0;
        for (int nxt : to.at(now)) {
            if (nxt == prv) continue;
            par.at(nxt) = now;
            int sub_sz = hld_dfs(nxt, now);
            sz += sub_sz;
            if (max_sz < sub_sz) max_sz = sub_sz, heavy_child.at(now) = nxt;
        }
        return sz;
    }

    int create(int k, int l, int r, NodeType t) {
        if (k == -1) {
            k = P.size();
            P.push_back(-1), L.push_back(l), R.push_back(r), T.push_back(t);
        } else {
            P.at(k) = -1, L.at(k) = l, R.at(k) = r, T.at(k) = t;
        }

        if (l != -1) P.at(l) = k;
        if (r != -1) P.at(r) = k;

        return k;
    }

    std::pair<int, int> merge(const std::vector<std::pair<int, int>> &a, NodeType t) {
        if (a.size() == 1) return a.front();

        int u = 0;
        for (auto &[idx, sz] : a) u += sz;

        std::vector<std::pair<int, int>> left, right;
        for (const auto &[idx, sz] : a) {
            (u > sz ? left : right).emplace_back(idx, sz), u -= sz * 2;
        }

        auto [left_idx, left_sz] = merge(left, t);
        auto [right_idx, right_sz] = merge(right, t);

        return {create(-1, left_idx, right_idx, t), left_sz + right_sz};
    }

    std::pair<int, int> compress(int i) {
        std::vector<std::pair<int, int>> chs{add_vertex(i)};
        while (heavy_child.at(i) != -1) {
            i = heavy_child.at(i);
            chs.push_back(add_vertex(i));
        }

        return merge(chs, Compress);
    }

    std::pair<int, int> rake(int i) {
        std::vector<std::pair<int, int>> chs;
        for (int j : to.at(i)) {
            if (j == par.at(i) or j == heavy_child.at(i)) continue;
            chs.push_back(add_edge(j));
        }

        return chs.empty() ? std::make_pair(-1, 0) : merge(chs, Rake);
    }

    std::pair<int, int> add_edge(int i) {
        auto [c, sz] = compress(i);
        return {create(-1, c, -1, AddEdge), sz};
    }

    std::pair<int, int> add_vertex(int i) {
        auto [c, sz] = rake(i);
        return {create(i, c, -1, c == -1 ? Vertex : AddVertex), sz + 1};
    }

public:
    static_toptree_structure(const std::vector<std::vector<int>> &to, int root) : to(to) {

        const int n = to.size();

        par.assign(n, -1), heavy_child.assign(n, -1);

        hld_dfs(root, -1);

        P.assign(n, -1), L.assign(n, -1), R.assign(n, -1), T.assign(n, Vertex);

        stt_root = compress(root).first;
    }

    int size() const { return P.size(); }

    // Top tree の帰りがけ順に f() を呼ぶ
    // データの初期化などに利用可能
    template <class Callback> void dfs_postorder(Callback f) const {
        auto rec = [&](auto &&self, int now) -> void {
            if (L.at(now) != -1) self(self, L.at(now));
            if (R.at(now) != -1) self(self, R.at(now));
            f(now);
        };
        rec(rec, stt_root);
    }

    // Top tree の v から根（!= もとの木の根）までのパス上で f() を呼ぶ
    // 一点更新などに利用可能
    template <class Callback> void path_to_root(int v, Callback f) const {
        while (v != -1) f(v), v = P.at(v);
    }
};

// Static top tree
template <class TreeDP> struct static_toptree {

    using Point = typename TreeDP::Point;
    using Path = typename TreeDP::Path;

    const static_toptree_structure &stts;
    TreeDP &tree_dp;

    std::vector<Point> point;
    std::vector<Path> path;

private:
    void _update(int i) {
        if (stts.T.at(i) == static_toptree_structure::Vertex) {
            path.at(i) = tree_dp.vertex(i);
        } else if (stts.T.at(i) == static_toptree_structure::Compress) {
            path.at(i) = tree_dp.compress(path.at(stts.L.at(i)), path.at(stts.R.at(i)));
        } else if (stts.T.at(i) == static_toptree_structure::Rake) {
            point.at(i) = tree_dp.rake(point.at(stts.L.at(i)), point.at(stts.R.at(i)));
        } else if (stts.T.at(i) == static_toptree_structure::AddEdge) {
            point.at(i) = tree_dp.add_edge(path.at(stts.L.at(i)));
        } else if (stts.T.at(i) == static_toptree_structure::AddVertex) {
            path.at(i) = tree_dp.add_vertex(point.at(stts.L.at(i)), i);
        } else {
            assert(false);
        }
    }

public:
    static_toptree(const static_toptree_structure &stts, TreeDP &tree_dp)
        : stts(stts), tree_dp(tree_dp), point(stts.size()), path(stts.size()) {
        stts.dfs_postorder([&](int k) { _update(k); });
    }

    void set(int i) {
        stts.path_to_root(i, [&](int k) { _update(k); });
    }

    Path all_prod() const { return path.at(stts.stt_root); }

    // Not verified yet
    Path get_subtree(int i) const {
        Path res = path.at(i);
        while (true) {
            const int p = stts.P.at(i);
            if (p == -1 or stts.T.at(p) != static_toptree_structure::Compress) break;

            if (stts.L.at(p) == i) res = tree_dp.compress(res, path.at(stts.R.at(p)));
            i = p;
        }

        return res;
    }
};

/*
struct tree_dp {
    struct Point;  // Point Cluster
    struct Path;  // Path Cluster

    Path vertex(int i);

    Path compress(const Path &p, const Path &c);

    Point rake(const Point &l, const Point &r);

    Point add_edge(const Path &d);

    Path add_vertex(const Point &d, int i);
};

vector<vector<int>> to(n);
int root;

const static_toptree_structure stts(to, root);

tree_dp dp;
static_toptree tree(stts, dp);
*/

#include <iostream>
#include <vector>
using namespace std;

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

using mint = atcoder::modint998244353;

struct tree_dp {
    vector<int> A;
    vector<mint> parB;
    vector<mint> parC;

    // Point Cluster
    struct Point {
        mint n;
        mint sum;
    };

    // Path Cluster
    struct Path {
        mint n;
        mint sum;

        mint b;
        mint c;
    };

    Path vertex(int i) { return {1, A.at(i) * parB.at(i) + parC.at(i), parB.at(i), parC.at(i)}; }

    static Path compress(const Path &p, const Path &c) {
        return {p.n + c.n, p.sum + c.sum * p.b + c.n * p.c, c.b * p.b, p.c + c.c * p.b};
    }

    static Point rake(const Point &l, const Point &r) { return {l.n + r.n, l.sum + r.sum}; }

    static Point add_edge(const Path &d) { return {d.n, d.sum}; }

    Path add_vertex(const Point &d, int i) {
        return {d.n + 1, (d.sum + A.at(i)) * parB.at(i) + (d.n + 1) * parC.at(i), parB.at(i),
                parC.at(i)};
    }
};

int main() {
    cin.tie(nullptr), ios::sync_with_stdio(false);

    int N, Q;
    cin >> N >> Q;

    vector<int> A(N);
    for (auto &a : A) cin >> a;

    vector<int> U(N - 1), V(N - 1), B(N - 1), C(N - 1);
    vector<vector<int>> to(N);

    for (int e = 0; e < N - 1; ++e) {
        cin >> U.at(e) >> V.at(e) >> B.at(e) >> C.at(e);
        to.at(U.at(e)).push_back(V.at(e));
        to.at(V.at(e)).push_back(U.at(e));
    }

    const static_toptree_structure stts(to, 0);

    vector<mint> parB(N, 1);
    vector<mint> parC(N, 0);

    for (int e = 0; e < N - 1; ++e) {
        int u = U.at(e), v = V.at(e);
        if (stts.par.at(u) != v) swap(u, v);

        assert(stts.par.at(u) == v);

        parB.at(u) = B.at(e);
        parC.at(u) = C.at(e);
    }

    tree_dp dp{A, parB, parC};

    static_toptree tree(stts, dp);

    while (Q--) {
        int tp;
        cin >> tp;
        if (tp == 0) {
            int w, x;
            cin >> w >> x;
            dp.A.at(w) = x;
            tree.set(w);
        } else {
            int e, y, z;
            cin >> e >> y >> z;

            int u = U.at(e), v = V.at(e);
            if (stts.par.at(u) != v) swap(u, v);
            assert(stts.par.at(u) == v);

            dp.parB.at(u) = y;
            dp.parC.at(u) = z;
            tree.set(u);
        }

        cout << tree.all_prod().sum.val() << '\n';
    }
}

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/
