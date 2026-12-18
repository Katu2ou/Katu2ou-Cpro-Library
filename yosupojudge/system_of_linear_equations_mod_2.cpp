/*
  <System of Linear Equations (Mod 2)>
    二元体上の Ax=b を拡大行列で解く．F2_Matrix::sweep(m) は右辺列をピボットに使わない．
    解が存在すれば自由変数をすべて 0 にした特殊解と，自由変数ごとの核の基底を返す．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  matrix/matrix-f2/f2-matrix.cpp
    https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2

    [関数の引数と返り値]
      main() → int  F₂ 上の一次方程式系の特殊解と核の基底を出力する．解なしは −1．正常終了時は 0．
      read_matrix(int n, int m) → Binary<W>  標準入力から読み込んだ n 行 m 列の行列．
      print_bits(const bitset<W>& x, int n) → void  ビット列 x の先頭 n 成分を順に出力する．

    F2_Matrix
      F2_Matrix(int h = H_MAX, int w = W_MAX)  指定した行数と列数の零行列を用意する．
      operator[](int i) → bitset<W_MAX>&  指定行のビット列への参照．
      operator[](int i) → const bitset<W_MAX>&  指定行のビット列への参照．
      I(int n) → Mat  n 次単位行列．
      and_or_product(const Mat& A, const Mat& B) → Mat  積に AND，和に OR を使った A と B のブール行列積．
      sweep(int wr = -1) → int  先頭 wr 列をピボット候補として行列を掃き出した階数．
      operator*=(const Mat& B) → Mat&  左辺を更新してその参照を返す．
      operator*(const Mat& B) → Mat  右から引数の行列を掛けた行列積．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


//https://nyaannyaan.github.io/library/matrix/f2-matrix.hpp

/*
  F2_Matrix<4,5> A;
  A[0]=17;
  A[1]=13;
  A[2]=5;
  A[3]=12;

  -> {A={1,0,0,0,1},{1,0,1,1,0},{1,0,1,0,0},{0,0,1,1,0}}
  2進表記として逆向きに値が設定されるので注意！ <-嘘では

  int u = A[2].to_ullong();

  -> u = 5 (また逆向きにして返ってくる)

*/




template <size_t H_MAX, size_t W_MAX>
struct F2_Matrix {
  using Mat = F2_Matrix;

  int H, W;
  vector<bitset<W_MAX>> A;
  F2_Matrix(int h = H_MAX, int w = W_MAX) : H(h), W(w), A(h) {
    assert(0 <= h and h <= (int)H_MAX);
    assert(0 <= w and w <= (int)W_MAX);

  }
  inline bitset<W_MAX> &operator[](int i) { return A[i]; }
  inline const bitset<W_MAX> &operator[](int i) const { return A[i]; }

  static Mat I(int n) {
    Mat a(n, n);
    for (int i = 0; i < n; i++) a[i][i] = true;
    return a;
  }

  // (AND, XOR) 半環
  // (AND, OR) 半環には operator/ を割り当てた
  Mat &operator*=(const Mat &B) {
    Mat C(H, B.W);
    for (int i = 0; i < H; i++) {
      for (int j = 0; j < W; j++) {
        if (A[i][j]) C[i] ^= B[j];
      }
    }
    swap(A, C.A); W=B.W;
    return *this;
  }
  Mat operator*(const Mat &B) const { return Mat(*this) *= B; }

  // (AND, OR) 半環
  friend Mat and_or_product(const Mat &A, const Mat &B) {
    Mat C(A.H, B.W);
    for (int i = 0; i < A.H; i++) {
      for (int j = 0; j < A.W; j++) {
        if (A[i][j]) C[i] |= B[j];
      }
    }
    return C;
  }

  // [0, wr) の範囲で列を掃き出し, rank を返す(0列目からwr-1列目までの列ベクトルから生成される空間の次元)
  int sweep(int wr = -1) {
    if (wr == -1) wr = W;
    int t = 0;
    for (int u = 0; u < wr; u++) {
      int piv = -1;
      for (int i = t; i < H; i++) {
        if (A[i][u]) {
          piv = i;
          break;
        }
      }
      if (piv == -1) continue;
      if (piv != t) swap(A[piv], A[t]);
      for (int i = 0; i < H; i++) {
        if (i != t && A[i][u]) A[i] ^= A[t];
      }
      t++;
    }
    return t;
  }

};


template <int W>
using Binary = F2_Matrix<4096, W>;
template <int W>
Binary<W> read_matrix(int n, int m) {
    Binary<W> a(n, m);
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) a[i][j] = s[j] == '1';
    }
    return a;
}
template <size_t W>
void print_bits(const bitset<W>& x, int n) {
    for (int i = 0; i < n; i++) cout << x[i];
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    auto a = read_matrix<4097>(n, m);
    string b;
    cin >> b;
    for (int i = 0; i < n; i++) a[i][m] = b[i] == '1';
    int rank = a.sweep(m);
    for (int i = rank; i < n; i++)
        if (a[i][m]) {
            cout << "-1\n";
            return 0;
        }
    vector<int> piv(m, -1);
    bitset<4096> x;
    for (int i = 0; i < rank; i++) {
        int j = a[i]._Find_first();
        piv[j] = i;
        x[j] = a[i][m];
    }
    cout << m - rank << '\n';
    print_bits(x, m);
    for (int j = 0; j < m; j++)
        if (piv[j] < 0) {
            x.reset();
            x[j] = true;
            for (int k = 0; k < m; k++)
                if (piv[k] >= 0) x[k] = a[piv[k]][j];
            print_bits(x, m);
        }
}
