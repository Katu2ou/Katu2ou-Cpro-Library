/*
  <P-recursive 数列 / 多項式係数の線形漸化式>
    - P-recursive な数列の第 N 項を O(√N log N) で求める
    - P-recursive な数列の先頭 a_0, ..., a_N を O(N) で列挙する
    - polynomial-matrix-product.cpp が必要 (列挙だけなら formal-power-series.cpp のみ)
    - 貼り付けて使う場合は，次の順に貼って #include "....cpp" の行を消す:
        formal-power-series.cpp, fps-sqrt.cpp, fps-sparse.cpp,
        multipoint-evaluation.cpp, sampling-point-shift.cpp,
        polynomial-matrix-product.cpp, p-recursive.cpp

    [概要]
        - 数列 a_0, a_1, a_2, ... が P-recursive であるとは，
          n の多項式 Q_0(n), Q_1(n), ..., Q_k(n) (Q_0 は零多項式でない) があって

              Q_0(n) a_n + Q_1(n) a_{n-1} + Q_2(n) a_{n-2} + ... + Q_k(n) a_{n-k} = 0

          が成り立つことをいう．k を階数，d = max deg Q_j を次数と呼ぶ．

        - 定数係数の線形漸化式 (bostan-mori.cpp) の係数 Q_j を，
          n の多項式 Q_j(n) に一般化したものである．
          Q_j がすべて定数なら bostan-mori.cpp の kitamasa の Q と同じ形になる．

        - 階乗・二項係数・Catalan 数・Motzkin 数・撹乱順列の個数など，
          数え上げに現れる多くの数列が P-recursive である．
          母関数が代数的，あるいは多項式係数の線形微分方程式を満たす
          (D-finite) なら，その係数列は P-recursive になる．

        - 上の式を a_n について解くと

              a_n = -(Q_1(n) a_{n-1} + ... + Q_k(n) a_{n-k}) / Q_0(n)

          なので，直前の k 項から次の項が決まる．
          p_recursive_table はこれを前から順に計算する．
          p_recursive_term は，この 1 ステップを多項式行列 M(n) で表し，
          行列積 M(N) ... M(m+1) M(m) を baby-step giant-step で求める．

    [入力の与え方]
        - Q : vector<FormalPowerSeries<mint>>
            Q[j] が多項式 Q_j(n) の係数列 (昇べき順)．Q.size() = k + 1．
            例えば Q[j] = {c0, c1, c2} は Q_j(n) = c0 + c1 n + c2 n^2．
            a_{n-j} に掛かる多項式を，式に現れる符号のまま左辺に集めて並べる．
            空の fps は零多項式．末尾の 0 や，末尾の零多項式があってもよい．

        - a : vector<mint> (fps でもよい)
            初期項 a_0, a_1, ..., a_{m-1}．m = a.size() >= k が必要．
            漸化式は n >= m でのみ使う．つまり

                Σ_{j=0}^{k} Q_j(n) a_{n-j} = 0   (n >= m)

            が成り立っていればよい．初期項は k 個より多く与えてもよいので，
            小さい n で漸化式が成り立たない数列や，小さい n で Q_0(n) = 0 と
            なる数列は，その部分まで初期項として与えればよい．

        - N : 求めたい添字 (0-indexed)．

    [実装/関数]
        - mint p_recursive_term(long long N, vector<FormalPowerSeries<mint>> Q,
                                const vector<mint> &a)

            第 N 項 a_N を返す．N < a.size() なら a[N] をそのまま返す．

            N は 10^18 程度まで指定できるが，実際には Q_0(n) != 0 (mod p) が
            m <= n <= N で成り立つ範囲に限られる (備考を参照)．

        - vector<mint> p_recursive_table(long long N,
                                         vector<FormalPowerSeries<mint>> Q,
                                         vector<mint> a)

            a_0, a_1, ..., a_N を並べた長さ N + 1 の配列を返す．
            ret[i] = a_i．N < a.size() なら a の先頭 N + 1 項を返す．

            零多項式である Q_j は読み飛ばすので，階数 k が大きくても
            非零の Q_j が少なければ速い．

        どちらも，m <= n <= N のどこかで Q_0(n) = 0 (mod p) となる場合は
        a_n が漸化式から決まらないので，assert で停止する．

    [計算時間]
        k を階数，d を次数 (Q_j の次数の最大値) とする．

        - p_recursive_term
            S = √(N d) として，O(k^2 M(S) + k^3 S)．
            M(S) は長さ S の畳み込みの計算時間．
            k, d が定数なら O(√N log N) 時間，O(√N) 空間．

            定数係数 (d = 0) のときは行列累乗になり O(k^3 log N)．
            ただし定数係数なら bostan-mori.cpp の方が k について速い．

        - p_recursive_table
            非零の Q_j の個数を t として，O(N t (d + 1) + t d^2)．
            k, d が定数なら O(N) 時間．返り値以外の空間は O(t d)．

            Q_j(n) の値は前進差分で n を 1 ずつ進めて求める
            (1 点あたり乗算なし，加算 d 回)．
            1 / Q_0(n) は 1024 項ごとにまとめて逆元を 1 回だけ計算するので，
            項ごとに O(log p) の逆元計算はしない．

    [要件]
        - mint は modint 型．法 p は 2 < p < 2^30 の素数
          (formal-power-series.cpp の固定 / 動的 Montgomery 型)
        - FormalPowerSeries<mint> が定義されていること
        - p_recursive_term は polynomial-matrix-product.cpp の
            - polynomial_matrix_product_bsgs()
            - polynomial_product_bsgs()
          を使う．
        - p_recursive_table は FormalPowerSeries<mint> の
            - shrink()
            - eval()
            - operator*=(mint)
          と，mint の加減乗算・比較・inverse() だけを使う．
        - Q_0 が零多項式でないこと
        - a.size() >= k であること

    [備考]
        - N は 0-indexed
          つまり，p_recursive_term(0, Q, a) は a_0 を返す．

        - 引数の型から mint を推論するので，Q と a は変数に入れてから渡す．
          波括弧で直接書くときは mint を明示する:

              p_recursive_term<mint>(N, {{1}, {0, -1}}, {1})

        - Q_0(n) の n は mod p で評価する．よって N >= p でも，
          m <= n <= N で Q_0(n) != 0 (mod p) である限り正しく計算できる．
            - Q_0 が非零の定数なら，N がいくら大きくても計算できる．
              例: 階乗 a_n - n a_{n-1} = 0 は N >= p で 0 を返す．
            - Q_0(n) = n + 1 (Catalan 数など) なら N <= p - 2 まで．
              n = p - 1 で Q_0(n) = 0 となり，その先は計算できない．

        - 「前向き」の形 Σ_{j=0}^{k} p_j(i) a_{i+j} = 0 (i >= 0) で
          漸化式が与えられているときは，n = i + k とおいて

              Q_j(n) = p_{k-j}(n - k)

          とすればこのライブラリの形になる．
          polynomial-matrix-product.cpp の p_recursive_nth(p, initial, N) は
          前向きの形をそのまま受け取る (初期項はちょうど k 個，返り値は optional)．
          入力の形が異なるだけで，計算している内容は同じである．

        - 母関数から漸化式を作るとき:
          A(x) = Σ a_n x^n に対して，x^i A^{(j)}(x) の x^n の係数は

              (n - i + 1)(n - i + 2) ... (n - i + j) a_{n-i+j}

          なので，多項式係数の線形微分方程式の x^n の係数を比較すれば
          P-recursive な漸化式が得られる．

        - p_recursive_table は Q_0 が定数 1 または -1 のとき逆元を一切使わない．
          このときは体でなくてもよく，法が合成数の modint でも動く
          (例: 撹乱順列の個数を任意 mod で列挙する)．

        - p_recursive_table は N + 1 項を確保するので，N は 10^7 程度まで．

    [使用例]
        // 階乗 a_n = n!
        // 漸化式:  a_n - n a_{n-1} = 0,  a_0 = 1
        // Q_0(n) = 1,  Q_1(n) = -n
        vector<fps> Q = {{1}, {0, -1}};
        vector<mint> a = {1};
        cout << p_recursive_term(N, Q, a) << endl;      // N! (N が大きくてもよい)

        // Catalan 数
        // 漸化式:  (n + 1) C_n - (4n - 2) C_{n-1} = 0,  C_0 = 1
        // Q_0(n) = 1 + n,  Q_1(n) = 2 - 4n
        vector<fps> Q = {{1, 1}, {2, -4}};
        vector<mint> a = {1};
        vector<mint> C = p_recursive_table(N, Q, a);    // C[i] = C_i (0 <= i <= N)

        // Motzkin 数  1, 1, 2, 4, 9, 21, ...
        // 漸化式:  (n + 2) M_n - (2n + 1) M_{n-1} - (3n - 3) M_{n-2} = 0
        // Q_0(n) = 2 + n,  Q_1(n) = -1 - 2n,  Q_2(n) = 3 - 3n
        vector<fps> Q = {{2, 1}, {-1, -2}, {3, -3}};
        vector<mint> a = {1, 1};
        cout << p_recursive_term(N, Q, a) << endl;

        // 撹乱順列の個数  1, 0, 1, 2, 9, 44, ...
        // 漸化式:  D_n - (n - 1) D_{n-1} - (n - 1) D_{n-2} = 0
        // Q_0(n) = 1,  Q_1(n) = 1 - n,  Q_2(n) = 1 - n
        vector<fps> Q = {{1}, {1, -1}, {1, -1}};
        vector<mint> a = {1, 0};
        vector<mint> D = p_recursive_table(N, Q, a);

    [参照]
        - Bostan, Gaudry, Schost,
          Linear Recurrences with Polynomial Coefficients and Application to
          Integer Factorization and Cartier-Manin Operator (2007)
          https://mathexp.eu/bostan/publications/BoGaSc07.pdf
        - polynomial-matrix-product.cpp
        - bostan-mori.cpp (定数係数の場合)

    [verified at]
        - p_recursive_term
            https://judge.yosupo.jp/problem/factorial
              (1 階の漸化式と，定数でない Q_0 を持つ 2 階・2 次の漸化式)
        - p_recursive_table
            https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod
              (n! と 1/n! の列挙，実行時に決まる素数 mod)
            https://judge.yosupo.jp/problem/montmort_number_mod
              (2 階の漸化式，合成数を含む任意 mod)
            https://judge.yosupo.jp/problem/pow_of_formal_power_series_sparse
              (階数が大きく非零の Q_j が少ない漸化式)
        - 提出 URL・判定・再現手順: tests/p-recursive-verification/RESULTS.txt
        - 愚直解との比較などのローカル検証: tests/p-recursive-test.cpp
*/
#ifndef P_RECURSIVE_CPP
#define P_RECURSIVE_CPP
#include "polynomial-matrix-product.cpp"

