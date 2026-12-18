/*
  <行列の演算・累乗・逆行列 | Matrix<T>>
    要素型 T の行列を二次元配列で管理する．行列積の繰り返しによる線形漸化式の高速化や，
    ガウスの消去法による行列式・逆行列の計算に使う．

    [使い方]
      Matrix<T> a(h,w); は h 行 w 列の零行列．a(n) は n 次正方行列．Matrix<T>::I(n) は単位行列．
      a[i][j] は 0-indexed の (i,j) 成分．a.H() と a.size() は行数，a.W() は列数（行数が正のとき）．
      a + b，a - b，a == b，a != b は同じ形の行列に使う．a * b では a.W() == b.H() が必要．
      正方行列 a に対し a ^ k は非負整数 k 乗．k = 0 では単位行列を返す．
      a.determinant() は行列式を T で返す．a.inverse() は逆行列を返し，存在しなければ行数が 0 になる．
        inverse_matrix(a.A) でも同じ結果を vector<vector<T>> で取得できる．
        a.inverse() から後方の関数定義を参照できない型では，Matrix の前に次の宣言を置く．
        template<class T> vector<vector<T>> inverse_matrix(const vector<vector<T>>&);
      GaussElimination(a.A, end, diag) は先頭 end 列を対象に行基本変形し，{階数, 行列式} を返す．
        end の省略時は全列．行列式は対象が正方のときに使う．diag=true ならピボットの上側も消去する．

    [使用例]
      Matrix<long long> a(2);
      a[0] = {1, 1};
      a[1] = {1, 0};
      auto b = a ^ 5;  // b[0][1] == 5（フィボナッチ数）

    [計算量・制約]
      h×p と p×w の積は O(hpw)．n 次正方行列の累乗は O(n³ log(k+2))，行列式と逆行列は O(n³)．
      消去法には非零要素で正確に割れる型（素数 mod の modint など）が必要．
      同名の GaussElimination を含む他のファイルと併用するときは定義を 1 つにする．

    [参照]
      https://nyaannyaan.github.io/library/matrix/matrix.hpp
*/

template <class T>
struct Matrix {
  vector<vector<T>> A;

  Matrix() = default;
  Matrix(int n, int m) : A(n, vector<T>(m, T())) {}
  Matrix(int n) : A(n, vector<T>(n, T())){};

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
    vector<vector<T> > C(n, vector<T>(m, T{}));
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
//ガウスの消去法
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
    vector<vector<mint>> inverse_matrix(const vector<vector<mint>>& a) {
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
