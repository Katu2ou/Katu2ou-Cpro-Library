/*
  <Montmort Number>
    完全順列の個数を D_n = (n−1)(D_{n−1}+D_{n−2}) により列挙する．合成数の法も扱える．

    [利用方法]
    入力に対応する呼び出し例は末尾の main() を参照．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp, fps-polynomial/fps-sparse.cpp, fps-polynomial/fps-sqrt.cpp, fps-polynomial/multipoint-evaluation.cpp, fps-polynomial/p-recursive.cpp, fps-polynomial/polynomial-matrix-product.cpp, fps-polynomial/sampling-point-shift.cpp
    https://judge.yosupo.jp/problem/montmort_number_mod

    [関数の引数と返り値]
      main() → int  各次数の完全順列数の剰余を出力する．正常終了時は 0．
      interpolate_consecutive(const vector<mint>& y, mint a) → mint  y[i]=f(i) から補間した f(a)．
      sampling_point_shift(const vector<mint>& y, mint a, int m) → vector<mint>
        y[i]=f(i) から復元した f(a),…,f(a+m−1)．
      InnerMultipointEvaluation(const FormalPowerSeries<mint>& f, const vector<mint>& xs, const ProductTree<mint>& tree) → vector<mint>
        積の木 tree を使い各 xs[i] で評価した f の値の列．
      MultipointEvaluation(const FormalPowerSeries<mint>& f, const vector<mint>& xs) → vector<mint>
        各点 xs[i] に対応する f(xs[i]) の列．
      multipoint_evaluation(const FormalPowerSeries<mint>& f, const vector<mint>& xs) → vector<mint>
        各点 xs[i] に対応する f(xs[i]) の列．
      mod_sqrt(const int64_t& a, const int64_t& p) → int64_t  素数 p を法とする a の平方根の一つ．存在しなければ −1．
      fps_sqrt(const FormalPowerSeries<mint>& f, int deg = -1) → FormalPowerSeries<mint>
        f の平方根の先頭 deg 項．平方根がなければ空列．長さ省略時は f の項数．
      fps_to_sparse(const FormalPowerSeries<Mint>& f) → SparseFPS<Mint>  非零項を (次数, 係数) の昇順にした列．
      fps_mul_sparse(const FormalPowerSeries<Mint>& f, const SparseFPS<Mint>& g, int n) → FormalPowerSeries<Mint>
        f と疎な g の積の先頭 n 項．
      fps_div_sparse(const FormalPowerSeries<Mint>& f, const SparseFPS<Mint>& g, int n) → FormalPowerSeries<Mint>
        f を定数項非零の疎な g で割った級数の先頭 n 項．
      fps_inv_sparse(const SparseFPS<Mint>& f, int n) → FormalPowerSeries<Mint>  f の逆数の先頭 n 項．定数項は非零．
      fps_log_sparse(const SparseFPS<Mint>& f, int n) → FormalPowerSeries<Mint>  定数項 1 の f の対数の先頭 n 項．
      fps_exp_sparse(const SparseFPS<Mint>& f, int n) → FormalPowerSeries<Mint>  定数項 0 の f の指数関数の先頭 n 項．
      fps_pow_unit_sparse(const SparseFPS<Mint>& f, Mint alpha, int n) → FormalPowerSeries<Mint>
        定数項 1 の f を alpha 乗した先頭 n 項．
      fps_pow_sparse(const SparseFPS<Mint>& f, int64_t k, int n) → FormalPowerSeries<Mint>  f の k 乗の先頭 n 項．
      fps_sqrt_sparse(const SparseFPS<Mint>& f, int n) → FormalPowerSeries<Mint>
        f の平方根の先頭 n 項．存在しなければ空列．
      fps_inv_sparse(const FormalPowerSeries<Mint>& f, int n = -1) → FormalPowerSeries<Mint>
        f の逆数の先頭 n 項．定数項は非零．長さ省略時は f の項数．
      fps_log_sparse(const FormalPowerSeries<Mint>& f, int n = -1) → FormalPowerSeries<Mint>
        定数項 1 の f の対数の先頭 n 項．長さ省略時は f の項数．
      fps_exp_sparse(const FormalPowerSeries<Mint>& f, int n = -1) → FormalPowerSeries<Mint>
        定数項 0 の f の指数関数の先頭 n 項．長さ省略時は f の項数．
      fps_pow_sparse(const FormalPowerSeries<Mint>& f, int64_t k, int n = -1) → FormalPowerSeries<Mint>
        f の k 乗の先頭 n 項．長さ省略時は f の項数．
      fps_pow_unit_sparse(const FormalPowerSeries<Mint>& f, Mint alpha, int n = -1) → FormalPowerSeries<Mint>
        定数項 1 の f を alpha 乗した先頭 n 項．長さ省略時は f の項数．
      fps_sqrt_sparse(const FormalPowerSeries<Mint>& f, int n = -1) → FormalPowerSeries<Mint>
        f の平方根の先頭 n 項．存在しなければ空列．長さ省略時は f の項数．
      polynomial_matrix_product_bsgs(const BSGSPolynomialMatrix<Mint>& input, int64_t n, Mint start = Mint(0)) → BSGSMatrix<Mint>
        行列 A=input に対し A(start+n−1) … A(start) の順の積．
      polynomial_product_bsgs(const FormalPowerSeries<Mint>& f, int64_t n, Mint start = Mint(0)) → Mint
        f(start+i) を 0≤i<n で掛けた値．
      p_recursive_nth(const vector<FormalPowerSeries<Mint>>& p, const vector<Mint>& initial, int64_t n) → optional<Mint>
        係数多項式 p と初期項 initial から求めた第 n 項．分母が 0 なら nullopt．
      fps_pow_coefficient_bsgs(const FormalPowerSeries<Mint>& f, int64_t k, int64_t n) → Mint  f(x)^k の x^n の係数．
      p_recursive_table(long long N, vector<FormalPowerSeries<mint>> Q, vector<mint> a) → vector<mint>
        多項式係数 Q と初期項 a から求めた第 0 項から第 N 項までの列．
      p_recursive_term(long long N, vector<FormalPowerSeries<mint>> Q, const vector<mint>& a) → mint
        係数 Q と初期項 a を持つ漸化式の第 N 項．
      read_poly(int n) → fps  標準入力から n 個の係数を低次順に読む．
      print(const V& v) → void  列の要素を空白区切りで出力する．
      advance(const Term& t)（p_recursive_table 内） → mint  係数 t の現在値を返し，差分表を 1 ステップ進める．

    fps_detail
      convolution(const vector<Mint>& a, const vector<Mint>& b) → vector<Mint>  係数列 a と b の畳み込み．
      convolution(const vector<LazyMontgomeryModInt<Mod>>& a, const vector<LazyMontgomeryModInt<Mod>>& b) → vector<LazyMontgomeryModInt<Mod>>
        係数列 a と b の畳み込み．

    ProductTree
      ProductTree(const vector<mint>& points)  評価点 points から (x−points[i]) の積を管理する木を作る．
      build() → void  各区間の一次式の積を葉から構築する．
      build_ntt() → void  各区間の一次式の積を葉から構築する．
      evaluate(const fps& f) → vector<mint>  登録した各点での f の値の列．
      visit(auto&& self, const fps& input, int node)（evaluate 内） → void
        部分木 node で input の剰余を子へ渡し評価値を書き込む．

    fps_sparse_detail
      validate(const SparseFPS<Mint>& f, int n) → void  疎な項の次数順・係数や打ち切り長を検査する．
      constant(const SparseFPS<Mint>& f) → Mint  疎な f の定数項（省略時 0）．
      inverses(int n) → vector<Mint>  整数の逆元を添字順に引く表．

    matrix_bsgs_detail
      identity(int r) → BSGSMatrix<Mint>  r 次単位行列．
      multiply(const BSGSMatrix<Mint>& a, const BSGSMatrix<Mint>& b) → BSGSMatrix<Mint>  行列積 ab．
      power(BSGSMatrix<Mint> a, int64_t n) → BSGSMatrix<Mint>  行列 a の n 乗．
      evaluate(const BSGSPolynomialMatrix<Mint>& a, Mint x) → BSGSMatrix<Mint>
        多項式行列 a の各要素を x で評価した行列．
      interval(const BSGSPolynomialMatrix<Mint>& a, int64_t n, Mint start, int d) → BSGSMatrix<Mint>
        次数上限 d の行列 a を start から n 点で評価し，後の項ほど左に掛けた積．

    p_recursive_detail
      normalize(vector<FormalPowerSeries<mint>>& Q) → void  漸化式の係数列 Q を整える．
      push_differences(vector<mint>& table, const FormalPowerSeries<mint>& f, mint start) → int
        f を start から評価した差分を table に追加し，その位置を返す．

    ZM
      ZM()  既定の初期状態を作る．
      ZM(long long x)  指定した整数から剰余類を作る．
      inverse() → ZM  この漸化式では不要なため未実装．呼ぶと abort() する．
      operator+= / operator-= / operator*=(const ZM& o) → ZM&  左辺を更新してその参照を返す．
      operator+ / operator- / operator*(const ZM& o) → ZM  指定された法の下での和・差・積．
      operator-() → ZM  符号を反転した値．
      operator== / operator!=(const ZM& o) → bool  左右の値を比較した真偽値．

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

    NTT
      get_pr() → uint32_t  原始根．
      setwy(int k) → void  長さ 2^k 用の回転因子を準備する．
      NTT()  既定の初期状態を作る．
      fft4(vector<mint>& a, int k) → void  a に長さ 2^k の順変換の蝶演算を施す．
      ifft4(vector<mint>& a, int k) → void  a に長さ 2^k の逆変換の蝶演算を施す．
      ntt(vector<mint>& a) → void  配列 a をその場で数論変換する．
      intt(vector<mint>& a) → void  a をその場で逆変換し正規化する．
      multiply(const vector<mint>& a, const vector<mint>& b) → vector<mint>  a と b の畳み込み．
      ntt_doubling(vector<mint>& a) → void  a を倍長の変換結果へ拡張する．

    ArbitraryLazyMontgomeryModIntBase
      get_r() → UInt  Montgomery 還元用の法の逆元．
      set_mod(UInt m) → void  法を設定する．変更前の値は再利用しない．
      ArbitraryLazyMontgomeryModIntBase()  既定の初期状態を作る．
      ArbitraryLazyMontgomeryModIntBase(const Long& b)  整数 b を現在の法で Montgomery 表現に直す．
      reduce(const ULong& b) → UInt  積 b を Montgomery 還元した値．
      pow(ULong n) → mint  自身を指定された非負整数乗にした剰余．
      inverse() → mint  法と互いに素な値の乗法逆元．
      get() → UInt  通常の整数表示に戻した非負の剰余．
      get_mod() → UInt  現在の法．
      operator+= / operator-= / operator*= / operator/=(const mint& b) → mint&  左辺を更新してその参照を返す．
      operator+ / operator- / operator* / operator/(const mint& b) → mint  法の下での演算結果．
      operator== / operator!=(const mint& b) → bool  左右の値を比較した真偽値．
      operator-() → mint  符号を反転した値．
      operator+() → mint  自身と同じ値．
      operator<<(ostream& os, const mint& b) → ostream&  値を出力して出力ストリームを返す．
      operator>>(istream& is, mint& b) → istream&  値を読み込んで入力ストリームを返す．

    ArbitraryNTT
      mul(const vector<T>& a, const vector<T>& b) → vector<submint>  補助素数を法とした a と b の畳み込み．
      multiply(const vector<T>& s, const vector<T>& t, int mod) → vector<int>
        複数の素数で畳み込み，指定した法で係数を復元した列．
      multiply(const vector<mint>& a, const vector<mint>& b) → vector<mint>
        複数の素数で畳み込み，指定した法で係数を復元した列．
      multiply_u128(const vector<T>& s, const vector<T>& t) → vector<u128>  s と t の積の係数を 128 bit に復元した列．

    FormalPowerSeries
      deg = -1 のときは現在の係数列の長さまで求める．
      shrink() → void  最高次側の 0 を削る．
      rev() → FPS  係数順を反転した列．
      dot(FPS r) → FPS  r と同じ次数同士の積を短い方の長さまで並べた列．
      pre(int sz) → FPS  先頭 sz 項（不足分は 0）．
      diff() → FPS  形式微分．
      integral() → FPS  定数項を 0 とした形式積分．
      eval(mint x) → mint  点 x での多項式の値．
      log(int deg = -1) → FPS  定数項 1 の級数の対数を deg 項まで．
      pow(int64_t k, int deg = -1) → FPS  k 乗の先頭 deg 項．
      set_fft() → void  この版では ntt_ptr に nullptr を設定する．
      ntt() → void  この版では未実装．呼ぶと exit(1) で終了する．多項式の積には operator* を使う．
      intt() → void  この版では未実装．呼ぶと exit(1) で終了する．多項式の積には operator* を使う．
      ntt_doubling() → void  この版では未実装．呼ぶと exit(1) で終了する．多項式の積には operator* を使う．
      ntt_pr() → int  この版では未実装．呼ぶと exit(1) で終了する．多項式の積には operator* を使う．
      inv(int deg) → FormalPowerSeries<mint>  定数項が非零の級数の逆数を deg 項まで．
      exp(int deg) → FormalPowerSeries<mint>  定数項 0 の級数の指数関数を deg 項まで．
      operator+= / operator-= / operator/= / operator%=(const FPS& r) → FPS&  左辺を更新してその参照を返す．
      operator+= / operator-=(const mint& r) → FPS&  左辺を更新してその参照を返す．
      operator*=(const mint& v) → FPS&  左辺を更新してその参照を返す．
      operator+(const FPS& r) → FPS  和．
      operator+(const mint& v) → FPS  和．
      operator-(const FPS& r) → FPS  差．
      operator-(const mint& v) → FPS  差．
      operator*(const FPS& r) → FPS  畳み込みによる積．
      operator*(const mint& v) → FPS  スカラー倍．
      operator/(const FPS& r) → FPS  多項式除算の商．
      operator%(const FPS& r) → FPS  多項式除算の余り．
      operator-() → FPS  符号を反転した値．
      operator>> / operator<<(int sz) → FPS  指定次数だけ係数をシフトした級数．
      operator*=(const FormalPowerSeries<mint>& r) → FormalPowerSeries<mint>&  左辺を更新してその参照を返す．
*/