namespace p_recursive_detail {
// 各多項式の末尾の 0 と，末尾に並ぶ零多項式を取り除く．
template <typename mint>
void normalize(vector<FormalPowerSeries<mint>> &Q) {
  for (auto &q : Q) q.shrink();
  while (!Q.empty() && Q.back().empty()) Q.pop_back();
}

// f の x = start における前進差分 f(x), (Δf)(x), (Δ^2 f)(x), ... を table の末尾に
// 追加し，その先頭位置を返す．d[i] += d[i + 1] を i の昇順に行うと x が 1 進む．
template <typename mint>
int push_differences(vector<mint> &table, const FormalPowerSeries<mint> &f,
                     mint start) {
  const int offset = (int)table.size(), n = (int)f.size();
  for (int i = 0; i < n; i++, start += mint(1)) table.push_back(f.eval(start));
  for (int i = 1; i < n; i++) {
    for (int j = n - 1; j >= i; j--) table[offset + j] -= table[offset + j - 1];
  }
  return offset;
}
}  // namespace p_recursive_detail

// Σ_{j=0}^{k} Q_j(n) a_{n-j} = 0 (n >= a.size()) を満たす数列の a_0, ..., a_N
template <typename mint>
vector<mint> p_recursive_table(long long N, vector<FormalPowerSeries<mint>> Q,
                               vector<mint> a) {
  assert(N >= 0);
  p_recursive_detail::normalize(Q);
  assert(!Q.empty() && !Q[0].empty());
  const long long k = (long long)Q.size() - 1, m = (long long)a.size();
  assert(m >= k);
  a.resize(N + 1);
  if (N < m) return a;

  // Q_0 が定数 c なら，あらかじめ全体を -1 / c 倍して
  //   a_n = Σ_{j>=1} Q_j(n) a_{n-j}
  // の形にする．c = ±1 なら逆元を使わない．
  const bool constant_lead = Q[0].size() == 1;
  if (constant_lead) {
    const mint c = Q[0][0];
    const mint scale = (c == mint(1) || c == mint(-1)) ? -c : -c.inverse();
    for (long long j = 1; j <= k; j++) Q[j] *= scale;
  }

  // 零多項式でない Q_j (j >= 1) の，n = m における差分表．
  struct Term {
    long long j;  // a_{n-j} に掛かる
    int offset;   // diff 内の位置
    int degree;   // deg Q_j
  };
  vector<Term> terms;
  vector<mint> diff;
  for (long long j = 1; j <= k; j++) {
    if (Q[j].empty()) continue;
    const int offset = p_recursive_detail::push_differences(diff, Q[j], mint(m));
    terms.push_back({j, offset, (int)Q[j].size() - 1});
  }
  // Q_j(n) を返し，差分表を n + 1 に進める．
  auto advance = [&](const Term &t) {
    mint *d = diff.data() + t.offset;
    const mint value = d[0];
    for (int i = 0; i < t.degree; i++) d[i] += d[i + 1];
    return value;
  };

  // Q_0 が定数でなければ，block 項ごとに -1 / Q_0(n) をまとめて求める．
  const int block = 1024;
  vector<mint> lead, inv(constant_lead ? 0 : block), pre(inv.size() + 1);
  const int lead_degree = (int)Q[0].size() - 1;
  if (!constant_lead) p_recursive_detail::push_differences(lead, Q[0], mint(m));

  for (long long l = m; l <= N; l += block) {
    const int len = (int)min<long long>(block, N - l + 1);
    if (!constant_lead) {
      pre[0] = 1;
      for (int i = 0; i < len; i++) {
        inv[i] = lead[0];
        for (int e = 0; e < lead_degree; e++) lead[e] += lead[e + 1];
        pre[i + 1] = pre[i] * inv[i];
      }
      // ここで止まるなら，Q_0(n) = 0 となる n が l <= n < l + len にある．
      assert(pre[len] != mint(0));
      mint suffix = -pre[len].inverse();  // -1 / (Q_0(l) ... Q_0(l + i))
      for (int i = len - 1; i >= 0; i--) {
        const mint value = suffix * pre[i];
        suffix *= inv[i];
        inv[i] = value;
      }
    }
    if (terms.empty()) continue;  // 階数 0: a_n = 0
    for (int i = 0; i < len; i++) {
      const long long n = l + i;
      // 添字の最も近い項だけ先に係数をまとめ，a_{n-1} -> a_n の依存を乗算 1 回にする．
      mint head = advance(terms[0]), rest = 0;
      for (size_t t = 1; t < terms.size(); t++) {
        rest += advance(terms[t]) * a[n - terms[t].j];
      }
      if (constant_lead) {
        a[n] = head * a[n - terms[0].j] + rest;
      } else {
        a[n] = (head * inv[i]) * a[n - terms[0].j] + rest * inv[i];
      }
    }
  }
  return a;
}

