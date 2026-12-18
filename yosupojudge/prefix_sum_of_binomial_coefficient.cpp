/*
  <Prefix Sum of Binomial Coefficient>
    Σ_{i=0}^k C(n,i) を多数の (n,k) に対して計算する．
    Pascal の等式 S(n+1,k)=2S(n,k)−C(n,k) と k 方向の差分で，隣接する質問に O(1) で移る．
    binomial_prefix(queries) は Mo の順序で処理し入力順に返す．最大 n を N として O(N√Q+Q log Q)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient

    [関数の引数と返り値]
      main() → int  各質問に対する二項係数の累積和を出力する．正常終了時は 0．
      binomial_prefix(const vector<pair<int, int>>& queries) → vector<mint>
        各 (n,k) に対する Σ_{i=0}^k C(n,i) を入力順に並べた列．
      C(int n, int k)（binomial_prefix 内） → mint  二項係数 C(n,k)．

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


using mint = LazyMontgomeryModInt<998244353>;
vector<mint> binomial_prefix(const vector<pair<int, int>>& queries) {
    int limit = 0, q = queries.size();
    for (auto [n, k] : queries) limit = max(limit, n);
    vector<mint> fact(limit + 1, 1), inv(limit + 1);
    for (int i = 1; i <= limit; i++) fact[i] = fact[i - 1] * mint(i);
    inv[limit] = fact[limit].inverse();
    for (int i = limit; i; i--) inv[i - 1] = inv[i] * mint(i);
    auto C = [&](int n, int k) { return k < 0 || k > n ? mint(0) : fact[n] * inv[k] * inv[n - k]; };
    vector<int> id(q);
    iota(id.begin(), id.end(), 0);
    int w = max(1, int(limit / sqrt(max(q, 1))));
    sort(id.begin(), id.end(), [&](int i, int j) {
        auto [x, y] = queries[i];
        auto [u, v] = queries[j];
        if (x / w != u / w) return x / w < u / w;
        return (x / w) % 2 ? y > v : y < v;
    });
    int n = 0, k = 0;
    mint s = 1, half = mint(2).inverse();
    vector<mint> ans(q);
    for (int i : id) {
        auto [a, b] = queries[i];
        while (n < a) {
            s = s + s - C(n, k);
            ++n;
        }
        while (n > a) {
            --n;
            s = (s + C(n, k)) * half;
        }
        while (k < b) {
            ++k;
            s += C(n, k);
        }
        while (k > b) {
            s -= C(n, k);
            --k;
        }
        ans[i] = s;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    vector<pair<int, int>> q(t);
    for (auto& [n, k] : q) cin >> n >> k;
    for (auto x : binomial_prefix(q)) cout << x << '\n';
}