#define FPS_NO_DEFAULT_ALIASES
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
/*
<多項式行列の連続積 / P-recursive 数列の第 N 項 / BSGS>
  [使い方 / C++17]
    #define FPS_NO_DEFAULT_ALIASES

    using mint = LazyMontgomeryModInt<998244353>;
    using fps = FormalPowerSeries<mint>;

    // a_(i+1)=(i+1)*a_i, a_0=1: 階乗を遠くの 1 項だけ計算する。
    vector<fps> p = {{-1, -1}, {1}};
    auto value = p_recursive_nth(p, vector<mint>{1}, 10000000);
    if (value) cout << *value << '\n';

    // A(x) = [[x+1,1],[1,0]]。右側の A(0) から順に列ベクトルに作用。
    BSGSPolynomialMatrix<mint> A = {{{1,1},{1}}, {{1},{}}};
    auto product = polynomial_matrix_product_bsgs(A, 10000000);

    // [x^(N-1)] (1+3x+x^2)^(2N) / N。全 N 項は作らない。
    int64_t N = 10000000;
    mint answer = fps_pow_coefficient_bsgs(fps{1,3,1}, 2*N, N-1) / mint(N);

  [各型・関数の入力と返り値]
    BSGSMatrix<mint>
      vector<vector<mint>>。添字は [行][列]。
    BSGSPolynomialMatrix<mint>
      vector<vector<fps>>。A[i][j] は (i,j) 成分の多項式の係数列。
      係数は昇べき順。空の fps は零多項式。末尾の 0 も許す。
    polynomial_matrix_product_bsgs(A,n,start=mint(0))
      入力: r*r の正方多項式行列 A、非負 int64_t の積の個数 n、
        最初の評価点 start (mint)。評価点は start,start+1,...。
      返り値: A(start+n-1)*...*A(start+1)*A(start) を BSGSMatrix<mint> で返す。
        n=0 は単位行列。0*0 行列なら空列。特異行列・零行列も許す。
        行列の積の順序に注意。start は添字の整数上限ではなく体の元。
    polynomial_product_bsgs(f,n,start=mint(0))
      入力: 多項式 f (fps)、非負 int64_t の個数 n、最初の評価点 start。
      返り値: prod(i=0..n-1) f(start+i) を mint で返す。n=0 は 1。
        例: polynomial_product_bsgs(fps{0,1},n,mint(1)) は n!。
    p_recursive_nth(p,initial,n)
      入力: p={p_0(x),...,p_r(x)} (vector<fps>, r>=1)、
        initial={a_0,...,a_(r-1)} (vector<mint>, 必ず r 個)、非負 int64_t の n。
        漸化式は sum(j=0..r) p_j(i)*a_(i+j)=0 (i=0,1,...)。
      返り値: optional<mint> に格納した a_n。n<r は初期値をそのまま返す。
        必要な範囲 i=0..n-r のどこかで p_r(i)=0 なら nullopt。
        nullopt は「この漸化式では順方向に決定できない」の意味で、解の不存在とは限らない。
    fps_pow_coefficient_bsgs(f,k,n)
      入力: 次数の小さい多項式 f (fps)、非負 int64_t の指数 k と次数 n。
      返り値: [x^n] f(x)^k を mint で返す。長さ n+1 の係数列は作らない。
        k=0 は定数 1。f=0、先頭の零係数にも対応。0^0=1。
        この関数は 0<=n<p を要求する。

  [条件・計算量]
    係数は 2<p<2^30 の素数体。本ライブラリの固定/動的 Montgomery 型に対応。
    r は行列サイズ、d は成分多項式の最大次数、M(s) は s 項の畳み込みの計算量。
    d>=1 では B をおおむね sqrt(n/d) の 2 冪に取り、S=dB+n/B とする。
    BSGS 経路の時間 O(r^2*M(d)*log(d+2) + r^2*M(S) + r^3*S)、
      空間 O(r^2*S+d*log(d+2))。
    r,d 固定なら時間 O(sqrt(n)*log(n+2))、空間 O(sqrt(n))。
    小さい n / B=1 は O(n*(r^2*(d+1)+r^3)) の逐次計算。
    定数行列は O(r^3*log(n+1)) の行列累乗。
    n>=p は周期 A(x+p)=A(x) により 1 周期の積の累乗と端数に分解する。
      この場合、上記 n を p に置き換えた計算量に O(r^3*log(n/p+1)) を加える。
    補間点数 dB+1<p となるよう B を制限する。内部畳み込みは FPS の対応長以内が必要。
    上記は体上の演算回数。メモリ・時間の上限を保証するものではない。
    p_recursive_nth は r 次元の行列と、分母のスカラー積を計算する。
    fps_pow_coefficient_bsgs は先頭零を除いた f の次数を r とし、
      初期値の計算に追加 O(r^2+log k)。非零項が少なくても次数が大きい場合には不向き。

  [原理]
    F_s(x)=A(start+B*x+s-1)*...*A(start+B*x) の評価値を保持する。
    F_(2s)(x)=F_s(x+s/B)*F_s(x) を評価点シフトで構築し、s を倍々に増やす。
    F_B(0),F_B(1),... が各ブロックの積。末尾 B 未満の項は直接掛ける。
    参考: Bostan, Gaudry, Schost, Linear Recurrences with Polynomial Coefficients (2007)
    https://mathexp.eu/bostan/publications/BoGaSc07.pdf

  [検証]
    tests/run-tests.sh: ランダム比較・境界・法をまたぐ区間・動的 mod・分母の零。
    tests/matrix-bsgs-benchmark.cpp: N=10^7 の疎な累乗版との比較、大きな二項係数。
    tests/bsgs-verification/RESULTS.txt: Library Checker の結果と再現手順。
*/
#ifndef POLYNOMIAL_MATRIX_PRODUCT_CPP
#define POLYNOMIAL_MATRIX_PRODUCT_CPP
/*
<等間隔の評価値からの補間・評価点シフト>
  [使い方]

    vector<mint> y = {f(0), f(1), ..., f(n-1)}; // deg(f) < n
    mint v = interpolate_consecutive(y, mint(a));       // f(a)
    auto z = sampling_point_shift(y, mint(a), m);       // f(a),...,f(a+m-1)
    // FormalPowerSeries<mint> も y として渡せる。
  [各関数の入力と返り値]
    interpolate_consecutive(y,a)
      入力: 次数 n 未満の多項式 f の評価値 y={f(0),...,f(n-1)} と、評価点 a。
        y は vector<mint>、a は mint。f の係数列を入力する関数ではない。
      返り値: 点 a における値 f(a) を mint で返す。y が空なら 0。
    sampling_point_shift(y,a,m)
      入力: 評価値 y={f(0),...,f(n-1)}、移動先の先頭の評価点 a（mint）、
        求める評価点の個数 m（非負整数）。
      返り値: vector<mint>{f(a),f(a+1),...,f(a+m-1)}（長さ m）。
        評価点は mod p で解釈する。y が空なら m 個の 0、m=0 なら空列。
        返すのは評価値の列であり、f(x+a) の係数列ではない。
  [条件・返り値]
    法 p は素数、n < p、m >= 0。空の y は零多項式として扱う。
    a が既知の評価点と重なる場合、負の a、p をまたぐ区間にも対応。
    係数列の Taylor shift ではなく、評価値の列を変換する。
  [計算量]
    1 点: O(n) 時間・空間。m 点: O((n+m) log(n+m)) 時間、O(n+m) 空間。
    畳み込みの長さは formal-power-series.cpp の上限以内であること。
  [原理]
    Lagrange 補間の重み y[i] / (i! (n-1-i)!) と 1/(a+j-i) を畳み込む。
    分母が 0 の場所は除外して一括逆元を求め、既知の評価値を直接返す。
*/
#ifndef SAMPLING_POINT_SHIFT_CPP
#define SAMPLING_POINT_SHIFT_CPP
/*
<FPS ライブラリ / C++17>
  [使い方]

    fps f = {1, 2, 3};
    auto g = f.inv(100);               // mod x^100 で逆元
    auto h = f.pow(1000000000000LL, 100);
    // デフォルトは mod 1000000007。別の型を使う例:
    // #define FPS_NO_DEFAULT_ALIASES
    // #include "formal-power-series.cpp"
    // using mint = LazyMontgomeryModInt<998244353>;
    // using fps = FormalPowerSeries<mint>;
    // 拡張全体は fps-all.cpp、個別の機能は各 .cpp を include する。

  [入力・返り値の共通形式]
    fps = FormalPowerSeries<mint> は係数列を持つ型。
    f[i] が x^i の係数で、fps{1,2,3} は 1+2x+3x^2 を表す。
    以下の f,g は fps、c,a は mint。係数がない次数は 0 として扱う。
    inv/log/exp/pow の deg は返す項数。省略または -1 なら f.size()。
    これらは次数 deg 未満の係数を長さ deg の fps で返す。deg=0 は空列。

  [各関数・演算子の入力と返り値]
    fps(), fps(n), fps{a0,a1,...}
      入力: なし、非負の項数 n、または係数の列。
      結果: それぞれ空の FPS、n 項すべて 0 の FPS、指定した係数の FPS を作る。
    f.resize(n)
      入力: 変更後の非負の項数 n。
      結果: f を n 項に変更する。延長部分は 0、短縮時は高次項を削除。返り値なし。
    f.size(), f.empty()
      入力: なし。返り値: 現在の項数、または係数列が空かどうかの bool。
      係数がすべて 0 でも、項数が正なら empty() は false。
    f + g, f - g, f + c, f - c, -f
      入力: 加減算する多項式 g または定数 c（-f は追加の入力なし）。
      返り値: 和・差・符号反転した fps。c は定数項だけに加減する。
    f * g, f * c
      入力: 掛ける多項式 g または係数 c。
      返り値: 多項式の積、または全係数を c 倍した fps。自動で次数制限はしない。
    f / g
      入力: 零多項式でない除数 g。
      返り値: f=q*g+r, deg(r)<deg(g) を満たす多項式の商 q を fps で返す。
      FPS の除算 f/g mod x^N が必要なら (f*g.inv(N)).pre(N) とする。
    f % g
      入力: 零多項式でない除数 g。
      返り値: 多項式の剰余 r。末尾の 0 を除去し、零多項式なら空列を返す。
    f += g, f -= g, f *= g, f /= g, f %= g, f += c, f -= c, f *= c
      入力: 上記と同じ演算対象。結果: f 自身を更新し、更新後の f への参照を返す。
    f.shrink()
      入力: なし。結果: f の末尾の 0 をすべて削除する。返り値なし。
    f.pre(sz)
      入力: 非負の項数 sz。
      返り値: 先頭 sz 項を持つ新しい fps。不足分は 0 埋めする。f 自身は変えない。
    f.rev()
      入力: なし。返り値: 現在の係数列を逆順に並べた fps。長さは変わらない。
    f.dot(g)
      入力: 係数列 g。
      返り値: 各成分が f[i]*g[i] の fps。長さは min(f.size(),g.size())。
      係数ごとの積であり、多項式の積や、総和を取る内積ではない。
    f << k
      入力: 非負整数 k。返り値: 先頭に k 個の 0 を付けた、x^k*f(x) の係数列。
    f >> k
      入力: 非負整数 k。返り値: 低次の k 項を取り除いた係数列。
      x^k で多項式除算した商に対応する。k>=f.size() なら空列。
    f.diff()
      入力: なし（f の係数列を使う）。
      返り値: 微分 f'(x) の係数列。長さは max(0,f.size()-1)。
    f.integral()
      入力: なし（f の係数列を使う）。
      返り値: 定数項を 0 とした不定積分の係数列。長さは f.size()+1。
    f.eval(a)
      入力: 評価する点 a。
      返り値: 多項式に a を代入した値 f(a) を mint で返す。
    f.inv(deg=-1)
      入力: 必要な項数 deg。f の定数項は非零。
      返り値: f*g=1 mod x^deg を満たす乗法逆元 g の係数列。
    f.log(deg=-1)
      入力: 必要な項数 deg。f の定数項は 1。
      返り値: 形式的対数 log(f) の係数列。返り値の定数項は 0。
    f.exp(deg=-1)
      入力: 必要な項数 deg。f の定数項は 0（空列も可）。
      返り値: 形式的指数関数 exp(f) の係数列。deg>0 なら定数項は 1。
    f.pow(k,deg=-1)
      入力: 非負の int64_t の指数 k と必要な項数 deg。
      返り値: f(x)^k の係数列。先頭が 0 でもよい。k=0 では 1 mod x^deg。

  [係数型 mint の主な入力と返り値]
    mint(a): 整数 a を法 p で正規化した係数を作る。
    a.get(): 入力なし。a を表す 0 以上 p 未満の整数を返す。
    mint::get_mod(): 入力なし。現在の法 p を整数で返す。
    a.pow(k): 非負整数 k を受け取り、a^k mod p を mint で返す。
    a.inverse(): 入力なし。非零の a に対する乗法逆元を mint で返す。
    動的法の型の set_mod(p): 法 p を設定する。返り値なし。
      法を変更する前に作った係数は、そのまま再利用しないこと。

  [計算時間]
      - 乗算・inv・log・exp: O(N log N)、pow: O(N log N + log k)
      - 加減算・微積分・1 点評価: O(N)
      - 多項式除算・剰余: O(N log N)

  [備考]
      - 係数体の法 p は 2<p<2^30 の素数。log/exp/pow/積分は必要な次数 < p。
      - NTT 対応の固定素数では直接 NTT、それ以外は 3 素数 CRT を使う。
      - CRT 畳み込みの変換長は最大 2^24。直接 NTT は法ごとの上限。
      - .ntt(), .intt(), .ntt_doubling(), ntt_pr() は未対応で、呼ぶと終了する。
        通常の FPS 演算からこれらを呼び出す必要はない。
      - int * mint は不可能! mint * int の順で

  [検証]
      - tests/run-tests.sh でローカル検証を実行できる。

*/

