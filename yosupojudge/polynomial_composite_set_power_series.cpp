/*
  <Polynomial Composite Set Power Series>
    多項式 f と集合冪級数 s の合成 f(s) を求める．f の係数は次数の昇順で渡す．
    Horner 法で s[0] における n 階までの導関数を求め，set_compose に渡す．
    導関数の準備には O(M(n+1)) 時間が必要．
    係数の添字は部分集合のビットマスク．set_compose は時間 O(n²2^n)，領域 O(n2^n)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/polynomial_composite_set_power_series

    [関数の引数と返り値]
      main() → int  集合冪級数へ多項式を代入した係数列を出力する．正常終了時は 0．
      subset_product(const vector<mint>& a, const vector<mint>& b, int n) → vector<mint>
        n 要素の集合上で，添字 S ごとに Σ_{T⊆S} a[T]b[S−T] を並べた列．
      set_compose(const vector<mint>& s, const vector<mint>& derivatives) → vector<mint>
        集合冪級数 s に原点での導関数値 derivatives で指定した関数を合成した係数列．
      polynomial_composite(const vector<mint>& f, const vector<mint>& s) → vector<mint>
        集合冪級数 s に多項式 f を代入した f(s) の係数列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．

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

template <class T>
void print_vec(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}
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
// 要素数別に部分集合ゼータ変換し，積の後に Möbius 反転する．
vector<mint> subset_product(const vector<mint>& a, const vector<mint>& b, int n) {
    int m = 1 << n, w = n + 1;
    vector<mint> f(m * w), g(m * w);
    for (int i = 0; i < m; i++) {
        int k = w * i + __builtin_popcount(i);
        f[k] = a[i];
        g[k] = b[i];
    }
    for (int s = w; s < m * w; s *= 2)
        for (int i = 0; i < m * w; i += 2 * s)
            for (int j = i; j < i + s; j++) {
                f[j + s] += f[j];
                g[j + s] += g[j];
            }
    for (int i = 0; i < m; i++) {
        int t = __builtin_popcount(i), offset = i * w;
        for (int d = n; d >= 0; d--) {
            mint val = 0;
            for (int k = max(0, d - t); k <= min(t, d); k++)
                val += f[offset + k] * g[offset + d - k];
            f[offset + d] = val;
        }
    }
    for (int s = w; s < m * w; s *= 2)
        for (int i = 0; i < m * w; i += 2 * s)
            for (int j = i; j < i + s; j++) f[j + s] -= f[j];
    vector<mint> c(m);
    for (int i = 0; i < m; i++) c[i] = f[i * w + __builtin_popcount(i)];
    return c;
}

// derivatives[j] = f^(j)(s[0]) を与える．
// 新しい変数を t として s=u+tv と書くと t²=0 より f(s)=f(u)+t v f'(u)．
vector<mint> set_compose(const vector<mint>& s, const vector<mint>& derivatives) {
    int n = __builtin_ctz(s.size());
    vector<vector<mint>> dp(n + 1);
    for (int j = 0; j <= n; j++) dp[j] = {derivatives[j]};
    for (int i = 0; i < n; i++) {
        int step = 1 << i;
        vector<mint> v(s.begin() + step, s.begin() + 2 * step);
        for (int j = 0; j < n - i; j++) {
            auto high = subset_product(dp[j + 1], v, i);
            dp[j].insert(dp[j].end(), high.begin(), high.end());
        }
    }
    return move(dp[0]);
}

vector<mint> polynomial_composite(const vector<mint>& f, const vector<mint>& s) {
    int n = __builtin_ctz(s.size());
    vector<mint> d(n + 1);
    for (int i = (int)f.size() - 1; i >= 0; --i) {
        for (int j = n; j >= 1; --j) d[j] = d[j] * s[0] + d[j - 1] * j;
        d[0] = d[0] * s[0] + f[i];
    }
    return set_compose(s, d);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;
    vector<mint> f(m), s(1 << n);
    for (auto& x : f) cin >> x;
    for (auto& x : s) cin >> x;
    print_vec(polynomial_composite(f, s));
}
