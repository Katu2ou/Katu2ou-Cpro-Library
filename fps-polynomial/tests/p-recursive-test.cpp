/*
  P-recursive 数列 (p-recursive.cpp) の検証。
  独立した逐次計算との比較、既知の数列、初期項を多く与える場合、疎で階数の大きい漸化式、
  法をまたぐ添字、固定/動的 mod、合成数 mod での列挙、巨大な添字を検査する。
*/
#define FPS_NO_DEFAULT_ALIASES
#include "../p-recursive.cpp"
#include <optional>
#include <random>

template <class M> using F = FormalPowerSeries<M>;

// ライブラリの差分表・一括逆元を使わない、Horner 法と逐次除算による参照実装。
template <class M>
M slow_eval(const F<M>& f, long long n) {
  M value = 0;
  for (int i = (int)f.size()-1; i >= 0; --i) value = value*M(n)+f[i];
  return value;
}

template <class M>
optional<vector<M>> slow_table(long long N, const vector<F<M>>& Q, vector<M> a) {
  const long long m = (long long)a.size();
  a.resize(N+1);
  for (long long n = m; n <= N; ++n) {
    M lead = slow_eval(Q[0], n), value = 0;
    if (lead == M(0)) return nullopt;
    for (size_t j = 1; j < Q.size(); ++j)
      if (!Q[j].empty()) value -= slow_eval(Q[j], n)*a[n-j];
    a[n] = value/lead;
  }
  return a;
}

template <class M>
int random_cases(uint32_t seed) {
  std::mt19937 rng(seed);
  int compared = 0;
  for (int trial = 0; trial < 160; ++trial) {
    const int k = rng()%5, d = rng()%5, extra = rng()%4;
    const int N = trial < 12 ? trial : trial%5 == 0 ? 2000+rng()%1500 : rng()%700;
    vector<F<M>> Q(k+1);
    for (auto& f : Q) {
      f.resize(1+rng()%(d+1));
      for (auto& c : f) c = M(rng()%31);
      if (rng()%6 == 0) f.clear();            // 途中の零多項式
      if (rng()%5 == 0) f.resize(f.size()+2); // 末尾の 0
    }
    Q[0] = {M(1+rng()%30)};
    if (trial%2) {
      // 定数でない Q_0。分母が零になる場合は参照実装が nullopt を返すので除外する。
      Q[0].resize(1+rng()%(d+1));
      for (auto& c : Q[0]) c = M(rng()%31);
    } else if (trial%8 == 0) {
      Q[0] = {M(trial%16 ? 1 : -1)};          // 逆元を使わない経路
    }
    Q[0].shrink();
    if (Q[0].empty()) Q[0] = {M(1)};          // 小さい法で係数が 0 に潰れた場合
    if (trial%3 == 0) Q[0].resize(Q[0].size()+1);
    if (trial%7 == 0) Q.resize(Q.size()+2);   // 末尾の零多項式
    vector<M> a(k+extra);
    for (auto& c : a) c = M(rng()%31);
    auto expected = slow_table(N, Q, a);
    if (!expected) continue;
    ++compared;
    assert(p_recursive_table(N, Q, a) == *expected);
    for (int n : {0, (int)a.size()-1, (int)a.size(), N/2, N-1, N})
      if (0 <= n && n <= N) assert(p_recursive_term(n, Q, a) == (*expected)[n]);
  }
  return compared;
}