#ifndef FORMAL_POWER_SERIES_CPP
#define FORMAL_POWER_SERIES_CPP

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <vector>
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

template <typename mint>
struct NTT {
  static constexpr uint32_t get_pr() {
    uint32_t _mod = mint::get_mod();
    using u64 = uint64_t;
    u64 ds[32] = {};
    int idx = 0;
    u64 m = _mod - 1;
    for (u64 i = 2; i * i <= m; ++i) {
      if (m % i == 0) {
        ds[idx++] = i;
        while (m % i == 0) m /= i;
      }
    }
    if (m != 1) ds[idx++] = m;

    uint32_t _pr = 2;
    while (1) {
      int flg = 1;
      for (int i = 0; i < idx; ++i) {
        u64 a = _pr, b = (_mod - 1) / ds[i], r = 1;
        while (b) {
          if (b & 1) r = r * a % _mod;
          a = a * a % _mod;
          b >>= 1;
        }
        if (r == 1) {
          flg = 0;
          break;
        }
      }
      if (flg == 1) break;
      ++_pr;
    }
    return _pr;
  };

  static constexpr uint32_t mod = mint::get_mod();
  static constexpr uint32_t pr = get_pr();
  static constexpr int level = __builtin_ctzll(mod - 1);
  mint dw[level], dy[level];

  void setwy(int k) {
    mint w[level], y[level];
    w[k - 1] = mint(pr).pow((mod - 1) / (1 << k));
    y[k - 1] = w[k - 1].inverse();
    for (int i = k - 2; i > 0; --i)
      w[i] = w[i + 1] * w[i + 1], y[i] = y[i + 1] * y[i + 1];
    dw[1] = w[1], dy[1] = y[1], dw[2] = w[2], dy[2] = y[2];
    for (int i = 3; i < k; ++i) {
      dw[i] = dw[i - 1] * y[i - 2] * w[i];
      dy[i] = dy[i - 1] * w[i - 2] * y[i];
    }
  }

  NTT() { setwy(level); }

  void fft4(vector<mint> &a, int k) {
    if ((int)a.size() <= 1) return;
    if (k == 1) {
      mint a1 = a[1];
      a[1] = a[0] - a[1];
      a[0] = a[0] + a1;
      return;
    }
    if (k & 1) {
      int v = 1 << (k - 1);
      for (int j = 0; j < v; ++j) {
        mint ajv = a[j + v];
        a[j + v] = a[j] - ajv;
        a[j] += ajv;
      }
    }
    int u = 1 << (2 + (k & 1));
    int v = 1 << (k - 2 - (k & 1));
    mint one = mint(1);
    mint imag = dw[1];
    while (v) {
      // jh = 0
      {
        int j0 = 0;
        int j1 = v;
        int j2 = j1 + v;
        int j3 = j2 + v;
        for (; j0 < v; ++j0, ++j1, ++j2, ++j3) {
          mint t0 = a[j0], t1 = a[j1], t2 = a[j2], t3 = a[j3];
          mint t0p2 = t0 + t2, t1p3 = t1 + t3;
          mint t0m2 = t0 - t2, t1m3 = (t1 - t3) * imag;
          a[j0] = t0p2 + t1p3, a[j1] = t0p2 - t1p3;
          a[j2] = t0m2 + t1m3, a[j3] = t0m2 - t1m3;
        }
      }
      // jh >= 1
      mint ww = one, xx = one * dw[2], wx = one;
      for (int jh = 4; jh < u;) {
        ww = xx * xx, wx = ww * xx;
        int j0 = jh * v;
        int je = j0 + v;
        int j2 = je + v;
        for (; j0 < je; ++j0, ++j2) {
          mint t0 = a[j0], t1 = a[j0 + v] * xx, t2 = a[j2] * ww,
               t3 = a[j2 + v] * wx;
          mint t0p2 = t0 + t2, t1p3 = t1 + t3;
          mint t0m2 = t0 - t2, t1m3 = (t1 - t3) * imag;
          a[j0] = t0p2 + t1p3, a[j0 + v] = t0p2 - t1p3;
          a[j2] = t0m2 + t1m3, a[j2 + v] = t0m2 - t1m3;
        }
        jh += 4;
        if (jh < u) xx *= dw[__builtin_ctzll(jh)];
      }
      u <<= 2;
      v >>= 2;
    }
  }

  void ifft4(vector<mint> &a, int k) {
    if ((int)a.size() <= 1) return;
    if (k == 1) {
      mint a1 = a[1];
      a[1] = a[0] - a[1];
      a[0] = a[0] + a1;
      return;
    }
    int u = 1 << (k - 2);
    int v = 1;
    mint one = mint(1);
    mint imag = dy[1];
    while (u) {
      // jh = 0
      {
        int j0 = 0;
        int j1 = v;
        int j2 = v + v;
        int j3 = j2 + v;
        for (; j0 < v; ++j0, ++j1, ++j2, ++j3) {
          mint t0 = a[j0], t1 = a[j1], t2 = a[j2], t3 = a[j3];
          mint t0p1 = t0 + t1, t2p3 = t2 + t3;
          mint t0m1 = t0 - t1, t2m3 = (t2 - t3) * imag;
          a[j0] = t0p1 + t2p3, a[j2] = t0p1 - t2p3;
          a[j1] = t0m1 + t2m3, a[j3] = t0m1 - t2m3;
        }
      }
      // jh >= 1
      mint ww = one, xx = one * dy[2], yy = one;
      u <<= 2;
      for (int jh = 4; jh < u;) {
        ww = xx * xx, yy = xx * imag;
        int j0 = jh * v;
        int je = j0 + v;
        int j2 = je + v;
        for (; j0 < je; ++j0, ++j2) {
          mint t0 = a[j0], t1 = a[j0 + v], t2 = a[j2], t3 = a[j2 + v];
          mint t0p1 = t0 + t1, t2p3 = t2 + t3;
          mint t0m1 = (t0 - t1) * xx, t2m3 = (t2 - t3) * yy;
          a[j0] = t0p1 + t2p3, a[j2] = (t0p1 - t2p3) * ww;
          a[j0 + v] = t0m1 + t2m3, a[j2 + v] = (t0m1 - t2m3) * ww;
        }
        jh += 4;
        if (jh < u) xx *= dy[__builtin_ctzll(jh)];
      }
      u >>= 4;
      v <<= 2;
    }
    if (k & 1) {
      u = 1 << (k - 1);
      for (int j = 0; j < u; ++j) {
        mint ajv = a[j] - a[j + u];
        a[j] += a[j + u];
        a[j + u] = ajv;
      }
    }
  }

