/*
  <Hafnian of Matrix>
    偶数次の対称行列に対し，完全マッチングごとの辺重みの積を足し合わせる．
    頂点を 2 個ずつ除去し，両者を直接結ぶ寄与と残った 2 頂点を介する寄与をまとめる．
    部分集合ゼータ変換の各枝を深さ優先で評価し，最後に包除で必要な係数を取り出す．
    n ≤ 38，対角成分は使わない．時間 O(n² 2^(n/2))，作業領域 O(n⁴)．

    [利用方法]
    hafnian(a) は法 998244353 の値を返す．

    [移植元]
    suisen-cp の頂点対の除去式を基に，深さごとに作業領域を再利用する形に変更した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/library/linear_algebra/hafnian.hpp (CC0-1.0)
    使用ライブラリ  fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/hafnian_of_matrix

    [関数の引数と返り値]
      main() → int  行列のハフニアンを出力する．正常終了時は 0．
      hafnian(const vector<vector<mint>>& a) → mint  行列 a の完全マッチングの重みの積和．
      add_product(Poly& dst, const Poly& f, const Poly& g, int k)（hafnian 内） → void
        f と g の積を必要な次数まで dst に加算する．
      dfs(auto&& self, const State& cur, int k)（hafnian 内） → mint  状態 cur の第 k 段階以降を再帰的に処理した寄与．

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
mint hafnian(const vector<vector<mint>>& a) {
    int n = a.size();
    assert(n % 2 == 0 && n <= 38);
    if (n == 0) return 1;
    constexpr int limit = 19;
    using Poly = array<mint, limit>;
    struct State {
        Poly h{};
        Poly p[38][38]{};
    };
    int d = n / 2 - 1;
    vector<State> pool(d + 1);
    pool[0].h[0] = 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++) pool[0].p[i][j][0] = a[i][j];
    // dst += z*f*g (mod z^(k+2))
    auto add_product = [](Poly& dst, const Poly& f, const Poly& g, int k) {
        for (int i = 0; i <= k; i++)
            for (int j = 0; j <= k - i; j++) dst[i + j + 1] += f[i] * g[j];
    };
    auto dfs = [&](auto&& self, const State& cur, int k) -> mint {
        if (k == d) {
            mint ans = 0;
            for (int i = 0; i <= d; i++) ans += cur.h[i] * cur.p[1][0][d - i];
            return ans;
        }
        // 消す頂点対を選ばない枝では状態を変更せず，選ぶ枝だけを次の領域に作る．
        mint skip = self(self, cur, k + 1);
        State& next = pool[k + 1];
        int l = n - 2 * k - 2, r = l + 1;
        next.h = cur.h;
        add_product(next.h, cur.h, cur.p[r][l], k);
        for (int i = 0; i < l; i++)
            for (int j = 0; j < i; j++) {
                auto& x = next.p[i][j];
                x = cur.p[i][j];
                add_product(x, cur.p[l][i], cur.p[r][j], k);
                add_product(x, cur.p[l][j], cur.p[r][i], k);
            }
        return self(self, next, k + 1) - skip;
    };
    return dfs(dfs, pool[0], 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<mint>> a(n, vector<mint>(n));
    for (auto& row : a)
        for (auto& x : row) cin >> x;
    cout << hafnian(a) << '\n';
}
