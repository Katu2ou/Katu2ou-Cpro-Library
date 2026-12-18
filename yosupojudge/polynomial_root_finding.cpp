/*
  <Polynomial Root Finding (Mod 998244353)>
    素体上の非零多項式 f の相異なる根を列挙する．入力は次数の昇順の係数列．
    polynomial_roots(f) は gcd(f,x^p−x) で重複を除き，乱択した平行移動後の平方剰余性で分割する．
    冪乗剰余の計算では，法多項式を反転した級数の逆元を使い回す．

    [利用方法]
    係数は定数項から昇順に並べる．型や関数の詳細は各実装の先頭を参照．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp, fps-polynomial/polynomial-gcd.cpp
    https://judge.yosupo.jp/problem/polynomial_root_finding

    [関数の引数と返り値]
      main() → int  相異なる根の個数と根の列を出力する．正常終了時は 0．
      half_gcd(FormalPowerSeries<mint> a, FormalPowerSeries<mint> b) → PolynomialGCDMatrix<mint>
        a,b に互除法を途中まで施す変換行列．
      polynomial_extgcd(FormalPowerSeries<mint> a, FormalPowerSeries<mint> b) → tuple<FormalPowerSeries<mint>, FormalPowerSeries<mint>, FormalPowerSeries<mint>>
        g=sa+tb を満たす (モニックな最大公約多項式 g, s, t)．
      polynomial_gcd(const FormalPowerSeries<mint>& a, const FormalPowerSeries<mint>& b) → FormalPowerSeries<mint>
        a,b の最大公約多項式をモニックに正規化したもの．
      polynomial_mod_inverse(const FormalPowerSeries<mint>& a, FormalPowerSeries<mint> modulus) → pair<bool, FormalPowerSeries<mint>>
        第 2 引数を法とした (逆元の有無, a の逆元)．存在しなければ (false, 空列)．
      PolyGCD(const FormalPowerSeries<mint>& a, const FormalPowerSeries<mint>& b) → FormalPowerSeries<mint>
        a,b の最大公約多項式をモニックに正規化したもの．
      PolyInv(const FormalPowerSeries<mint>& a, const FormalPowerSeries<mint>& b) → pair<bool, FormalPowerSeries<mint>>
        第 2 引数を法とした (逆元の有無, a の逆元)．存在しなければ (false, 空列)．
      polynomial_powmod(fps a, int k, const fps& f) → fps  a^k を f で割った余り．
      polynomial_roots(fps f) → vector<mint>  有限体上で非零多項式 f の相異なる根を並べた列．
      read_poly(int n) → fps  標準入力から n 個の係数を低次順に読む．
      print_vec(const T& a) → void  列の要素を空白区切りで出力する．
      reduce(fps b)（polynomial_powmod 内） → auto  多項式 b の f による剰余．
      split(auto&& self, const fps& b)（polynomial_roots 内） → void
        因子を再帰的に分割し一次因子の根を解の列へ追加する．

    fps_detail
      convolution(const vector<Mint>& a, const vector<Mint>& b) → vector<Mint>  係数列 a と b の畳み込み．
      convolution(const vector<LazyMontgomeryModInt<Mod>>& a, const vector<LazyMontgomeryModInt<Mod>>& b) → vector<LazyMontgomeryModInt<Mod>>
        係数列 a と b の畳み込み．

    PolynomialGCDMatrix
      PolynomialGCDMatrix()  既定の初期状態を作る．
      apply(const FPS& a, const FPS& b) → pair<FPS, FPS>  多項式の列ベクトル (a,b) に変換行列を掛けた組．
      euclidean_step(const FPS& q) → void  商 q による互除法 1 回分の変換を合成する．
      operator*(const PolynomialGCDMatrix& rhs) → PolynomialGCDMatrix  右から引数の行列を掛けた行列積．

    polynomial_gcd_detail
      step(FormalPowerSeries<mint>& a, FormalPowerSeries<mint>& b, PolynomialGCDMatrix<mint>& matrix) → void
        a,b に互除法を 1 回施して matrix も更新する．
      reduce_half(FormalPowerSeries<mint> a, FormalPowerSeries<mint> b) → PolynomialGCDMatrix<mint>
        次数をおよそ半分まで下げる互除法の変換行列．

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
<half-GCD / 多項式 gcd・拡張 gcd・mod 逆元>
  [使い方]

    fps d = polynomial_gcd(a, b); // 非零なら最高次係数 1 の gcd
    auto [g, s, t] = polynomial_extgcd(a, b); // s*a + t*b == g
    auto [ok, h] = polynomial_mod_inverse(a, b); // a*h % b == 1
    auto matrix = half_gcd(a, b);
    auto [c, d2] = matrix.apply(a, b);
    // size(a)>=size(b) が前提。size(d2)<=floor(size(a)/2) まで互除法を進める。

  [各関数の入力と返り値]
    polynomial_gcd(a,b)
      入力: 2 つの多項式 a,b の係数列（fps）。零多項式も渡せる。
      返り値: 最大公約多項式の係数列（fps）。非零なら最高次係数を 1 に正規化。
        a=b=0 のときは空列を返す。
    polynomial_extgcd(a,b)
      入力: 2 つの多項式 a,b の係数列（fps）。
      返り値: tuple<fps,fps,fps>{g,s,t}。
        g は最高次係数を 1 にした gcd、s,t は s*a+t*b=g を満たす係数列。
        a=b=0 のときは g,s,t のすべてが空列。
    polynomial_mod_inverse(a,b)
      入力: 逆元を求める多項式 a と、法とする非零多項式 b。
      返り値: pair<bool,fps>{ok,h}。
        逆元があれば ok=true、h は a*h=1 mod b かつ deg(h)<deg(b) の係数列。
        逆元がなければ {false,{}} を返す。
        b が非零の定数多項式なら剰余環は零環なので {true,{}} を返す。
    PolyGCD(a,b), PolyInv(a,b)
      入力・返り値: それぞれ polynomial_gcd, polynomial_mod_inverse と同じ。
    half_gcd(a,b)
      入力: 多項式 a,b の係数列。末尾の 0 を除いた後で a.size()>=b.size() が必要。
      返り値: PolynomialGCDMatrix<mint> 型の 2 行 2 列の多項式行列 M。
        (c,d)^T=M*(a,b)^T としたとき、gcd を保ったまま互除法を途中まで進め、
        d.size()<=floor(a.size()/2) を満たすようにする。行列の成分は M.entry[i][j]。
    PolynomialGCDMatrix<mint>()
      入力: なし。結果: 2 行 2 列の単位行列を作る。
    M.apply(a,b)
      入力: 行列 M を作用させる 2 つの多項式 a,b。
      返り値: pair<fps,fps>{M00*a+M01*b, M10*a+M11*b}。末尾の 0 は除去する。
    M * R
      入力: 同じ係数型の多項式行列 R。返り値: 行列積 M*R。
    M.euclidean_step(q)
      入力: 互除法の 1 ステップで使う商の多項式 q。
      結果: M を [[0,1],[1,-q]]*M に更新する。返り値なし。

  [仕様 / 前提]
    係数は体（素数 mod）。多項式末尾の 0 は自動で除去する。
    零多項式は空列で返す。gcd(0,0)=0、そのとき extgcd は {0,0,0}。
    mod 逆元では b!=0。定数の法にも対応。存在しない場合は {false,{}} を返す。
    逆元が存在する場合、deg(h)<deg(b)。
    PolyGCD(a,b), PolyInv(a,b) は互換用の別名。

  [計算量]
    N=max(a.size(),b.size()) として O(N log^2 N) 時間、O(N log N) 空間。
    高次半分から互除法の変換行列を求め、元の多項式に適用する half-GCD。
    小さい部分問題のみ通常の互除法を使う。

  [参考]
    https://nyaannyaan.github.io/library/fps/polynomial-gcd.hpp.html
    https://scrapbox.io/37zigen-43465887/half-GCD
*/
#ifndef POLYNOMIAL_GCD_CPP
#define POLYNOMIAL_GCD_CPP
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