  void ntt(vector<mint> &a) {
    if ((int)a.size() <= 1) return;
    fft4(a, __builtin_ctz(a.size()));
  }

  void intt(vector<mint> &a) {
    if ((int)a.size() <= 1) return;
    ifft4(a, __builtin_ctz(a.size()));
    mint iv = mint(a.size()).inverse();
    for (auto &x : a) x *= iv;
  }

  vector<mint> multiply(const vector<mint> &a, const vector<mint> &b) {
    if (a.empty() || b.empty()) return {};
    int l = a.size() + b.size() - 1;
    if (min<int>(a.size(), b.size()) <= 40) {
      vector<mint> s(l);
      for (int i = 0; i < (int)a.size(); ++i)
        for (int j = 0; j < (int)b.size(); ++j) s[i + j] += a[i] * b[j];
      return s;
    }
    int k = 2, M = 4;
    while (M < l) M <<= 1, ++k;
    assert(k <= level);
    setwy(k);
    vector<mint> s(M);
    for (int i = 0; i < (int)a.size(); ++i) s[i] = a[i];
    fft4(s, k);
    if (a.size() == b.size() && a == b) {
      for (int i = 0; i < M; ++i) s[i] *= s[i];
    } else {
      vector<mint> t(M);
      for (int i = 0; i < (int)b.size(); ++i) t[i] = b[i];
      fft4(t, k);
      for (int i = 0; i < M; ++i) s[i] *= t[i];
    }
    ifft4(s, k);
    s.resize(l);
    mint invm = mint(M).inverse();
    for (int i = 0; i < l; ++i) s[i] *= invm;
    return s;
  }

  void ntt_doubling(vector<mint> &a) {
    int M = (int)a.size();
    auto b = a;
    intt(b);
    mint r = 1, zeta = mint(pr).pow((mint::get_mod() - 1) / (M << 1));
    for (int i = 0; i < M; i++) b[i] *= r, r *= zeta;
    ntt(b);
    copy(begin(b), end(b), back_inserter(a));
  }
};

template <typename Int, typename UInt, typename Long, typename ULong, int id>
struct ArbitraryLazyMontgomeryModIntBase {
  using mint = ArbitraryLazyMontgomeryModIntBase;

  inline static UInt mod;
  inline static UInt r;
  inline static UInt n2;
  static constexpr int bit_length = sizeof(UInt) * 8;

  static UInt get_r() {
    UInt ret = mod;
    while (mod * ret != 1) ret *= UInt(2) - mod * ret;
    return ret;
  }
  static void set_mod(UInt m) {
    assert(m < (UInt(1u) << (bit_length - 2)));
    assert((m & 1) == 1);
    mod = m, n2 = -ULong(m) % m, r = get_r();
  }
  UInt a;

  ArbitraryLazyMontgomeryModIntBase() : a(0) {}
  ArbitraryLazyMontgomeryModIntBase(const Long &b)
      : a(reduce(ULong(b % mod + mod) * n2)){};

  static UInt reduce(const ULong &b) {
    return (b + ULong(UInt(b) * UInt(-r)) * mod) >> bit_length;
  }

  mint &operator+=(const mint &b) {
    if (Int(a += b.a - 2 * mod) < 0) a += 2 * mod;
    return *this;
  }
  mint &operator-=(const mint &b) {
    if (Int(a -= b.a) < 0) a += 2 * mod;
    return *this;
  }
  mint &operator*=(const mint &b) {
    a = reduce(ULong(a) * b.a);
    return *this;
  }
  mint &operator/=(const mint &b) {
    *this *= b.inverse();
    return *this;
  }

  mint operator+(const mint &b) const { return mint(*this) += b; }
  mint operator-(const mint &b) const { return mint(*this) -= b; }
  mint operator*(const mint &b) const { return mint(*this) *= b; }
  mint operator/(const mint &b) const { return mint(*this) /= b; }

  bool operator==(const mint &b) const {
    return (a >= mod ? a - mod : a) == (b.a >= mod ? b.a - mod : b.a);
  }
  bool operator!=(const mint &b) const {
    return (a >= mod ? a - mod : a) != (b.a >= mod ? b.a - mod : b.a);
  }
  mint operator-() const { return mint(0) - mint(*this); }
  mint operator+() const { return mint(*this); }

  mint pow(ULong n) const {
    mint ret(1), mul(*this);
    while (n > 0) {
      if (n & 1) ret *= mul;
      mul *= mul, n >>= 1;
    }
    return ret;
  }

  friend ostream &operator<<(ostream &os, const mint &b) {
    return os << b.get();
  }

  friend istream &operator>>(istream &is, mint &b) {
    Long t;
    is >> t;
    b = ArbitraryLazyMontgomeryModIntBase(t);
    return (is);
  }

  mint inverse() const {
    Int x = get(), y = get_mod(), u = 1, v = 0;
    while (y > 0) {
      Int t = x / y;
      swap(x -= t * y, y);
      swap(u -= t * v, v);
    }
    return mint{u};
  }

  UInt get() const {
    UInt ret = reduce(a);
    return ret >= mod ? ret - mod : ret;
  }

  static UInt get_mod() { return mod; }
};

// id に適当な乱数を割り当てて使う
template <int id>
using ArbitraryLazyMontgomeryModInt =
    ArbitraryLazyMontgomeryModIntBase<int, unsigned int, long long,
                                      unsigned long long, id>;
template <int id>
using ArbitraryLazyMontgomeryModInt64bit =
    ArbitraryLazyMontgomeryModIntBase<long long, unsigned long long, __int128_t,
                                      __uint128_t, id>;

namespace ArbitraryNTT {
using i64 = int64_t;
using u128 = __uint128_t;
constexpr int32_t m0 = 167772161;
constexpr int32_t m1 = 469762049;
constexpr int32_t m2 = 754974721;
using mint0 = LazyMontgomeryModInt<m0>;
using mint1 = LazyMontgomeryModInt<m1>;
using mint2 = LazyMontgomeryModInt<m2>;
constexpr int r01 = mint1(m0).inverse().get();
constexpr int r02 = mint2(m0).inverse().get();
constexpr int r12 = mint2(m1).inverse().get();
constexpr int r02r12 = i64(r02) * r12 % m2;
constexpr i64 w1 = m0;
constexpr i64 w2 = i64(m0) * m1;

template <typename T, typename submint>
vector<submint> mul(const vector<T> &a, const vector<T> &b) {
  static NTT<submint> ntt;
  vector<submint> s(a.size()), t(b.size());
  for (int i = 0; i < (int)a.size(); ++i) s[i] = i64(a[i] % submint::get_mod());
  for (int i = 0; i < (int)b.size(); ++i) t[i] = i64(b[i] % submint::get_mod());
  return ntt.multiply(s, t);
}

template <typename T>
vector<int> multiply(const vector<T> &s, const vector<T> &t, int mod) {
  auto d0 = mul<T, mint0>(s, t);
  auto d1 = mul<T, mint1>(s, t);
  auto d2 = mul<T, mint2>(s, t);
  int n = d0.size();
  vector<int> ret(n);
  const int W1 = w1 % mod;
  const int W2 = w2 % mod;
  for (int i = 0; i < n; i++) {
    int n1 = d1[i].get(), n2 = d2[i].get(), a = d0[i].get();
    int b = i64(n1 + m1 - a) * r01 % m1;
    int c = (i64(n2 + m2 - a) * r02r12 + i64(m2 - b) * r12) % m2;
    ret[i] = (i64(a) + i64(b) * W1 + i64(c) * W2) % mod;
  }
  return ret;
}

template <typename mint>
vector<mint> multiply(const vector<mint> &a, const vector<mint> &b) {
  if (a.empty() || b.empty()) return {};
  if (min<int>(a.size(), b.size()) < 128) {
    vector<mint> ret(a.size() + b.size() - 1);
    for (int i = 0; i < (int)a.size(); ++i)
      for (int j = 0; j < (int)b.size(); ++j) ret[i + j] += a[i] * b[j];
    return ret;
  }
  vector<int> s(a.size()), t(b.size());
  for (int i = 0; i < (int)a.size(); ++i) s[i] = a[i].get();
  for (int i = 0; i < (int)b.size(); ++i) t[i] = b[i].get();
  vector<int> u = multiply<int>(s, t, mint::get_mod());
  vector<mint> ret(u.size());
  for (int i = 0; i < (int)u.size(); ++i) ret[i] = mint(u[i]);
  return ret;
}

template <typename T>
vector<u128> multiply_u128(const vector<T> &s, const vector<T> &t) {
  if (s.empty() || t.empty()) return {};
  if (min<int>(s.size(), t.size()) < 128) {
    vector<u128> ret(s.size() + t.size() - 1);
    for (int i = 0; i < (int)s.size(); ++i)
      for (int j = 0; j < (int)t.size(); ++j) ret[i + j] += i64(s[i]) * t[j];
    return ret;
  }
  auto d0 = mul<T, mint0>(s, t);
  auto d1 = mul<T, mint1>(s, t);
  auto d2 = mul<T, mint2>(s, t);
  int n = d0.size();
  vector<u128> ret(n);
  for (int i = 0; i < n; i++) {
    i64 n1 = d1[i].get(), n2 = d2[i].get();
    i64 a = d0[i].get();
    i64 b = (n1 + m1 - a) * r01 % m1;
    i64 c = ((n2 + m2 - a) * r02r12 + (m2 - b) * r12) % m2;
    ret[i] = a + b * w1 + u128(c) * w2;
  }
  return ret;
}
}  // namespace ArbitraryNTT


template <typename mint>
struct FormalPowerSeries : vector<mint> {
  using vector<mint>::vector;
  using FPS = FormalPowerSeries;

  FPS &operator+=(const FPS &r) {
    if (r.size() > this->size()) this->resize(r.size());
    for (int i = 0; i < (int)r.size(); i++) (*this)[i] += r[i];
    return *this;
  }

  FPS &operator+=(const mint &r) {
    if (this->empty()) this->resize(1);
    (*this)[0] += r;
    return *this;
  }

  FPS &operator-=(const FPS &r) {
    if (r.size() > this->size()) this->resize(r.size());
    for (int i = 0; i < (int)r.size(); i++) (*this)[i] -= r[i];
    return *this;
  }

