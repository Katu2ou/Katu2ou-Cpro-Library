/*
  <約数・倍数のゼータ変換とメビウス変換 | GCD 畳み込み>
    各整数について約数の総和または倍数の総和を求め，逆変換で元の値に戻す．
    例えば「両方が k の倍数」という条件で積の和を求めてから逆変換すると，GCD ごとの積の和になる．

    [使い方]
      vector<T> a(N+1); の a[1],...,a[N] に値を入れる．以下の 4 変換は引数を直接更新し，返り値は void．
      divisor_transform::zeta_transform(a) は a[i] を i の正の約数 d に対する元の a[d] の和にする．
      multiple_transform::zeta_transform(a) は a[i] を i の倍数 j <= N に対する元の a[j] の和にする．
      それぞれの mobius_transform(a) が対応する逆変換．4 変換とも a[0] は変更しない．
      map<I,T> 版は登録済みの正の整数キーだけを対象にする．例えば特定の数の約数だけを登録できる．
      gcd_convolution(a,b) は同じ長さの 2 列から，gcd(i,j)=k となる正の i,j に対する a[i]*b[j] の和を
        k 番目に持つ vector<T> を返す．元の 2 列は変化しない．結果の 0 番目は a[0]*b[0]．
      prime_enumerate(N) は N 以下の素数を昇順の vector<int> で返す．

    [使用例]
      vector<long long> a{0, 1, 2, 3};
      auto c = gcd_convolution(a, a);        // {0, 23, 4, 9}
      multiple_transform::zeta_transform(a);  // {0, 6, 2, 3}
      multiple_transform::mobius_transform(a);  // {0, 1, 2, 3} に戻る

    [計算量・制約]
      vector 版と GCD 畳み込みは O(N log log N) 時間・O(N) 追加空間．map 版はキー数 D に対し O(D²) 時間．
      T は加減算，畳み込みでは乗算も必要．同名の定義を含む gcd-lcm.cpp と重ねて読み込まない．
      LCM 畳み込みの定義はこのファイルではコメント内にある．

    [参照]
      https://nyaannyaan.github.io/library/multiplicative-function/divisor-multiple-transform.hpp.html
    [関連問題・提出例]
      https://atcoder.jp/contests/abc162/tasks/abc162_e
      https://yukicoder.me/submissions/1045682 （Burnside の補題を使う例）
      有限群 G の作用での軌道数は，各群要素が固定する点の個数の平均に等しい．
*/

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

// template <typename mint>
// vector<mint> lcm_convolution(const vector<mint>& a, const vector<mint>& b) {
//   assert(a.size() == b.size());
//   auto s = a, t = b;
//   divisor_transform::zeta_transform(s);
//   divisor_transform::zeta_transform(t);
//   for (int i = 0; i < (int)a.size(); i++) s[i] *= t[i];
//   divisor_transform::mobius_transform(s);
//   return s;
// }
