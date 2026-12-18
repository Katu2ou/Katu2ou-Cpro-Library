/*
  <Unionfind with Potential (Non-Commutative Group)>
    WeightedUnionFind を非可換群に拡張する．各頂点に親からその頂点への右乗算行列を記録する．
    merge(v,u,x) で a[u] = a[v] x を指定する．既存の制約と矛盾する場合は false を返して保持する．
    diff(v,u) は a[v]^(−1) a[u]．各行列は行列式 1，法は 998244353．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp (LazyMontgomeryModInt), data-structure/weighted-unionfind.cpp
    https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group

    [関数の引数と返り値]
      main() → int  行列の制約の整合性と，求められる場合の相対行列を出力する．正常終了時は 0．

    Mat
      inv() → Mat  行列の逆行列．
      operator*(const Mat& y) → Mat  右から引数の行列を掛けた行列積．
      operator==(const Mat& y) → bool  左右の値を比較した真偽値．

    WeightedUnionFind
      WeightedUnionFind(int n)  指定した個数の要素をそれぞれ独立な集合にする．
      find(int v) → int  指定要素が属する集合の代表．
      diff(int a, int b) → Mat  同じ成分の頂点 a,b に対する weight[a] の逆行列と weight[b] の積．
      merge(int a, int b, Mat x) → bool  a から b への右乗算行列を x に制約し，矛盾なく併合できるかを返す．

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
using mint = LazyMontgomeryModInt<998244353>;


struct Mat {
    mint a = 1, b = 0, c = 0, d = 1;
    Mat inv() const { return {d, -b, -c, a}; }
    Mat operator*(const Mat& y) const {
        return {a * y.a + b * y.c, a * y.b + b * y.d, c * y.a + d * y.c, c * y.b + d * y.d};
    }
    bool operator==(const Mat& y) const { return a == y.a && b == y.b && c == y.c && d == y.d; }
};
struct WeightedUnionFind {
    vector<int> parent;
    vector<Mat> weight;
    explicit WeightedUnionFind(int n) : parent(n, -1), weight(n) {}
    int find(int v) {
        if (parent[v] < 0) return v;
        int p = parent[v], r = find(p);
        weight[v] = weight[p] * weight[v];
        return parent[v] = r;
    }
    Mat diff(int a, int b) {
        find(a);
        find(b);
        return weight[a].inv() * weight[b];
    }
    bool merge(int a, int b, Mat x) {
        int u = find(a), v = find(b);
        if (u == v) return diff(a, b) == x;
        x = weight[a] * x * weight[b].inv();
        if (parent[u] > parent[v]) {
            swap(u, v);
            x = x.inv();
        }
        parent[u] += parent[v];
        parent[v] = u;
        weight[v] = x;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    WeightedUnionFind uf(n);
    while (q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 0) {
            Mat x;
            cin >> x.a >> x.b >> x.c >> x.d;
            cout << uf.merge(v, u, x) << '\n';
        } else if (uf.find(v) != uf.find(u))
            cout << "-1\n";
        else {
            auto x = uf.diff(v, u);
            cout << x.a << ' ' << x.b << ' ' << x.c << ' ' << x.d << '\n';
        }
    }
}