template <class M>
void known_sequences() {
  const bool large = M::get_mod() > 1000;
  // 階乗
  vector<F<M>> factorial = {{1}, {0,-1}};
  vector<M> one = {1};
  auto fact = p_recursive_table(20, factorial, one);
  M f = 1;
  for (int n = 0; n <= 20; ++n) {
    if (n) f *= M(n);
    assert(fact[n] == f && p_recursive_term(n, factorial, one) == f);
  }
  // 波括弧で直接渡す形と、fps を初期項に渡す形。
  assert(p_recursive_term<M>(10, {{1}, {0,-1}}, {1}) == M(3628800));
  assert(p_recursive_table<M>(10, {{1}, {0,-1}}, {1}).back() == M(3628800));
  assert(p_recursive_term(10, factorial, F<M>{1}) == M(3628800));
  assert(p_recursive_table(10, factorial, F<M>{1}).back() == M(3628800));
  if (!large) return;
  // Catalan 数 (n+1) C_n = (4n-2) C_(n-1)
  vector<F<M>> catalan = {{1,1}, {2,-4}};
  const vector<long long> c = {1,1,2,5,14,42,132,429,1430,4862,16796};
  auto ct = p_recursive_table(10, catalan, one);
  for (int n = 0; n <= 10; ++n) assert(ct[n] == M(c[n]));
  // Motzkin 数 (n+2) M_n = (2n+1) M_(n-1) + (3n-3) M_(n-2)
  vector<F<M>> motzkin = {{2,1}, {-1,-2}, {3,-3}};
  const vector<long long> mz = {1,1,2,4,9,21,51,127,323,835,2188};
  auto mt = p_recursive_table(10, motzkin, vector<M>{1,1});
  for (int n = 0; n <= 10; ++n) {
    assert(mt[n] == M(mz[n]));
    assert(p_recursive_term(n, motzkin, vector<M>{1,1}) == M(mz[n]));
  }
  // 撹乱順列 D_n = (n-1)(D_(n-1) + D_(n-2))
  vector<F<M>> derangement = {{1}, {1,-1}, {1,-1}};
  const vector<long long> dr = {1,0,1,2,9,44,265,1854,14833,133496,1334961};
  auto dt = p_recursive_table(10, derangement, vector<M>{1,0});
  for (int n = 0; n <= 10; ++n) assert(dt[n] == M(dr[n]));
  // 中央二項係数 n C(2n,n) = (4n-2) C(2n-2,n-1)。Q_0(0)=0 だが n>=1 でしか使わない。
  vector<F<M>> central = {{0,1}, {2,-4}};
  const vector<long long> cb = {1,2,6,20,70,252,924,3432,12870};
  auto cbt = p_recursive_table(8, central, one);
  for (int n = 0; n <= 8; ++n) assert(cbt[n] == M(cb[n]));
  // 大きな添字: 列挙の末尾と √N 側の一致。Motzkin は 3 ブロック以上、端数あり。
  for (int N : {1023, 1024, 1025, 2048, 300001}) {
    auto table = p_recursive_table(N, motzkin, vector<M>{1,1});
    for (int n : {N, N-1, N/2, N/3})
      assert(p_recursive_term(n, motzkin, vector<M>{1,1}) == table[n]);
  }
}

template <class M>
void edge_cases() {
  const bool large = M::get_mod() > 1000;
  // N < a.size() は初期項を返すだけ。使わない範囲の Q_0 の零点は問題にしない。
  vector<F<M>> Q = {{0}, {1}, {1}};
  Q[0] = {0, 0, 1}; // n^2: n=0 で零
  vector<M> a = {3, 1, 4, 1, 5};
  for (int n = 0; n < 5; ++n) {
    assert(p_recursive_term(n, Q, a) == a[n]);
    assert(p_recursive_table(n, Q, a) == vector<M>(a.begin(), a.begin()+n+1));
  }
  // 階数 0: Q_0(n) a_n = 0 なので初期項より先はすべて 0。
  vector<F<M>> zero_order = {{1,1}};
  assert(p_recursive_table(6, zero_order, vector<M>{7,8}) == vector<M>({7,8,0,0,0,0,0}));
  assert(p_recursive_term(6, zero_order, vector<M>{7,8}) == M(0));
  assert(p_recursive_term(1, zero_order, vector<M>{7,8}) == M(8));
  if (!large) return;
  // 小さい n で Q_0(n)=0 となる漸化式。初期項を余分に与えて n>=4 から使う。
  // (n-3) a_n = a_(n-1), a_3 = 1 より a_n = 1/(n-3)!。
  vector<F<M>> shifted = {{-3,1}, {-1}};
  vector<M> init = {5, 7, 11, 1};
  auto expected = slow_table(3000, shifted, init);
  assert(expected && p_recursive_table(3000, shifted, init) == *expected);
  M inverse_factorial = 1;
  for (int n = 4; n <= 3000; ++n) inverse_factorial /= M(n-3);
  assert((*expected)[3000] == inverse_factorial);
  for (int n : {3, 4, 5, 100, 2999, 3000})
    assert(p_recursive_term(n, shifted, init) == (*expected)[n]);
  // 階数が大きく非零の Q_j が少ない漸化式。零多項式を読み飛ばして列挙する。
  const int k = 5000, N = 20000;
  vector<F<M>> sparse(k+1);
  sparse[0] = {1, 2};
  sparse[1] = {3, 0, 1};
  sparse[1234] = {5};
  sparse[k] = {-7, 1, 0, 2};
  vector<M> wide(k+3);
  std::mt19937 rng(92117);
  for (auto& x : wide) x = M(rng()%1000);
  auto slow = slow_table(N, sparse, wide);
  assert(slow && p_recursive_table(N, sparse, wide) == *slow);
}