  FPS &operator-=(const mint &r) {
    if (this->empty()) this->resize(1);
    (*this)[0] -= r;
    return *this;
  }

  FPS &operator*=(const mint &v) {
    // f *= f[i] の場合も、全係数を更新前の f[i] で掛ける。
    const mint scale = v;
    for (int k = 0; k < (int)this->size(); k++) (*this)[k] *= scale;
    return *this;
  }

  FPS &operator/=(const FPS &r) {
    FPS divisor(r);
    divisor.shrink();
    assert(!divisor.empty());
    this->shrink();
    if (this->size() < divisor.size()) {
      this->clear();
      return *this;
    }
    int n = this->size() - divisor.size() + 1;
    if ((int)divisor.size() <= 64) {
      FPS f(*this), g(divisor);
      mint coeff = g.back().inverse();
      for (auto &x : g) x *= coeff;
      int deg = (int)f.size() - (int)g.size() + 1;
      int gs = g.size();
      FPS quo(deg);
      for (int i = deg - 1; i >= 0; i--) {
        quo[i] = f[i + gs - 1];
        for (int j = 0; j < gs; j++) f[i + j] -= quo[i] * g[j];
      }
      *this = quo * coeff;
      this->resize(n, mint(0));
      return *this;
    }
    return *this = ((*this).rev().pre(n) * divisor.rev().inv(n)).pre(n).rev();
  }

  FPS &operator%=(const FPS &r) {
    *this -= *this / r * r;
    shrink();
    return *this;
  }

  FPS operator+(const FPS &r) const { return FPS(*this) += r; }
  FPS operator+(const mint &v) const { return FPS(*this) += v; }
  FPS operator-(const FPS &r) const { return FPS(*this) -= r; }
  FPS operator-(const mint &v) const { return FPS(*this) -= v; }
  FPS operator*(const FPS &r) const { return FPS(*this) *= r; }
  FPS operator*(const mint &v) const { return FPS(*this) *= v; }
  FPS operator/(const FPS &r) const { return FPS(*this) /= r; }
  FPS operator%(const FPS &r) const { return FPS(*this) %= r; }
  FPS operator-() const {
    FPS ret(this->size());
    for (int i = 0; i < (int)this->size(); i++) ret[i] = -(*this)[i];
    return ret;
  }

  void shrink() {
    while (this->size() && this->back() == mint(0)) this->pop_back();
  }

  FPS rev() const {
    FPS ret(*this);
    reverse(begin(ret), end(ret));
    return ret;
  }

  FPS dot(FPS r) const {
    FPS ret(min(this->size(), r.size()));
    for (int i = 0; i < (int)ret.size(); i++) ret[i] = (*this)[i] * r[i];
    return ret;
  }

  // 前 sz 項を取ってくる。sz に足りない項は 0 埋めする
  FPS pre(int sz) const {
    assert(sz >= 0);
    FPS ret(begin(*this), begin(*this) + min((int)this->size(), sz));
    if ((int)ret.size() < sz) ret.resize(sz);
    return ret;
  }

  FPS operator>>(int sz) const {
    assert(sz >= 0);
    if ((int)this->size() <= sz) return {};
    FPS ret(*this);
    ret.erase(ret.begin(), ret.begin() + sz);
    return ret;
  }

  FPS operator<<(int sz) const {
    assert(sz >= 0);
    FPS ret(*this);
    ret.insert(ret.begin(), sz, mint(0));
    return ret;
  }

  FPS diff() const {
    const int n = (int)this->size();
    FPS ret(max(0, n - 1));
    mint one(1), coeff(1);
    for (int i = 1; i < n; i++) {
      ret[i - 1] = (*this)[i] * coeff;
      coeff += one;
    }
    return ret;
  }

  FPS integral() const {
    const int n = (int)this->size();
    FPS ret(n + 1);
    ret[0] = mint(0);
    if (n > 0) ret[1] = mint(1);
    auto mod = mint::get_mod();
    assert(uint64_t(n) < uint64_t(mod));
    for (int i = 2; i <= n; i++) ret[i] = (-ret[mod % i]) * (mod / i);
    for (int i = 0; i < n; i++) ret[i + 1] *= (*this)[i];
    return ret;
  }

  mint eval(mint x) const {
    mint r = 0, w = 1;
    for (auto &v : *this) r += w * v, w *= x;
    return r;
  }

  FPS log(int deg = -1) const {
    if (deg == -1) deg = (int)this->size();
    assert(deg >= 0 && uint64_t(deg) <= uint64_t(mint::get_mod()));
    if (deg == 0) return {};
    assert(!this->empty() && (*this)[0] == mint(1));
    return (this->pre(deg).diff() * this->inv(deg)).pre(deg - 1).integral();
  }

  FPS pow(int64_t k, int deg = -1) const {
    const int n = (int)this->size();
    if (deg == -1) deg = n;
    assert(k >= 0 && deg >= 0);
    assert(uint64_t(deg) <= uint64_t(mint::get_mod()));
    if (deg == 0) return {};
    if (k == 0) {
      FPS ret(deg);
      if (deg) ret[0] = 1;
      return ret;
    }
    for (int i = 0; i < min(n, deg); i++) {
      if ((*this)[i] != mint(0)) {
        if (i && k > (deg - 1) / i) return FPS(deg, mint(0));
        int shift = int(i * k), need = deg - shift;
        mint rev = mint(1) / (*this)[i];
        FPS ret = ((((*this >> i).pre(need) * rev).log(need)) * mint(k)).exp(need);
        ret *= (*this)[i].pow(k);
        return (ret << shift).pre(deg);
      }
      if (k > (deg - 1) / (i + 1)) return FPS(deg, mint(0));
    }
    return FPS(deg, mint(0));
  }

  static void *ntt_ptr;
  static void set_fft();
  FPS &operator*=(const FPS &r);
  void ntt();
  void intt();
  void ntt_doubling();
  static int ntt_pr();
  FPS inv(int deg = -1) const;
  FPS exp(int deg = -1) const;
};
template <typename mint>
void *FormalPowerSeries<mint>::ntt_ptr = nullptr;

template <typename mint>
void FormalPowerSeries<mint>::set_fft() {
  ntt_ptr = nullptr;
}

template <typename mint>
void FormalPowerSeries<mint>::ntt() {
  exit(1);
}

template <typename mint>
void FormalPowerSeries<mint>::intt() {
  exit(1);
}

template <typename mint>
void FormalPowerSeries<mint>::ntt_doubling() {
  exit(1);
}

template <typename mint>
int FormalPowerSeries<mint>::ntt_pr() {
  exit(1);
}

namespace fps_detail {
template <typename Mint>
vector<Mint> convolution(const vector<Mint> &a, const vector<Mint> &b) {
  return ArbitraryNTT::multiply(a, b);
}
template <uint32_t Mod>
vector<LazyMontgomeryModInt<Mod>> convolution(
    const vector<LazyMontgomeryModInt<Mod>> &a,
    const vector<LazyMontgomeryModInt<Mod>> &b) {
  // 十分な 2 冪根がある固定法のみ直接 NTT。それ以外は CRT。
  if constexpr (__builtin_ctz(Mod - 1) >= 3) {
    if (a.empty() || b.empty()) return {};
    if (a.size() + b.size() - 1 <= (size_t(1) << __builtin_ctz(Mod - 1))) {
      static NTT<LazyMontgomeryModInt<Mod>> engine;
      return engine.multiply(a, b);
    }
  }
  return ArbitraryNTT::multiply(a, b);
}
}  // namespace fps_detail

template <typename mint>
FormalPowerSeries<mint>& FormalPowerSeries<mint>::operator*=(
    const FormalPowerSeries<mint>& r) {
  if (this->empty() || r.empty()) {
    this->clear();
    return *this;
  }
  auto ret = fps_detail::convolution(
      static_cast<const vector<mint>&>(*this), static_cast<const vector<mint>&>(r));
  return *this = FormalPowerSeries<mint>(ret.begin(), ret.end());
}

template <typename mint>
FormalPowerSeries<mint> FormalPowerSeries<mint>::inv(int deg) const {
  if (deg == -1) deg = (*this).size();
  assert(deg >= 0);
  if (deg == 0) return {};
  assert(!this->empty() && (*this)[0] != mint(0));
  FormalPowerSeries<mint> ret({mint(1) / (*this)[0]});
  for (int i = 1; i < deg; i <<= 1) {
    int next = min(deg, i << 1);
    ret = (ret + ret - ret * (ret * this->pre(next)).pre(next)).pre(next);
  }
  return ret.pre(deg);
}

template <typename mint>
FormalPowerSeries<mint> FormalPowerSeries<mint>::exp(int deg) const {
  if (deg == -1) deg = (int)this->size();
  assert(deg >= 0 && uint64_t(deg) <= uint64_t(mint::get_mod()));
  if (deg == 0) return {};
  assert(this->empty() || (*this)[0] == mint(0));
  FormalPowerSeries<mint> ret({mint(1)});
  for (int i = 1; i < deg; i <<= 1) {
    int next = min(deg, i << 1);
    ret = (ret * (pre(next) + mint(1) - ret.log(next))).pre(next);
  }
  return ret.pre(deg);
}

#ifndef FPS_NO_DEFAULT_ALIASES
using mint = LazyMontgomeryModInt<1000000007>;
using fps = FormalPowerSeries<mint>;
#endif

#endif  // FORMAL_POWER_SERIES_CPP


#include <limits>

template <typename mint>
mint interpolate_consecutive(const vector<mint> &y, mint a) {
  const int n = (int)y.size();
  assert((uint64_t)n < mint::get_mod());
  if (n == 0) return mint(0);
  if (a.get() < (uint64_t)n) return y[a.get()];
  vector<mint> ifact(n, mint(1)), pref(n + 1, mint(1)), suff(n + 1, mint(1));
  mint fact = 1;
  for (int i = 1; i < n; ++i) fact *= mint(i);
  ifact[n - 1] = fact.inverse();
  for (int i = n - 1; i > 0; --i) ifact[i - 1] = ifact[i] * mint(i);
  for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] * (a - mint(i));
  for (int i = n - 1; i >= 0; --i) suff[i] = suff[i + 1] * (a - mint(i));
  mint answer = 0;
  for (int i = 0; i < n; ++i) {
    mint term = y[i] * ifact[i] * ifact[n - 1 - i] * pref[i] * suff[i + 1];
    answer += ((n - 1 - i) & 1) ? -term : term;
  }
  return answer;
}