#include <tuple>
#include <utility>

template <typename mint>
struct PolynomialGCDMatrix {
  using FPS = FormalPowerSeries<mint>;
  FPS entry[2][2];

  PolynomialGCDMatrix() {
    entry[0][0] = entry[1][1] = FPS{mint(1)};
  }

  pair<FPS, FPS> apply(const FPS& a, const FPS& b) const {
    FPS c = entry[0][0] * a + entry[0][1] * b;
    FPS d = entry[1][0] * a + entry[1][1] * b;
    c.shrink();
    d.shrink();
    return {std::move(c), std::move(d)};
  }

  PolynomialGCDMatrix operator*(const PolynomialGCDMatrix& rhs) const {
    PolynomialGCDMatrix product;
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
        product.entry[i][j].clear();
        for (int k = 0; k < 2; ++k)
          product.entry[i][j] += entry[i][k] * rhs.entry[k][j];
        product.entry[i][j].shrink();
      }
    }
    return product;
  }

  // 左から [[0,1],[1,-q]] を掛ける。
  void euclidean_step(const FPS& q) {
    for (int j = 0; j < 2; ++j) {
      entry[0][j] -= q * entry[1][j];
      entry[0][j].shrink();
      swap(entry[0][j], entry[1][j]);
    }
  }
};

namespace polynomial_gcd_detail {
template <typename mint>
void step(FormalPowerSeries<mint>& a, FormalPowerSeries<mint>& b,
          PolynomialGCDMatrix<mint>& matrix) {
  auto q = a / b;
  auto remainder = a - q * b;
  remainder.shrink();
  matrix.euclidean_step(q);
  a = std::move(b);
  b = std::move(remainder);
}

template <typename mint>
PolynomialGCDMatrix<mint> reduce_half(FormalPowerSeries<mint> a,
                                       FormalPowerSeries<mint> b) {
  const int target = (int)a.size() / 2;
  PolynomialGCDMatrix<mint> matrix;
  if ((int)b.size() <= target) return matrix;
  if (a.size() <= 32) {
    while ((int)b.size() > target) step(a, b, matrix);
    return matrix;
  }

  matrix = reduce_half(a >> target, b >> target);
  tie(a, b) = matrix.apply(a, b);
  if ((int)b.size() <= target) return matrix;
  step(a, b, matrix);
  if ((int)b.size() <= target) return matrix;

  // 既に減った次数に合わせ、残る半分の問題も高次項のみで解く。
  const int shift = 2 * target - ((int)a.size() - 1);
  assert(shift >= 0);
  return reduce_half(a >> shift, b >> shift) * matrix;
}
}  // namespace polynomial_gcd_detail

