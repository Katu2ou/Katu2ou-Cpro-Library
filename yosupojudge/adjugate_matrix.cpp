/*
  <Adjugate Matrix>
    掃き出しで行基本変形の行列 E を作る．正則なら det(A)A^(−1)，階数が n−2 以下なら零行列．
    階数 n−1 では左右の核の基底の外積を取り，非零な余因子 1 個で定数倍を決める．時間 O(n³)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp (LazyMontgomeryModInt), matrix/matrix/matrix.cpp
    https://judge.yosupo.jp/problem/adjugate_matrix

    [関数の引数と返り値]
      main() → int  入力した正方行列の随伴行列を出力する．正常終了時は 0．
      GaussElimination(vector<vector<T>>& a, int pivot_end = -1, bool diagonalize = false) → pair<int, T>
        a を行基本変形し (階数, 符号付きピボット積) を返す．pivot_end は対象列の終端，diagonalize で上側も消去．
      inverse_matrix(const vector<vector<mint>>& a) → vector<vector<mint>>  正方行列 a の逆行列．特異なら空配列．
      adjugate(const Matrix<mint>& a) → Matrix<mint>  正方行列 a の余因子行列の転置（随伴行列）．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．
      read_matrix(int n, int m) → Matrix<mint>  標準入力から読み込んだ n 行 m 列の行列．

    Matrix
      Matrix()  既定の初期状態を作る．
      Matrix(int n, int m)  形状と初期値または二次元配列から作る．次数だけなら正方行列．
      Matrix(int n)  形状と初期値または二次元配列から作る．次数だけなら正方行列．
      H() → int  行数．
      W() → int  列数．
      size() → int  行数．
      operator[](int k) → const vector<T>&  指定行への参照．
      operator[](int k) → vector<T>&  指定行への参照．
      I(int n) → Matrix  n 次単位行列．
      inverse() → Matrix  逆行列．特異なら空の行列．
      determinant() → T  正方行列の行列式．
      operator+= / operator-= / operator*=(const Matrix& B) → Matrix&  左辺を更新してその参照を返す．
      operator^=(long long k) → Matrix&  左辺を更新してその参照を返す．
      operator+ / operator- / operator*(const Matrix& B) → Matrix  行列の演算結果．
      operator^(const long long k) → Matrix  行列の指定指数乗．
      operator== / operator!=(const Matrix& B) → bool  左右の値を比較した真偽値．
      operator<<(ostream& os, const Matrix& p) → ostream&  値を出力して出力ストリームを返す．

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
// ガウスの消去法
/*
    - 行列aに対して，aを階数標準形に直し，aのrankとdetを返す
*/
template <typename T>
std::pair<int, T> GaussElimination(vector<vector<T>> &a, int pivot_end = -1,
                                   bool diagonalize = false) {
    if (a.empty()) return {0, 1};
    int H = a.size(), W = a[0].size(), rank = 0;
    if (pivot_end == -1) pivot_end = W;
    T det = 1;
    for (int j = 0; j < pivot_end; j++) {
        int idx = -1;
        for (int i = rank; i < H; i++) {
            if (a[i][j] != T(0)) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            det = 0;
            continue;
        }
        if (rank != idx) det = -det, swap(a[rank], a[idx]);
        det *= a[rank][j];
        if (diagonalize && a[rank][j] != T(1)) {
            T coeff = T(1) / a[rank][j];
            for (int k = j; k < W; k++) a[rank][k] *= coeff;
        }
        int is = diagonalize ? 0 : rank + 1;
        for (int i = is; i < H; i++) {
            if (i == rank) continue;
            if (a[i][j] != T(0)) {
                T coeff = a[i][j] / a[rank][j];
                for (int k = j; k < W; k++) a[i][k] -= a[rank][k] * coeff;
            }
        }
        rank++;
    }
    return make_pair(rank, det);
}

template <typename mint>
vector<vector<mint>> inverse_matrix(const vector<vector<mint>> &a) {
    int N = a.size();
    assert(N > 0);
    assert(N == (int)a[0].size());

    vector<vector<mint>> m(N, vector<mint>(2 * N));
    for (int i = 0; i < N; i++) {
        copy(begin(a[i]), end(a[i]), begin(m[i]));
        m[i][N + i] = 1;
    }

    auto [rank, det] = GaussElimination(m, N, true);
    if (rank != N) return {};

    vector<vector<mint>> b(N);
    for (int i = 0; i < N; i++) {
        copy(begin(m[i]) + N, end(m[i]), back_inserter(b[i]));
    }
    return b;
}
// template型 matrix 構造体 (https://nyaannyaan.github.io/library/matrix/matrix.hpp)

template <class T>
struct Matrix {
    vector<vector<T>> A;

    Matrix() = default;
    Matrix(int n, int m) : A(n, vector<T>(m, T())) {}
    Matrix(int n) : A(n, vector<T>(n, T())) {};

    int H() const { return A.size(); }

    int W() const { return A[0].size(); }

    int size() const { return A.size(); }

    inline const vector<T> &operator[](int k) const { return A[k]; }