template <typename mint>
vector<mint> sampling_point_shift(const vector<mint> &y, mint a, int m) {
  using FPS = FormalPowerSeries<mint>;
  const int n = (int)y.size();
  assert(m >= 0 && (uint64_t)n < mint::get_mod());
  if (n == 0 || m == 0) return vector<mint>(m);
  if (n == 1) return vector<mint>(m, y[0]);
  assert((int64_t)n + m - 1 <= numeric_limits<int>::max());
  vector<mint> ifact(n, mint(1));
  mint fact = 1;
  for (int i = 1; i < n; ++i) fact *= mint(i);
  ifact[n - 1] = fact.inverse();
  for (int i = n - 1; i > 0; --i) ifact[i - 1] = ifact[i] * mint(i);
  FPS weights(n);
  for (int i = 0; i < n; ++i) {
    weights[i] = y[i] * ifact[i] * ifact[n - 1 - i];
    if ((n - 1 - i) & 1) weights[i] = -weights[i];
  }

  const int len = n + m - 1;
  FPS inverse(len);
  vector<mint> factors(len), prod(len + 1, mint(1));
  mint x = a - mint(n - 1);
  for (int i = 0; i < len; ++i, x += mint(1)) {
    factors[i] = x;
    prod[i + 1] = prod[i] * (x == mint(0) ? mint(1) : x);
  }
  mint inv_prod = prod.back().inverse();
  for (int i = len - 1; i >= 0; --i) {
    if (factors[i] == mint(0)) continue;
    inverse[i] = inv_prod * prod[i];
    inv_prod *= factors[i];
  }
  FPS conv = weights * inverse;
  mint window = 1;
  for (int i = 0; i < n; ++i)
    if (factors[i] != mint(0)) window *= factors[i];
  vector<mint> result(m);
  x = a;
  for (int i = 0; i < m; ++i, x += mint(1)) {
    result[i] = x.get() < (uint64_t)n ? y[x.get()] : window * conv[n - 1 + i];
    if (i + 1 < m) {
      if (factors[i] != mint(0)) window *= inverse[i];
      if (factors[n + i] != mint(0)) window *= factors[n + i];
    }
  }
  return result;
}
#endif


/*
<多点評価 / 積木>
  [使い方]

    vector<mint> xs = {0, 1, 2};
    auto ys = MultipointEvaluation(fps{1, 2, 3}, xs); // {1, 6, 17}
    ProductTree<mint> tree(xs);
    auto zs = tree.evaluate(f); // 同じ評価点で繰り返し使える
    multipoint_evaluation(f, xs) も同じ関数。

  [各関数の入力と返り値]
    MultipointEvaluation(f,xs), multipoint_evaluation(f,xs)
      入力: 多項式 f の係数列（fps）と、評価する点の列 xs（vector<mint>）。
      返り値: vector<mint>{f(xs[0]),...,f(xs[m-1])}（m=xs.size()）。
        点の入力順を保ち、同じ点を複数指定してもよい。
        f が零多項式なら m 個の 0、xs が空なら空列を返す。
    ProductTree<mint>(xs)
      入力: 評価点の列 xs（vector<mint>）。
      結果: 各区間の積 prod(x-xs[i]) を保持する積木を構築する。
        xs をコピーして所有する。同じ点集合での評価や補間に再利用できる。
    tree.evaluate(f)
      入力: 評価する多項式 f の係数列（fps）。
      返り値: tree に保存された点の順に並ぶ評価値の列（vector<mint>）。
        MultipointEvaluation(f,tree.xs) と同じ値を、積木を再利用して求める。
    InnerMultipointEvaluation(f,xs,tree)
      入力: 多項式 f、評価点 xs、構築済みの積木 tree。xs==tree.xs が必要。
      返り値: tree.evaluate(f) と同じ評価値の列（vector<mint>）。
    tree.build(), tree.build_ntt()
      入力: 追加の引数なし。保存済みの評価点を使って積木を再構築する。
      返り値: なし。コンストラクタで構築されるため、通常は直接呼ぶ必要はない。
        build_ntt() も、この実装では build() と同じ処理。

  [仕様 / 前提]
    係数は体（素数 mod）。評価点の重複を許す。空の f は零多項式。
    戻り値は入力と同じ順序の {f(xs[0]), ..., f(xs[m-1])}。
    tree は評価点を所有するため、一時 vector を渡してもよい。
    buf[i] は区間 [l[i], r[i]) の積 prod(x-xs[j])（通常の係数列）。

  [計算量]
    D = f.size(), m = xs.size(), M(n) = n 項の畳み込みの計算量。
    構築 O(M(m) log m)、評価 O(M(D) + M(m) log m)、空間 O(m log m + D)。
    D,m が同程度なら O(m log^2 m)。
*/
#ifndef MULTIPOINT_EVALUATION_CPP
#define MULTIPOINT_EVALUATION_CPP


template <typename mint>
struct ProductTree {
  using fps = FormalPowerSeries<mint>;
  vector<mint> xs;
  vector<fps> buf;
  int N, xsz;
  vector<int> l, r;

  explicit ProductTree(const vector<mint>& points)
      : xs(points), N(1), xsz((int)points.size()) {
    while (N < xsz) N *= 2;
    build();
  }

  void build() {
    buf.assign(2 * N, fps{mint(1)});
    l.assign(2 * N, xsz);
    r.assign(2 * N, xsz);
    for (int i = 0; i < xsz; ++i) {
      buf[N + i] = {-xs[i], mint(1)};
      l[N + i] = i;
      r[N + i] = i + 1;
    }
    for (int i = N - 1; i; --i) {
      l[i] = l[2 * i];
      r[i] = r[2 * i + 1];
      buf[i] = buf[2 * i] * buf[2 * i + 1];
    }
  }

  // 旧 API 互換。現在の任意 mod FPS では係数表示の積木を構築する。
  void build_ntt() { build(); }

  vector<mint> evaluate(const fps& f) const {
    vector<mint> values(xsz);
    if (!xsz || f.empty()) return values;
    auto visit = [&](auto&& self, const fps& input, int node) -> void {
      if (l[node] == r[node]) return;
      fps remainder = input % buf[node];
      if (remainder.size() <= 32 || node >= N) {
        for (int i = l[node]; i < r[node]; ++i)
          values[i] = remainder.eval(xs[i]);
        return;
      }
      self(self, remainder, 2 * node);
      self(self, remainder, 2 * node + 1);
    };
    visit(visit, f, 1);
    return values;
  }
};

template <typename mint>
vector<mint> InnerMultipointEvaluation(const FormalPowerSeries<mint>& f,
                                       const vector<mint>& xs,
                                       const ProductTree<mint>& tree) {
  assert(xs == tree.xs);
  return tree.evaluate(f);
}

template <typename mint>
vector<mint> MultipointEvaluation(const FormalPowerSeries<mint>& f,
                                  const vector<mint>& xs) {
  if (f.empty() || xs.empty()) return vector<mint>(xs.size());
  return ProductTree<mint>(xs).evaluate(f);
}

template <typename mint>
vector<mint> multipoint_evaluation(const FormalPowerSeries<mint>& f,
                                  const vector<mint>& xs) {
  return MultipointEvaluation(f, xs);
}
#endif


/*
<疎な FPS の基本演算>

  SparseFPS<mint> s = {{0, 1}, {3, 2}, {10, 5}}; // 1+2x^3+5x^10
  auto s2 = fps_to_sparse(f);                   // 通常の FPS から変換
  auto a = fps_mul_sparse(f, s, N);             // f*s mod x^N
  auto b = fps_div_sparse(f, s, N);             // f/s mod x^N、s(0)!=0
  auto c = fps_inv_sparse(s, N);                // 1/s、s(0)!=0
  auto d = fps_log_sparse(s, N);                // log(s)、s(0)=1
  auto e = fps_exp_sparse(s, N);                // exp(s)、s(0)=0
  auto h = fps_pow_sparse(s, k, N);             // s^k、int64_t k>=0
  auto q = fps_pow_unit_sparse(s, mint(1)/mint(2), N); // 定数項1の有理数べき
  auto r = fps_sqrt_sparse(s, N);               // r*r=s mod x^N、なければ空列
  inv/log/exp/pow/pow_unit/sqrt は通常の FPS を渡すことも可能。

  [各関数の入力と返り値]
    以下の f は通常の係数列 fps、s は SparseFPS<mint>、N は非負の項数。
    fps_to_sparse 以外の返り値は通常の係数列 fps（疎な形式ではない）。
    fps_to_sparse(f)
      入力: 通常の係数列 f。
      返り値: 非零係数だけを (次数,係数) の組にした SparseFPS<mint>。
        次数の昇順で並び、零多項式なら空列。
    fps_mul_sparse(f,s,N)
      入力: 通常の係数列 f、掛ける疎な多項式 s、必要な項数 N。
      返り値: f(x)*s(x) の次数 N 未満の係数を持つ長さ N の fps。
    fps_div_sparse(f,s,N)
      入力: 通常の係数列 f、定数項が非零の疎な除数 s、必要な項数 N。
      返り値: s(x)*g(x)=f(x) mod x^N を満たす長さ N の fps g。
        多項式除算の商ではなく、FPS として割った結果を返す。
    fps_inv_sparse(s,N)
      入力: 定数項が非零の疎な FPS s と必要な項数 N。
      返り値: s(x)*g(x)=1 mod x^N を満たす長さ N の逆元の係数列 g。
    fps_log_sparse(s,N)
      入力: 定数項が 1 の疎な FPS s と必要な項数 N。
      返り値: log(s(x)) の次数 N 未満の係数列（長さ N）。定数項は 0。
    fps_exp_sparse(s,N)
      入力: 定数項が 0 の疎な FPS s と必要な項数 N。
      返り値: exp(s(x)) の次数 N 未満の係数列（長さ N）。N>0 なら定数項は 1。
    fps_pow_sparse(s,k,N)
      入力: 疎な FPS s、非負の int64_t の指数 k、必要な項数 N。
      返り値: s(x)^k の次数 N 未満の係数列（長さ N）。s の先頭が 0 でもよい。
        k=0 なら 1 mod x^N の係数列を返す。
    fps_pow_unit_sparse(s,alpha,N)
      入力: 定数項が 1 の疎な FPS s、mint 型の指数 alpha、必要な項数 N。
      返り値: exp(alpha*log(s(x))) の次数 N 未満の係数列（長さ N）。
        alpha=mint(a)/mint(b) で、分母が可逆な有理数べきも指定できる。
    fps_sqrt_sparse(s,N)
      入力: 疎な FPS s と必要な項数 N。
      返り値: g(x)^2=s(x) mod x^N を満たす長さ N の係数列 g を一つ返す。
        解がなければ空列。s=0 mod x^N なら N 項すべて 0 を返す。
    通常の FPS を受け取る inv/log/exp/pow/pow_unit/sqrt の同名関数
      入力: 上記の s を通常の係数列 f に置き換えたもの。他の引数は同じ。
        この形式だけは N を省略または -1 にでき、その場合は f.size() 項を求める。
      返り値: f を疎な形式に変換して上記の関数を実行した結果と同じ。

  入力 s は「非負次数の昇順・重複なし・非零係数」の列。
  fps_to_sparse 以外で作った s も上記条件を守ること (assert で検査)。
  N は項数。N を受け取る関数は正常時に N 項を返す。N=0 では空列。
  p は奇素数、log/exp/pow/pow_unit/sqrt は N<=p。
  sqrt の高次の自由な係数は 0 とする。0^0=1。
  計算量 O(N(K+1)+K)、領域 O(N+K)、K は疎な入力の非零項数。
  pow の定数項の累乗は追加 O(log k)、sqrt は追加 O(log^2 p)。
  通常の FPS 入力を変換する際は追加 O(f.size())。
  漸化式: h=exp(f) なら h'=f'h、h=f^a なら fh'=af'h。
*/
#ifndef FPS_SPARSE_CPP
#define FPS_SPARSE_CPP
/*
<FPS の平方根 (Newton 法 + Tonelli-Shanks)>

  auto g = fps_sqrt(f, N);  // g*g == f (mod x^N)、N 項を返す

  [各関数の入力と返り値]
    fps_sqrt(f, deg=-1)
      入力: FPS f の係数列と、求める項数 deg。
        deg を省略または -1 にすると f.size() 項を求める。
      返り値: g(x)^2=f(x) mod x^deg を満たす g の係数列（長さ deg の fps）。
        解が複数ある場合はそのうち一つを返す。先頭が 0 の場合に自由に選べる
        高次係数は 0 とする。f=0 mod x^deg なら deg 項すべて 0 を返す。
        平方根が存在しなければ空列。deg=0 の正常な結果も空列。
    mod_sqrt(a,p)
      入力: 整数 a と法 p（ともに int64_t）、0<=a<p、2<p<2^30 の素数 p。
      返り値: r*r=a mod p を満たす 0<=r<p の整数 r（int64_t）。
        存在しなければ -1。複数ある場合、最小の平方根を返す保証はない。

  [計算量・条件]
    fps_sqrt は O(N log N + log^2 p)。法は 2<p<2^30 の素数。
*/