// 素数でない法。Q_0 = ±1 なら逆元を使わないので、体でなくても列挙できる。
struct Ring {
  static inline unsigned long long mod = 1;
  unsigned long long v = 0;
  Ring() {}
  Ring(long long x) : v((x % (long long)mod + (long long)mod) % (long long)mod) {}
  Ring& operator+=(const Ring& o) { v += o.v; if (v >= mod) v -= mod; return *this; }
  Ring& operator-=(const Ring& o) { v += mod-o.v; if (v >= mod) v -= mod; return *this; }
  Ring& operator*=(const Ring& o) { v = v*o.v%mod; return *this; }
  Ring operator+(const Ring& o) const { return Ring(*this) += o; }
  Ring operator-(const Ring& o) const { return Ring(*this) -= o; }
  Ring operator*(const Ring& o) const { return Ring(*this) *= o; }
  Ring operator-() const { return Ring() - *this; }
  bool operator==(const Ring& o) const { return v == o.v; }
  bool operator!=(const Ring& o) const { return v != o.v; }
  Ring inverse() const { assert(!"inverse() must not be called"); return Ring(); }
};

void composite_modulus() {
  // mod 1 は零環で Q_0 も零多項式になるため対象外。
  for (unsigned long long mod : {2ULL, 12ULL, 1000000000ULL, 1ULL<<30}) {
    Ring::mod = mod;
    for (int sign : {1, -1}) {
      // sign*D_n - sign*(n-1) D_(n-1) - sign*(n-1) D_(n-2) = 0
      vector<F<Ring>> Q = {{sign}, {sign,-sign}, {sign,-sign}};
      auto table = p_recursive_table(5000, Q, vector<Ring>{1,0});
      unsigned long long a = 1%mod, b = 0;
      assert(table[0].v == a && table[1].v == b);
      for (int n = 2; n <= 5000; ++n) {
        unsigned long long c = (unsigned long long)((__uint128_t)(n-1)*(a+b)%mod);
        assert(table[n].v == c);
        a = b; b = c;
      }
    }
  }
}

