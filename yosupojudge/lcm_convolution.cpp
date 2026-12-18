/*
  <Lcm Convolution>
    1 から n までの添字の最小公倍数ごとに，対応する係数の積を足し合わせる．
    lcm_convolution(a,b) は長さ n+1 の配列を取り，添字 0 は使わない．時間 O(n log log n)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp (LazyMontgomeryModInt), convolution/gcd-lcm.cpp
    https://judge.yosupo.jp/problem/lcm_convolution

    [関数の引数と返り値]
      main() → int  添字の最小公倍数ごとの積和を出力する．正常終了時は 0．
      prime_enumerate(int N) → vector<int>  N 以下の素数を昇順に並べた列．
      gcd_convolution(const vector<mint>& a, const vector<mint>& b) → vector<mint>
        gcd(i,j)=k ごとに a[i]b[j] を合計した列．
      lcm_convolution(const vector<mint>& a, const vector<mint>& b) → vector<mint>
        lcm(i,j)=k ごとに a[i]b[j] を合計した列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．

    divisor_transform
      zeta_transform(vector<T>& a) → void  a[i] を添字 i の約数上の和に変換する．
      mobius_transform(vector<T>& a) → void  約数方向のゼータ変換をその場で元に戻す．
      zeta_transform(map<I, T>& a) → void  a[i] を添字 i の約数上の和に変換する．
      mobius_transform(map<I, T>& a) → void  約数方向のゼータ変換をその場で元に戻す．

    multiple_transform
      zeta_transform(vector<T>& a) → void  a[i] を添字 i の倍数上の和に変換する．
      mobius_transform(vector<T>& a) → void  倍数方向のゼータ変換をその場で元に戻す．
      zeta_transform(map<I, T>& a) → void  a[i] を添字 i の倍数上の和に変換する．
      mobius_transform(map<I, T>& a) → void  倍数方向のゼータ変換をその場で元に戻す．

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
//https://aprilganmo.hatenablog.com/entry/2020/07/24/190816

/*
[実装/関数]
        - vector<int> prime_enumerate(int N)
            : N 以下の素数を列挙して返す．
              divisor_transform / multiple_transform の vector 版の前処理として使う．

        - divisor_transform::zeta_transform(vector<T>& a)
            : 約数方向のゼータ変換を行う．
              変換後は
                  a[i] = sum_{d | i} a_old[d]
              となる．
              配列は 1-indexed として扱うため，a[0] は使わない．

        - divisor_transform::mobius_transform(vector<T>& a)
            : divisor_transform::zeta_transform の逆変換を行う．
              すなわち，約数方向のメビウス変換を行う．

        - multiple_transform::zeta_transform(vector<T>& a)
            : 倍数方向のゼータ変換を行う．
              変換後は
                  a[i] = sum_{i | m} a_old[m]
              となる．ただし m は配列の範囲内，すなわち 1 <= m < a.size()．
              配列は 1-indexed として扱うため，a[0] は使わない．

        - multiple_transform::mobius_transform(vector<T>& a)
            : multiple_transform::zeta_transform の逆変換を行う．
              すなわち，倍数方向のメビウス変換を行う．

        - divisor_transform::zeta_transform(map<I,T>& a)
            : map に含まれる添字集合上で，約数方向のゼータ変換を行う．
              変換後は
                  a[i] = sum_{d | i, d が map に存在} a_old[d]
              となる．
              添字全体ではなく，map に存在するキーだけを対象にする．

        - divisor_transform::mobius_transform(map<I,T>& a)
            : map 版の divisor_transform::zeta_transform の逆変換を行う．

        - multiple_transform::zeta_transform(map<I,T>& a)
            : map に含まれる添字集合上で，倍数方向のゼータ変換を行う．
              変換後は
                  a[i] = sum_{i | m, m が map に存在} a_old[m]
              となる．

        - multiple_transform::mobius_transform(map<I,T>& a)
            : map 版の multiple_transform::zeta_transform の逆変換を行う．

        - vector<mint> gcd_convolution(const vector<mint>& a, const vector<mint>& b)
            : gcd 畳み込みを計算する．
              返り値 c は
                  c[i] = sum_{gcd(j,k)=i} a[j] b[k]
              を満たす．
              a,b は同じ長さである必要がある．
              配列は 1-indexed として扱うため，通常 a[0], b[0] は 0 にしておく．

        - vector<mint> lcm_convolution(const vector<mint>& a, const vector<mint>& b)
            : lcm 畳み込みを計算する．
              返り値 c は
                  c[i] = sum_{lcm(j,k)=i} a[j] b[k]
              を満たす．
              a,b は同じ長さである必要がある．
              配列は 1-indexed として扱うため，通常 a[0], b[0] は 0 にしておく．

    [計算時間]
        - prime_enumerate(N)
            : O(N log log N) 程度

        - vector 版 zeta_transform / mobius_transform
            : O(N log log N)
              ただし N = a.size() - 1．

        - map 版 zeta_transform / mobius_transform
            : O(M^2)
              ただし M = map に含まれる要素数．

        - gcd_convolution
            : O(N log log N)
              ただし N = a.size() - 1．

        - lcm_convolution
            : O(N log log N)
              ただし N = a.size() - 1．

    [備考]
        - vector 版では a[0] は使わない．
          実際の値は a[1],...,a[N] に入れる．

        - gcd_convolution では multiple_transform を使う．
          これは
              A[i] = sum_{i | j} a[j]
          とすると，A[i]B[i] は gcd が i の倍数である組の総和になるため，
          最後に倍数方向のメビウス変換を行えば gcd がちょうど i の組だけが残るためである．

        - lcm_convolution では divisor_transform を使う．
          これは
              A[i] = sum_{j | i} a[j]
          とすると，A[i]B[i] は lcm が i の約数である組の総和になるため，
          最後に約数方向のメビウス変換を行えば lcm がちょうど i の組だけが残るためである．

        - map 版は，約数全体や倍数全体を配列として持つのではなく，
          map に存在するキーだけを対象に変換する．
          n の約数集合上だけで変換したい場合などに使える．

        - 型 T, mint は +=, -=, *= が定義されている必要がある．
          modint や long long などで利用できる．

<ゼータ変換>
    A -> B_i = \sum(A_j | i|j)
    (約数集合での上位集合に対するゼータ変換 : iの倍数全体に対する総和を保存する)

    - 倍数変換(自身の上位集合に対する)/約数変換(自身の下位集合に対する)とも言ったりする

    - メビウス変換はこの逆

     - 長さnの配列a,bがあったときに，これらをゼータ変換してA,Bを得た時，{A_iB_i}_iを
    メビウス変換すると配列CがC_i = \sum_{gcd(j,k)=i} A_j B_k として得られる
    (gcd畳み込み)

<実装>
    (1) f(i) (1<=i<=n)が与えられた時にg(j)(1<=j<=n)を求める
    (2) f(i) (i|nまたはn|i)が与えられた時にg(n)を求める
    ((1)がO(nloglogn), (2)がO((nの約数の個数)^2))

    - A,Bを0-indexedとして変換を行うので，A[0]=0としておく．(Aの中身はA[1]から書き始める)
*/