#ifndef FPS_SQRT_CPP
#define FPS_SQRT_CPP


inline int64_t mod_sqrt(const int64_t &a, const int64_t &p) {
  assert(0 <= a && a < p);
  if (a < 2) return a;
  using Mint = ArbitraryLazyMontgomeryModInt<409075245>;
  Mint::set_mod(p);
  if (Mint(a).pow((p - 1) >> 1) != 1) return -1;
  Mint b = 1, one = 1;
  while (b.pow((p - 1) >> 1) == 1) b += one;
  int64_t m = p - 1, e = 0;
  while (m % 2 == 0) m >>= 1, e += 1;
  Mint x = Mint(a).pow((m - 1) >> 1);
  Mint y = Mint(a) * x * x;
  x *= a;
  Mint z = Mint(b).pow(m);
  while (y != 1) {
    int64_t j = 0;
    Mint t = y;
    while (t != one) {
      j += 1;
      t *= t;
    }
    z = z.pow(int64_t(1) << (e - j - 1));
    x *= z;
    z *= z;
    y *= z;
    e = j;
  }
  return x.get();
}

template <typename mint>
FormalPowerSeries<mint> fps_sqrt(const FormalPowerSeries<mint> &f, int deg = -1) {
  if (deg == -1) deg = (int)f.size();
  assert(deg >= 0);
  if (deg == 0) return {};
  if ((int)f.size() == 0) return FormalPowerSeries<mint>(deg, 0);
  if (f[0] == mint(0)) {
    for (int i = 1; i < min(deg, (int)f.size()); i++) {
      if (f[i] != mint(0)) {
        if (i & 1) return {};
        if (deg - i / 2 <= 0) break;
        auto ret = fps_sqrt((f >> i).pre(deg - i), deg - i);
        if (ret.empty()) return {};
        ret = ret << (i / 2);
        if ((int)ret.size() < deg) ret.resize(deg, mint(0));
        return ret;
      }
    }
    return FormalPowerSeries<mint>(deg, 0);
  }

  int64_t sqr = mod_sqrt(f[0].get(), mint::get_mod());
  if (sqr == -1) return {};
  assert(sqr * sqr % mint::get_mod() == f[0].get());
  FormalPowerSeries<mint> ret = {mint(sqr)};
  mint inv2 = mint(2).inverse();
  for (int i = 1; i < deg; i <<= 1) {
    int next = min(deg, i << 1);
    ret = (ret + (f.pre(next) * ret.inv(next)).pre(next)) * inv2;
  }
  return ret.pre(deg);
}

#endif  // FPS_SQRT_CPP


#include <utility>

template <typename Mint>
using SparseFPS = vector<pair<int, Mint>>;

template <typename Mint>
SparseFPS<Mint> fps_to_sparse(const FormalPowerSeries<Mint>& f) {
  SparseFPS<Mint> ret;
  for (int i = 0; i < (int)f.size(); ++i)
    if (f[i] != Mint(0)) ret.emplace_back(i, f[i]);
  return ret;
}

namespace fps_sparse_detail {
template <typename Mint>
void validate(const SparseFPS<Mint>& f, int n) {
  assert(n >= 0);
  int last = -1;
  for (auto [d, c] : f) {
    assert(d > last && c != Mint(0));
    last = d;
  }
}
template <typename Mint>
Mint constant(const SparseFPS<Mint>& f) {
  return !f.empty() && f[0].first == 0 ? f[0].second : Mint(0);
}
template <typename Mint>
vector<Mint> inverses(int n) {
  assert(uint64_t(n) <= uint64_t(Mint::get_mod()));
  vector<Mint> inv(n);
  if (n > 1) inv[1] = 1;
  for (int i = 2; i < n; ++i)
    inv[i] = -inv[Mint::get_mod() % i] * Mint(Mint::get_mod() / i);
  return inv;
}
}  // namespace fps_sparse_detail

template <typename Mint>
FormalPowerSeries<Mint> fps_mul_sparse(const FormalPowerSeries<Mint>& f,
                                      const SparseFPS<Mint>& g, int n) {
  fps_sparse_detail::validate(g, n);
  FormalPowerSeries<Mint> ret(n);
  for (auto [d, c] : g) {
    if (d >= n) break;
    for (int i = 0; i < min(int(f.size()), n-d); ++i) ret[i+d] += f[i]*c;
  }
  return ret;
}

template <typename Mint>
FormalPowerSeries<Mint> fps_div_sparse(const FormalPowerSeries<Mint>& f,
                                      const SparseFPS<Mint>& g, int n) {
  fps_sparse_detail::validate(g, n);
  if (n == 0) return {};
  Mint c = fps_sparse_detail::constant(g);
  assert(c != Mint(0));
  Mint ic = c.inverse();
  auto ret = f.pre(n);
  for (int i = 0; i < n; ++i) {
    for (auto [d, v] : g) {
      if (d > i) break;
      if (d) ret[i] -= v * ret[i-d];
    }
    ret[i] *= ic;
  }
  return ret;
}

template <typename Mint>
FormalPowerSeries<Mint> fps_inv_sparse(const SparseFPS<Mint>& f, int n) {
  return fps_div_sparse(FormalPowerSeries<Mint>{1}, f, n);
}

template <typename Mint>
FormalPowerSeries<Mint> fps_log_sparse(const SparseFPS<Mint>& f, int n) {
  fps_sparse_detail::validate(f, n);
  assert(uint64_t(n) <= uint64_t(Mint::get_mod()));
  if (n == 0) return {};
  assert(fps_sparse_detail::constant(f) == Mint(1));
  FormalPowerSeries<Mint> df(max(0, n-1));
  for (auto [d, c] : f) {
    if (d >= n) break;
    if (d) df[d-1] = Mint(d) * c;
  }
  return fps_div_sparse(df, f, n-1).integral();
}

template <typename Mint>
FormalPowerSeries<Mint> fps_exp_sparse(const SparseFPS<Mint>& f, int n) {
  fps_sparse_detail::validate(f, n);
  auto inv = fps_sparse_detail::inverses<Mint>(n);
  if (n == 0) return {};
  assert(fps_sparse_detail::constant(f) == Mint(0));
  FormalPowerSeries<Mint> ret(n);
  ret[0] = 1;
  for (int i = 1; i < n; ++i) {
    for (auto [d, c] : f) {
      if (d > i) break;
      ret[i] += Mint(d) * c * ret[i-d];
    }
    ret[i] *= inv[i];
  }
  return ret;
}

template <typename Mint>
FormalPowerSeries<Mint> fps_pow_unit_sparse(const SparseFPS<Mint>& f,
                                           Mint alpha, int n) {
  fps_sparse_detail::validate(f, n);
  auto inv = fps_sparse_detail::inverses<Mint>(n);
  if (n == 0) return {};
  assert(fps_sparse_detail::constant(f) == Mint(1));
  FormalPowerSeries<Mint> ret(n);
  ret[0] = 1;
  for (int i = 1; i < n; ++i) {
    for (auto [d, c] : f) {
      if (d > i) break;
      if (d) ret[i] += ((alpha + Mint(1))*Mint(d) - Mint(i)) * c * ret[i-d];
    }
    ret[i] *= inv[i];
  }
  return ret;
}

template <typename Mint>
FormalPowerSeries<Mint> fps_pow_sparse(const SparseFPS<Mint>& f, int64_t k, int n) {
  fps_sparse_detail::validate(f, n);
  assert(k >= 0 && uint64_t(n) <= uint64_t(Mint::get_mod()));
  if (n == 0) return {};
  if (k == 0) return FormalPowerSeries<Mint>{1}.pre(n);
  if (f.empty()) return FormalPowerSeries<Mint>(n);
  int d = f[0].first;
  if (d && k > (n-1)/d) return FormalPowerSeries<Mint>(n);
  int shift = int(d*k), need = n-shift;
  Mint c = f[0].second, ic = c.inverse();
  SparseFPS<Mint> normalized;
  for (auto [j, v] : f) {
    if (j-d >= need) break;
    normalized.emplace_back(j-d, v*ic);
  }
  auto ret = fps_pow_unit_sparse(normalized, Mint(k), need) * c.pow(k);
  return (ret << shift).pre(n);
}

template <typename Mint>
FormalPowerSeries<Mint> fps_sqrt_sparse(const SparseFPS<Mint>& f, int n) {
  fps_sparse_detail::validate(f, n);
  assert(uint64_t(n) <= uint64_t(Mint::get_mod()));
  if (n == 0) return {};
  if (f.empty() || f[0].first >= n) return FormalPowerSeries<Mint>(n);
  int d = f[0].first;
  if (d & 1) return {};
  int64_t root = mod_sqrt(f[0].second.get(), Mint::get_mod());
  if (root == -1) return {};
  Mint ic = f[0].second.inverse();
  SparseFPS<Mint> normalized;
  for (auto [j, v] : f) {
    if (j >= n) break;
    normalized.emplace_back(j-d, v*ic);
  }
  auto ret = fps_pow_unit_sparse(normalized, Mint(1)/Mint(2), n-d) * Mint(root);
  return (ret << (d/2)).pre(n);
}

template <typename Mint>
FormalPowerSeries<Mint> fps_inv_sparse(const FormalPowerSeries<Mint>& f, int n = -1) {
  return fps_inv_sparse(fps_to_sparse(f), n == -1 ? int(f.size()) : n);
}
template <typename Mint>
FormalPowerSeries<Mint> fps_log_sparse(const FormalPowerSeries<Mint>& f, int n = -1) {
  return fps_log_sparse(fps_to_sparse(f), n == -1 ? int(f.size()) : n);
}
template <typename Mint>
FormalPowerSeries<Mint> fps_exp_sparse(const FormalPowerSeries<Mint>& f, int n = -1) {
  return fps_exp_sparse(fps_to_sparse(f), n == -1 ? int(f.size()) : n);
}
template <typename Mint>
FormalPowerSeries<Mint> fps_pow_sparse(const FormalPowerSeries<Mint>& f,
                                     int64_t k, int n = -1) {
  return fps_pow_sparse(fps_to_sparse(f), k, n == -1 ? int(f.size()) : n);
}
template <typename Mint>
FormalPowerSeries<Mint> fps_pow_unit_sparse(const FormalPowerSeries<Mint>& f,
                                          Mint alpha, int n = -1) {
  return fps_pow_unit_sparse(fps_to_sparse(f), alpha, n == -1 ? int(f.size()) : n);
}
template <typename Mint>
FormalPowerSeries<Mint> fps_sqrt_sparse(const FormalPowerSeries<Mint>& f, int n = -1) {
  return fps_sqrt_sparse(fps_to_sparse(f), n == -1 ? int(f.size()) : n);
}
#endif