    inline vector<T> &operator[](int k) { return A[k]; }

    static Matrix I(int n) {
        Matrix mat(n);
        for (int i = 0; i < n; i++) mat[i][i] = 1;
        return (mat);
    }

    Matrix &operator+=(const Matrix &B) {
        int n = H(), m = W();
        assert(n == B.H() && m == B.W());
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) (*this)[i][j] += B[i][j];
        return (*this);
    }

    Matrix &operator-=(const Matrix &B) {
        int n = H(), m = W();
        assert(n == B.H() && m == B.W());
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) (*this)[i][j] -= B[i][j];
        return (*this);
    }

    Matrix &operator*=(const Matrix &B) {
        int n = H(), m = B.W(), p = W();
        assert(p == B.H());
        vector<vector<T>> C(n, vector<T>(m, T{}));
        for (int i = 0; i < n; i++)
            for (int k = 0; k < p; k++)
                for (int j = 0; j < m; j++) C[i][j] += (*this)[i][k] * B[k][j];
        A.swap(C);
        return (*this);
    }

    Matrix &operator^=(long long k) {
        Matrix B = Matrix::I(H());
        while (k > 0) {
            if (k & 1) B *= *this;
            *this *= *this;
            k >>= 1LL;
        }
        A.swap(B.A);
        return (*this);
    }

    Matrix operator+(const Matrix &B) const { return (Matrix(*this) += B); }

    Matrix operator-(const Matrix &B) const { return (Matrix(*this) -= B); }

    Matrix operator*(const Matrix &B) const { return (Matrix(*this) *= B); }

    Matrix operator^(const long long k) const { return (Matrix(*this) ^= k); }

    bool operator==(const Matrix &B) const {
        assert(H() == B.H() && W() == B.W());
        for (int i = 0; i < H(); i++)
            for (int j = 0; j < W(); j++)
                if (A[i][j] != B[i][j]) return false;
        return true;
    }

    bool operator!=(const Matrix &B) const {
        assert(H() == B.H() && W() == B.W());
        for (int i = 0; i < H(); i++)
            for (int j = 0; j < W(); j++)
                if (A[i][j] != B[i][j]) return true;
        return false;
    }

    Matrix inverse() const {
        assert(H() == W());
        Matrix B(H());
        B.A = inverse_matrix(A);
        return B;
    }

    friend ostream &operator<<(ostream &os, const Matrix &p) {
        int n = p.H(), m = p.W();
        for (int i = 0; i < n; i++) {
            os << (i ? "   " : "") << "[";
            for (int j = 0; j < m; j++) {
                os << p[i][j] << (j + 1 == m ? "]\n" : ",");
            }
        }
        return (os);
    }

    T determinant() const {
        Matrix B(*this);
        assert(H() == W());
        T ret = 1;
        for (int i = 0; i < H(); i++) {
            int idx = -1;
            for (int j = i; j < W(); j++) {
                if (B[j][i] != 0) {
                    idx = j;
                    break;
                }
            }
            if (idx == -1) return 0;
            if (i != idx) {
                ret *= T(-1);
                swap(B[i], B[idx]);
            }
            ret *= B[i][i];
            T inv = T(1) / B[i][i];
            for (int j = 0; j < W(); j++) {
                B[i][j] *= inv;
            }
            for (int j = i + 1; j < H(); j++) {
                T a = B[j][i];
                if (a == 0) continue;
                for (int k = i; k < W(); k++) {
                    B[j][k] -= B[i][k] * a;
                }
            }
        }
        return ret;
    }
};

Matrix<mint> read_matrix(int n, int m) {
    Matrix<mint> a(n, m);
    for (auto& row : a.A)
        for (auto& x : row) cin >> x;
    return a;
}
Matrix<mint> adjugate(const Matrix<mint>& a) {
    int n = a.H();
    Matrix<mint> ans(n);
    if (n == 1) {
        ans[0][0] = 1;
        return ans;
    }
    auto b = a.A;
    for (int i = 0; i < n; i++) {
        b[i].resize(2 * n);
        b[i][n + i] = 1;
    }
    auto [rank, det] = GaussElimination(b, n, true);
    if (rank == n) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) ans[i][j] = det * b[i][j + n];
        return ans;
    }
    if (rank < n - 1) return ans;
    int c = 0;
    while (c < n - 1 && b[c][c] != 0) c++;
    int r = 0;
    while (b[n - 1][n + r] == 0) r++;
    Matrix<mint> minor(n - 1);
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1; j++) minor[i][j] = a[i + (i >= r)][j + (j >= c)];
    auto scale = minor.determinant() / b[n - 1][n + r];
    if ((r + c) % 2) scale = -scale;
    for (int i = 0; i < n; i++) {
        mint x = i == c ? mint(1) : -b[i - (i > c)][c];
        for (int j = 0; j < n; j++) ans[i][j] = x * scale * b[n - 1][n + j];
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    auto a = read_matrix(n, n);
    auto adj = adjugate(a);
    for (auto& row : adj.A) print_vec(row);
}