void huge_indices() {
  using M = LazyMontgomeryModInt<998244353>;
  const long long p = 998244353;
  auto factorial = [](long long n) { return polynomial_product_bsgs(F<M>{0,1}, n, M(1)); };
  vector<F<M>> fact = {{1}, {0,-1}};
  vector<M> one = {1};
  // Wilson の定理と、法を超えた先の 0。
  assert(p_recursive_term(p-1, fact, one) == M(-1));
  assert(p_recursive_term(p, fact, one) == M(0));
  assert(p_recursive_term((long long)4e18, fact, one) == M(0));
  // Catalan 数 C_n = (2n)! / (n! (n+1)!)。2n < p の範囲で閉じた式と比較。
  vector<F<M>> catalan = {{1,1}, {2,-4}};
  for (long long n : {1000000LL, 123456789LL, 499122175LL}) {
    M expected = factorial(2*n)/(factorial(n)*factorial(n+1));
    assert(p_recursive_term(n, catalan, one) == expected);
  }
  // Q_0(n)=n+1 は n=p-1 で初めて零。直前の n=p-2 までは計算でき、C_(p-2)=0 (mod p)。
  assert(p_recursive_term(p-2, catalan, one) == M(0));
  // 添字が法を何周しても分母が零にならない漸化式。3 は mod p の平方非剰余なので
  // g(n)=n^2-3 は零点を持たない。R(n) = g(n) a_n - g(n+1) a_(n-1) = 0, a_0 = 1 の解は
  // 積が打ち消し合って a_n = g(n+1)/g(1) = ((n+1)^2-3)/(-2)。
  auto closed = [](long long n) { return ((M(n)+M(1))*(M(n)+M(1))-M(3))/M(-2); };
  vector<F<M>> telescoping = {{-3,0,1}, {2,-2,-1}};
  // 同じ解を持つ 2 階の漸化式 R(n) + (n+7) R(n-1) = 0。分母つきの行列積を通る。
  vector<F<M>> second = {{-3,0,1},
                         F<M>{2,-2,-1} + F<M>{7,1}*F<M>{-2,-2,1},
                         -(F<M>{7,1}*F<M>{-3,0,1})};
  vector<M> two = {closed(0), closed(1)};
  assert(closed(0) == M(1));
  for (long long n : {5LL, 70000LL, p-1, p, p+1, 3*p+12345, (long long)4e18}) {
    assert(p_recursive_term(n, telescoping, one) == closed(n));
    assert(p_recursive_term(n, second, two) == closed(n));
  }
  auto table = p_recursive_table(70000, second, two);
  for (int n = 0; n <= 70000; ++n) assert(table[n] == closed(n));
  // 定数係数は行列累乗。Fibonacci を倍加公式と比較。
  vector<F<M>> fib = {{1}, {-1}, {-1}};
  auto doubling = [&](auto&& self, long long i) -> pair<M,M> {
    if (!i) return {M(0), M(1)};
    auto [x, y] = self(self, i/2);
    M c = x*(y+y-x), d = x*x+y*y;
    return i&1 ? make_pair(d, c+d) : make_pair(c, d);
  };
  for (long long i : {90LL, 1000000007LL, (long long)9e18})
    assert(p_recursive_term(i, fib, vector<M>{0,1}) == doubling(doubling, i).first);
}

int main() {
  assert(random_cases<LazyMontgomeryModInt<998244353>>(11) >= 120);
  assert(random_cases<LazyMontgomeryModInt<1000000007>>(12) >= 120);
  // 小さい法では添字が法を何度もまたぐ。定数でない Q_0 は零点を持ちやすいので下限は低い。
  assert(random_cases<LazyMontgomeryModInt<97>>(13) >= 60);
  assert(random_cases<LazyMontgomeryModInt<17>>(14) >= 60);
  assert(random_cases<LazyMontgomeryModInt<3>>(15) >= 40);
  known_sequences<LazyMontgomeryModInt<998244353>>();
  known_sequences<LazyMontgomeryModInt<1000000007>>();
  known_sequences<LazyMontgomeryModInt<97>>();
  edge_cases<LazyMontgomeryModInt<998244353>>();
  edge_cases<LazyMontgomeryModInt<1000000007>>();
  edge_cases<LazyMontgomeryModInt<17>>();
  using D = ArbitraryLazyMontgomeryModInt<52873>;
  for (int p : {998244353, 97, 1000000007, 257}) {
    D::set_mod(p);
    assert(random_cases<D>(100+p%50) >= 60);
    known_sequences<D>();
    edge_cases<D>();
  }
  composite_modulus();
  huge_indices();
  std::cout << "p-recursive tests passed.\n";
}
