/*
  <Static Rectangle Add Rectangle Sum>
    全ての長方形加算を先に行い，半開長方形 [l,r)×[d,u) の和をまとめて求める．
    加算を 4 隅の符号付き点に分解すると，点 (a,b) は累積和に w(x−a)(y−b) を寄与する．
    rectangle_sums は x 順に走査し，双一次式の 4 係数を Fenwick 木で管理する．
    加算数 N，質問数 Q に対し時間 O((N+Q) log(N+Q))，領域 O(N+Q)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/fenwicktree.cpp, fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum

    [関数の引数と返り値]
      main() → int  全長方形への加算後の各質問長方形の和を出力する．正常終了時は 0．
      rectangle_sums(const vector<Update>& updates, const vector<Rect>& queries) → vector<mint>
        長方形加算 updates を全て反映した各質問長方形の和の列．
      rank(int y)（rectangle_sums 内） → auto  y 未満の登録座標数．
      by_x(const auto& a, const auto& b)（rectangle_sums 内） → bool  x 座標の昇順で a が b より前か．
      prefix(int y)（rectangle_sums 内） → auto  y 未満を集計した累積値．

    acl::fenwick_tree
      fenwick_tree()  既定の初期状態を作る．
      fenwick_tree(int n)  長さ n の配列を全て 0 で初期化する．
      add(int p, T x) → void  添字 p の値に x を加える．
      sum(int l, int r) → T  半開区間 [l,r) の総和．
      sum(int r) → U  [0,r) の和．

    Coeff
      eval(mint a, mint b) → mint  双一次式の点 (a,b) での値．
      operator+=(const Coeff& b) → Coeff&  左辺を更新してその参照を返す．
      operator-(const Coeff& b) → Coeff  双一次式の各係数から b の対応する係数を引いた差．

    LazyMontgomeryModInt
      get_r() → u32  Montgomery 還元用の法の逆元．
      LazyMontgomeryModInt()  既定の初期状態を作る．
      LazyMontgomeryModInt(const int64_t& b)  整数 b を現在の法で Montgomery 表現に直す．
      reduce(const u64& b) → u32  積 b を Montgomery 還元した値．
      pow(u64 n) → mint  自身を指定された非負整数乗にした剰余．
      inverse() → mint  法と互いに素な値の乗法逆元．
      get() → u32  通常の整数表示に戻した非負の剰余．
      get_mod() → u32  現在の法．
      operator+= / operator-= / operator*= / operator/=(const mint& b) → mint&  左辺を更新してその参照を返す．
      operator+ / operator- / operator* / operator/(const mint& b) → mint  法の下での演算結果．
      operator== / operator!=(const mint& b) → bool  左右の値を比較した真偽値．
      operator-() → mint  符号を反転した値．
      operator+() → mint  自身と同じ値．
      operator<<(ostream& os, const mint& b) → ostream&  値を出力して出力ストリームを返す．
      operator>>(istream& is, mint& b) → istream&  値を読み込んで入力ストリームを返す．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


#include <bits/stdc++.h>
using namespace std;
template <uint32_t mod>
struct LazyMontgomeryModInt {
  using mint = LazyMontgomeryModInt;
  using i32 = int32_t;
  using u32 = uint32_t;
  using u64 = uint64_t;

  static constexpr u32 get_r() {
    u32 ret = mod;
    for (i32 i = 0; i < 4; ++i) ret *= 2 - mod * ret;
    return ret;
  }

  static constexpr u32 r = get_r();
  static constexpr u32 n2 = -u64(mod) % mod;
  static_assert(mod < (1 << 30), "invalid, mod >= 2 ^ 30");
  static_assert((mod & 1) == 1, "invalid, mod % 2 == 0");
  static_assert(r * mod == 1, "this code has bugs.");

  u32 a;

  constexpr LazyMontgomeryModInt() : a(0) {}
  constexpr LazyMontgomeryModInt(const int64_t &b)
      : a(reduce(u64(b % mod + mod) * n2)){};

  static constexpr u32 reduce(const u64 &b) {
    return (b + u64(u32(b) * u32(-r)) * mod) >> 32;
  }

  constexpr mint &operator+=(const mint &b) {
    if (i32(a += b.a - 2 * mod) < 0) a += 2 * mod;
    return *this;
  }

  constexpr mint &operator-=(const mint &b) {
    if (i32(a -= b.a) < 0) a += 2 * mod;
    return *this;
  }

  constexpr mint &operator*=(const mint &b) {
    a = reduce(u64(a) * b.a);
    return *this;
  }

  constexpr mint &operator/=(const mint &b) {
    *this *= b.inverse();
    return *this;
  }

  constexpr mint operator+(const mint &b) const { return mint(*this) += b; }
  constexpr mint operator-(const mint &b) const { return mint(*this) -= b; }
  constexpr mint operator*(const mint &b) const { return mint(*this) *= b; }
  constexpr mint operator/(const mint &b) const { return mint(*this) /= b; }
  constexpr bool operator==(const mint &b) const {
    return (a >= mod ? a - mod : a) == (b.a >= mod ? b.a - mod : b.a);
  }
  constexpr bool operator!=(const mint &b) const {
    return (a >= mod ? a - mod : a) != (b.a >= mod ? b.a - mod : b.a);
  }
  constexpr mint operator-() const { return mint() - mint(*this); }
  constexpr mint operator+() const { return mint(*this); }

  constexpr mint pow(u64 n) const {
    mint ret(1), mul(*this);
    while (n > 0) {
      if (n & 1) ret *= mul;
      mul *= mul;
      n >>= 1;
    }
    return ret;
  }

  constexpr mint inverse() const {
    int x = get(), y = mod, u = 1, v = 0, t = 0, tmp = 0;
    while (y > 0) {
      t = x / y;
      x -= t * y, u -= t * v;
      tmp = x, x = y, y = tmp;
      tmp = u, u = v, v = tmp;
    }
    return mint{u};
  }

  friend ostream &operator<<(ostream &os, const mint &b) {
    return os << b.get();
  }

  friend istream &operator>>(istream &is, mint &b) {
    int64_t t;
    is >> t;
    b = LazyMontgomeryModInt<mod>(t);
    return (is);
  }

  constexpr u32 get() const {
    u32 ret = reduce(a);
    return ret >= mod ? ret - mod : ret;
  }

  static constexpr u32 get_mod() { return mod; }
};
namespace acl {
/*
  <fenwick tree>
    -
    [実装/関数]
        - fenwick_tree<T> fw(int n) : 長さnの配列(初期値0)を作る
        - void fw.add(int p, T x) : a[p] += x をする
        - T fw.sum(int l int r) : a[l]+ ... + a[r-1] を返す Tが整数型なら，オーバーフローした時に
            mod 2^bit で等しい値を返す
    [計算時間]
        -

    [備考]
        -

    [参照]
        - https://atcoder.github.io/ac-library/production/document_ja/fenwicktree.html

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

// Reference: https://en.wikipedia.org/wiki/Fenwick_tree
template <class T> struct fenwick_tree {
    using U = internal::to_unsigned_t<T>;

  public:
    fenwick_tree() : _n(0) {}
    fenwick_tree(int n) : _n(n), data(n) {}

    void add(int p, T x) {
        assert(0 <= p && p < _n);
        p++;
        while (p <= _n) {
            data[p - 1] += U(x);
            p += p & -p;
        }
    }

    T sum(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        return sum(r) - sum(l);
    }

  private:
    int _n;
    std::vector<U> data;

    U sum(int r) {
        U s{};
        while (r > 0) {
            s += data[r - 1];
            r -= r & -r;
        }
        return s;
    }
};

} // namespace acl


using mint = LazyMontgomeryModInt<998244353>;
struct Rect {
    int l, d, r, u;
};
struct Update {
    Rect box;
    mint weight;
};
struct Coeff {
    mint xy = 0, x = 0, y = 0, c = 0;
    Coeff& operator+=(const Coeff& b) {
        xy += b.xy;
        x += b.x;
        y += b.y;
        c += b.c;
        return *this;
    }
    Coeff operator-(const Coeff& b) const { return {xy - b.xy, x - b.x, y - b.y, c - b.c}; }
    mint eval(mint a, mint b) const { return (xy * b + x) * a + y * b + c; }
};
vector<mint> rectangle_sums(const vector<Update>& updates, const vector<Rect>& queries) {
    struct Corner {
        int x, y;
        mint w;
    };
    struct Event {
        int x, d, u, sign, id;
    };
    vector<int> ys;
    vector<Corner> points;
    vector<Event> events;
    for (auto [r, w] : updates) {
        ys.push_back(r.d);
        ys.push_back(r.u);
        points.push_back({r.l, r.d, w});
        points.push_back({r.r, r.u, w});
        points.push_back({r.l, r.u, -w});
        points.push_back({r.r, r.d, -w});
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    auto rank = [&](int y) { return int(lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
    for (int i = 0; i < (int)queries.size(); i++) {
        auto [l, d, r, u] = queries[i];
        events.push_back({l, d, u, -1, i});
        events.push_back({r, d, u, 1, i});
    }
    auto by_x = [](const auto& a, const auto& b) { return a.x < b.x; };
    sort(points.begin(), points.end(), by_x);
    sort(events.begin(), events.end(), by_x);
    acl::fenwick_tree<Coeff> bit(ys.size());
    vector<mint> ans(queries.size());
    int j = 0;
    for (auto [x, d, u, sign, id] : events) {
        while (j < (int)points.size() && points[j].x < x) {
            auto [a, b, w] = points[j++];
            bit.add(rank(b), {w, -w * b, -w * a, w * a * b});
        }
        auto prefix = [&](int y) { return bit.sum(0, rank(y)).eval(x, y); };
        ans[id] += (prefix(u) - prefix(d)) * sign;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<Update> updates(n);
    vector<Rect> queries(q);
    for (auto& [box, w] : updates) cin >> box.l >> box.d >> box.r >> box.u >> w;
    for (auto& [l, d, r, u] : queries) cin >> l >> d >> r >> u;
    for (auto v : rectangle_sums(updates, queries)) cout << v << '\n';
}