// Σ_{j=0}^{k} Q_j(n) a_{n-j} = 0 (n >= a.size()) を満たす数列の a_N
template <typename mint>
mint p_recursive_term(long long N, vector<FormalPowerSeries<mint>> Q,
                      const vector<mint> &a) {
  using FPS = FormalPowerSeries<mint>;
  assert(N >= 0);
  p_recursive_detail::normalize(Q);
  assert(!Q.empty() && !Q[0].empty());
  const int k = (int)Q.size() - 1, m = (int)a.size();
  assert(m >= k);
  if (N < m) return a[N];

  // n = m, m + 1, ..., N の steps 回だけ漸化式を使う．
  const long long steps = N - m + 1;
  const mint start = mint(m);

  // 分母 Π_{n=m}^{N} Q_0(n)．0 なら Q_0(n) = 0 となる n が m <= n <= N にある．
  const mint den = polynomial_product_bsgs(Q[0], steps, start);
  assert(den != mint(0));
  if (k == 0) return mint(0);

  // (a_{n-k+1}, ..., a_n)^T * Q_0(n) = M(n) (a_{n-k}, ..., a_{n-1})^T
  BSGSPolynomialMatrix<mint> M(k, vector<FPS>(k));
  for (int i = 0; i + 1 < k; i++) M[i][i + 1] = Q[0];
  for (int j = 1; j <= k; j++) M[k - 1][k - j] = -Q[j];
  const auto prod = polynomial_matrix_product_bsgs(M, steps, start);

  mint num = 0;
  for (int i = 0; i < k; i++) num += prod[k - 1][i] * a[m - k + i];
  return num / den;
}
#endif