template <typename mint>
PolynomialGCDMatrix<mint> half_gcd(FormalPowerSeries<mint> a,
                                  FormalPowerSeries<mint> b) {
  a.shrink();
  b.shrink();
  assert(a.size() >= b.size());
  return polynomial_gcd_detail::reduce_half(std::move(a), std::move(b));
}

template <typename mint>
tuple<FormalPowerSeries<mint>, FormalPowerSeries<mint>, FormalPowerSeries<mint>>
polynomial_extgcd(FormalPowerSeries<mint> a, FormalPowerSeries<mint> b) {
  using FPS = FormalPowerSeries<mint>;
  a.shrink();
  b.shrink();
  if (a.empty() && b.empty()) return {FPS{}, FPS{}, FPS{}};
  PolynomialGCDMatrix<mint> total;
  if (a.size() < b.size()) {
    swap(a, b);
    for (int j = 0; j < 2; ++j) swap(total.entry[0][j], total.entry[1][j]);
  }
  while (!b.empty()) {
    auto block = polynomial_gcd_detail::reduce_half(a, b);
    tie(a, b) = block.apply(a, b);
    if (!b.empty()) polynomial_gcd_detail::step(a, b, block);
    total = block * total;
  }
  const mint scale = a.back().inverse();
  a *= scale;
  total.entry[0][0] *= scale;
  total.entry[0][1] *= scale;
  return {std::move(a), std::move(total.entry[0][0]), std::move(total.entry[0][1])};
}

template <typename mint>
FormalPowerSeries<mint> polynomial_gcd(const FormalPowerSeries<mint>& a,
                                      const FormalPowerSeries<mint>& b) {
  return get<0>(polynomial_extgcd(a, b));
}

template <typename mint>
pair<bool, FormalPowerSeries<mint>> polynomial_mod_inverse(
    const FormalPowerSeries<mint>& a, FormalPowerSeries<mint> modulus) {
  modulus.shrink();
  assert(!modulus.empty());
  if (modulus.size() == 1) return {true, {}};
  auto [g, s, t] = polynomial_extgcd(a, modulus);
  if (g.size() != 1) return {false, {}};
  return {true, s % modulus};
}

template <typename mint>
FormalPowerSeries<mint> PolyGCD(const FormalPowerSeries<mint>& a,
                               const FormalPowerSeries<mint>& b) {
  return polynomial_gcd(a, b);
}

template <typename mint>
pair<bool, FormalPowerSeries<mint>> PolyInv(const FormalPowerSeries<mint>& a,
                                          const FormalPowerSeries<mint>& b) {
  return polynomial_mod_inverse(a, b);
}
#endif



using mint = LazyMontgomeryModInt<998244353>;
using fps = FormalPowerSeries<mint>;
fps read_poly(int n) {
    fps a(n);
    for (auto& x : a) cin >> x;
    return a;
}
template <class T>
void print_vec(const T& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

#include <random>
#include <chrono>
fps polynomial_powmod(fps a, int k, const fps& f) {
    int d = (int)f.size() - 1;
    fps inv = f.rev().inv(d);
    auto reduce = [&](fps b) {
        int t = (int)b.size() - d;
        if (t <= 0) return b;
        fps q = (b.rev().pre(t) * inv.pre(t)).pre(t).rev();
        b -= q * f;
        b.resize(d);
        b.shrink();
        return b;
    };
    fps r{1};
    while (k) {
        if (k & 1) r = reduce(r * a);
        k >>= 1;
        if (k) a = reduce(a * a);
    }
    return r;
}
vector<mint> polynomial_roots(fps f) {
    f.shrink();
    assert(!f.empty());
    if (f.size() == 1) return {};
    if (f.size() == 2) return {-f[0] / f[1]};
    constexpr int p = mint::get_mod();
    fps x{0, 1};
    fps g = polynomial_gcd(f, polynomial_powmod(x, p, f) - x);
    vector<mint> ans;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    auto split = [&](auto&& self, const fps& b) -> void {
        if (b.size() <= 1) return;
        if (b.size() == 2) {
            ans.push_back(-b[0] / b[1]);
            return;
        }
        while (true) {
            auto t = polynomial_powmod(fps{mint(rng() % p), 1}, (p - 1) / 2, b);
            auto h = polynomial_gcd(b, t - mint(1));
            if (h.size() == 1 || h.size() == b.size()) continue;
            self(self, h);
            self(self, b / h);
            return;
        }
    };
    split(split, g);
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    auto a = polynomial_roots(read_poly(n + 1));
    cout << a.size() << '\n';
    print_vec(a);
}