//前準備(エラトステネスの篩)
vector<int> prime_enumerate(int N) {
  vector<bool> sieve(N / 3 + 1, 1);
  for (int p = 5, d = 4, i = 1, sqn = sqrt(N); p <= sqn; p += d = 6 - d, i++) {
    if (!sieve[i]) continue;
    for (int q = p * p / 3, r = d * p / 3 + (d * p % 3 == 2), s = 2 * p,
             qe = sieve.size();
         q < qe; q += r = s - r)
      sieve[q] = 0;
  }
  vector<int> ret{2, 3};
  for (int p = 5, d = 4, i = 1; p <= N; p += d = 6 - d, i++)
    if (sieve[i]) ret.push_back(p);
  while (!ret.empty() && ret.back() > N) ret.pop_back();
  return ret;
}


struct divisor_transform {
  template <typename T>
  static void zeta_transform(vector<T> &a) {
    int N = a.size() - 1;
    auto sieve = prime_enumerate(N);
    for (auto &p : sieve)
      for (int k = 1; k * p <= N; ++k) a[k * p] += a[k];
  }
  template <typename T>
  static void mobius_transform(vector<T> &a) {
    int N = a.size() - 1;
    auto sieve = prime_enumerate(N);
    for (auto &p : sieve)
      for (int k = N / p; k > 0; --k) a[k * p] -= a[k];
  }

  template <typename I, typename T>
  static void zeta_transform(map<I, T> &a) {
    for (auto p = rbegin(a); p != rend(a); p++)
      for (auto &x : a) {
        if (p->first == x.first) break;
        if (p->first % x.first == 0) p->second += x.second;
      }
  }
  template <typename I, typename T>
  static void mobius_transform(map<I, T> &a) {
    for (auto &x : a) {
      for (auto p = rbegin(a); p != rend(a); p++) {
        if (x.first == p->first) break;
        if (p->first % x.first == 0) p->second -= x.second;
      }
    }
  }
};

struct multiple_transform {
  template <typename T>
  static void zeta_transform(vector<T> &a) {
    int N = a.size() - 1;
    auto sieve = prime_enumerate(N);
    for (auto &p : sieve)
      for (int k = N / p; k > 0; --k) a[k] += a[k * p];
  }
  template <typename T>
  static void mobius_transform(vector<T> &a) {
    int N = a.size() - 1;
    auto sieve = prime_enumerate(N);
    for (auto &p : sieve)
      for (int k = 1; k * p <= N; ++k) a[k] -= a[k * p];
  }

  template <typename I, typename T>
  static void zeta_transform(map<I, T> &a) {
    for (auto &x : a)
      for (auto p = rbegin(a); p->first != x.first; p++)
        if (p->first % x.first == 0) x.second += p->second;
  }
  template <typename I, typename T>
  static void mobius_transform(map<I, T> &a) {
    for (auto p1 = rbegin(a); p1 != rend(a); p1++)
      for (auto p2 = rbegin(a); p2 != p1; p2++)
        if (p2->first % p1->first == 0) p1->second -= p2->second;
  }
};

template <typename mint>
vector<mint> gcd_convolution(const vector<mint>& a, const vector<mint>& b) {
  assert(a.size() == b.size());
  auto s = a, t = b;
  multiple_transform::zeta_transform(s);
  multiple_transform::zeta_transform(t);
  for (int i = 0; i < (int)a.size(); i++) s[i] *= t[i];
  multiple_transform::mobius_transform(s);
  return s;
}

template <typename mint>
vector<mint> lcm_convolution(const vector<mint>& a, const vector<mint>& b) {
  assert(a.size() == b.size());
  auto s = a, t = b;
  divisor_transform::zeta_transform(s);
  divisor_transform::zeta_transform(t);
  for (int i = 0; i < (int)a.size(); i++) s[i] *= t[i];
  divisor_transform::mobius_transform(s);
  return s;
}



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<mint> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    auto c = lcm_convolution(a, b);
    c.erase(c.begin());
    print_vec(c);
}