#include <optional>

template <typename Mint>
using BSGSMatrix = vector<vector<Mint>>;
template <typename Mint>
using BSGSPolynomialMatrix = vector<vector<FormalPowerSeries<Mint>>>;

namespace matrix_bsgs_detail {
template <typename Mint>
BSGSMatrix<Mint> identity(int r) {
  BSGSMatrix<Mint> a(r, vector<Mint>(r));
  for (int i = 0; i < r; ++i) a[i][i] = 1;
  return a;
}

template <typename Mint>
BSGSMatrix<Mint> multiply(const BSGSMatrix<Mint>& a, const BSGSMatrix<Mint>& b) {
  const int r = (int)a.size();
  BSGSMatrix<Mint> c(r, vector<Mint>(r));
  for (int i = 0; i < r; ++i)
    for (int k = 0; k < r; ++k) {
      if (a[i][k] == Mint(0)) continue;
      for (int j = 0; j < r; ++j) c[i][j] += a[i][k] * b[k][j];
    }
  return c;
}

template <typename Mint>
BSGSMatrix<Mint> power(BSGSMatrix<Mint> a, int64_t n) {
  auto out = identity<Mint>((int)a.size());
  while (n) {
    if (n & 1) out = multiply(a, out);
    n >>= 1;
    if (n) a = multiply(a, a);
  }
  return out;
}

template <typename Mint>
BSGSMatrix<Mint> evaluate(const BSGSPolynomialMatrix<Mint>& a, Mint x) {
  const int r = (int)a.size();
  BSGSMatrix<Mint> out(r, vector<Mint>(r));
  for (int i = 0; i < r; ++i)
    for (int j = 0; j < r; ++j) out[i][j] = a[i][j].eval(x);
  return out;
}

// n<=p。sampling_point_shift の入力点数だけを p 未満に保つ。
template <typename Mint>
BSGSMatrix<Mint> interval(const BSGSPolynomialMatrix<Mint>& a, int64_t n,
                          Mint start, int d) {
  const int r = (int)a.size();
  auto out = identity<Mint>(r);
  if (!n) return out;
  if (!d) return power(evaluate(a, start), n);
  int64_t b = 1;
  while ((__int128)d * b * b < n && (__int128)d * (2*b) + 1 < Mint::get_mod()) b *= 2;
  if (n <= 64 || b == 1) {
    for (int64_t i = 0; i < n; ++i, start += Mint(1))
      out = multiply(evaluate(a, start), out);
    return out;
  }

  // 各成分の F_s(0),...,F_s(ds) を、成分ごとの連続配列に格納。
  assert((int64_t)r*r <= numeric_limits<int>::max());
  vector<vector<Mint>> values(r*r);
  vector<Mint> xs(d+1);
  for (int i = 0; i <= d; ++i) xs[i] = start + Mint(b)*Mint(i);
  if (d <= 32) {
    for (int i = 0; i < r; ++i) for (int j = 0; j < r; ++j) {
      values[i*r+j].resize(d+1);
      for (int k = 0; k <= d; ++k) values[i*r+j][k] = a[i][j].eval(xs[k]);
    }
  } else {
    ProductTree<Mint> tree(xs);
    for (int i = 0; i < r; ++i) for (int j = 0; j < r; ++j)
      values[i*r+j] = tree.evaluate(a[i][j]);
  }
  const Mint inverse_b = Mint(b).inverse();
  for (int64_t s = 1; s < b; s *= 2) {
    const int old = (int)values[0].size(), count = 2*old-1;
    vector<vector<Mint>> left(r*r), right(r*r), next(r*r, vector<Mint>(count));
    for (int k = 0; k < r*r; ++k) {
      auto tail = sampling_point_shift(values[k], Mint(old), old-1);
      left[k] = values[k];
      left[k].insert(left[k].end(), tail.begin(), tail.end());
      right[k] = sampling_point_shift(values[k], Mint(s)*inverse_b, count);
    }
    for (int i = 0; i < r; ++i) for (int k = 0; k < r; ++k) for (int j = 0; j < r; ++j)
      for (int t = 0; t < count; ++t)
        next[i*r+j][t] += right[i*r+k][t] * left[k*r+j][t];
    values.swap(next);
  }
  const int blocks = int(n/b);
  if (blocks > (int)values[0].size()) {
    for (auto& v : values) {
      const int old = (int)v.size();
      auto tail = sampling_point_shift(v, Mint(old), blocks-old);
      v.insert(v.end(), tail.begin(), tail.end());
    }
  }
  BSGSMatrix<Mint> block(r, vector<Mint>(r));
  for (int t = 0; t < blocks; ++t) {
    for (int i = 0; i < r; ++i) for (int j = 0; j < r; ++j)
      block[i][j] = values[i*r+j][t];
    out = multiply(block, out);
  }
  start += Mint(int64_t(blocks)*b);
  for (int64_t i = int64_t(blocks)*b; i < n; ++i, start += Mint(1))
    out = multiply(evaluate(a, start), out);
  return out;
}
}  // namespace matrix_bsgs_detail

template <typename Mint>
BSGSMatrix<Mint> polynomial_matrix_product_bsgs(const BSGSPolynomialMatrix<Mint>& input,
                                               int64_t n, Mint start = Mint(0)) {
  using namespace matrix_bsgs_detail;
  assert(n >= 0 && input.size() <= size_t(numeric_limits<int>::max()));
  const int r = (int)input.size();
  for (const auto& row : input) assert(row.size() == input.size());
  if (!r || !n) return matrix_bsgs_detail::identity<Mint>(r);
  auto a = input;
  int d = 0;
  for (auto& row : a) for (auto& f : row) {
    f.shrink();
    if (!f.empty()) {
      assert(f.size() <= size_t(numeric_limits<int>::max()));
      d = max(d, (int)f.size()-1);
    }
  }
  if (!d) return power(evaluate(a, start), n);
  const int64_t p = Mint::get_mod();
  if (n <= p) return interval(a, n, start, d);
  auto cycle = interval(a, p, start, d);
  return multiply(interval(a, n%p, start, d), power(cycle, n/p));
}

template <typename Mint>
Mint polynomial_product_bsgs(const FormalPowerSeries<Mint>& f, int64_t n,
                             Mint start = Mint(0)) {
  return polynomial_matrix_product_bsgs(BSGSPolynomialMatrix<Mint>{{f}}, n, start)[0][0];
}

template <typename Mint>
optional<Mint> p_recursive_nth(const vector<FormalPowerSeries<Mint>>& p,
                                const vector<Mint>& initial, int64_t n) {
  assert(n >= 0 && p.size() >= 2 && initial.size() == p.size()-1);
  if (uint64_t(n) < initial.size()) return initial[size_t(n)];
  assert(initial.size() <= size_t(numeric_limits<int>::max()));
  const int r = (int)initial.size();
  const int64_t steps = n-r+1;
  Mint denominator = polynomial_product_bsgs(p[r], steps);
  if (denominator == Mint(0)) return nullopt;
  BSGSPolynomialMatrix<Mint> a(r, vector<FormalPowerSeries<Mint>>(r));
  for (int j = 0; j+1 < r; ++j) a[j][j+1] = p[r];
  for (int j = 0; j < r; ++j) a[r-1][j] = -p[j];
  auto product = polynomial_matrix_product_bsgs(a, steps);
  Mint answer = 0;
  for (int j = 0; j < r; ++j) answer += product[r-1][j]*initial[j];
  return answer / denominator;
}

template <typename Mint>
Mint fps_pow_coefficient_bsgs(const FormalPowerSeries<Mint>& f, int64_t k, int64_t n) {
  using FPS = FormalPowerSeries<Mint>;
  assert(k >= 0 && n >= 0 && uint64_t(n) < Mint::get_mod());
  if (!k) return Mint(n == 0);
  int valuation = 0;
  while (valuation < (int)f.size() && f[valuation] == Mint(0)) ++valuation;
  if (valuation == (int)f.size() || (valuation && k > n/valuation)) return Mint(0);
  n -= int64_t(valuation)*k;
  FPS g = (f >> valuation).pre(int(min<int64_t>(f.size()-valuation, n+1)));
  g.shrink();
  const int r = (int)g.size()-1;
  if (!r) return n == 0 ? g[0].pow(k) : Mint(0);
  auto initial = fps_pow_sparse(g, k, int(min<int64_t>(r, n+1)));
  if (n < r) return initial[int(n)];
  vector<FPS> p(r+1);
  for (int j = 0; j < r; ++j)
    p[j] = {g[r-j]*(Mint(r)-(Mint(k)+Mint(1))*Mint(r-j)), g[r-j]};
  p[r] = {g[0]*Mint(r), g[0]};
  auto answer = p_recursive_nth(p, static_cast<const vector<Mint>&>(initial), n);
  assert(answer.has_value());
  return *answer;
}
#endif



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



using mint = LazyMontgomeryModInt<998244353>;
using fps = FormalPowerSeries<mint>;
fps read_poly(int n) {
    fps f(n);
    for (auto& x : f) cin >> x;
    return f;
}
template <class V>
void print(const V& v) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) cout << ' ';
        cout << v[i];
    }
    cout << '\n';
}
struct ZM {  // 任意の法 (合成数を含む) の剰余環。逆元は持たない。
    static inline unsigned mod = 1;
    unsigned v = 0;
    ZM() {}
    ZM(long long x) {
        x %= (long long)mod;
        if (x < 0) x += mod;
        v = (unsigned)x;
    }
    ZM& operator+=(const ZM& o) {
        v += o.v;
        if (v >= mod) v -= mod;
        return *this;
    }
    ZM& operator-=(const ZM& o) {
        if (v < o.v) v += mod;
        v -= o.v;
        return *this;
    }
    ZM& operator*=(const ZM& o) {
        v = (unsigned)((unsigned long long)v * o.v % mod);
        return *this;
    }
    ZM operator+(const ZM& o) const { return ZM(*this) += o; }
    ZM operator-(const ZM& o) const { return ZM(*this) -= o; }
    ZM operator*(const ZM& o) const { return ZM(*this) *= o; }
    ZM operator-() const { return ZM() - *this; }
    bool operator==(const ZM& o) const { return v == o.v; }
    bool operator!=(const ZM& o) const { return v != o.v; }
    ZM inverse() const { abort(); }  // Q_0 = 1 なので呼ばれない
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    unsigned m;
    cin >> n >> m;
    if (m == 1) {
        print(vector<int>(n));
        return 0;
    }  // 零環では Q_0 も零多項式になる
    ZM::mod = m;
    auto d = p_recursive_table(n, vector<FormalPowerSeries<ZM>>{{1}, {1, -1}, {1, -1}},
                               vector<ZM>{1, 0});
    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << d[i].v;
    }
    cout << "\n";
}
