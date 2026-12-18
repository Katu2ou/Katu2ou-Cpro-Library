/*
  <連立一次方程式の一般解 | LinearEquation>
    拡大係数行列を掃き出し，Ax = b の特殊解と Ax = 0 の解空間の基底を求める．

    [使い方]
      auto res = LinearEquation(A, b); に H×W の vector<vector<T>> と長さ H の vector<T> を渡す．
      引数は値渡し．元の A，b は変化しない．H >= 1 とし，すべての行を同じ長さにする．
      res.empty() なら解なし．解があれば res[0] は自由変数をすべて 0 にした長さ W の特殊解．
      res[1] 以降は自由変数の列番号順に並ぶ W-rank(A) 本の基底ベクトル．
      すべての解は res[0] + c1*res[1] + ... と表せる．res.size() == 1 なら一意解．
      このファイル内の GaussElimination は assert でスコープ外の b を参照している．
      利用時は b の長さを呼び出し側で確認し，gauss_elimination.cpp の GaussElimination を代わりに使う．

    [使用例]
      // 上記の GaussElimination を用いた場合
      using mint = atcoder::modint998244353;
      auto res = LinearEquation<mint>({{1, 1}}, {3});
      // x+y=3 の解は (3,0) + t*(-1,1)．res は {{3,0},{-1,1}}（mod 998244353）

    [計算量・制約]
      時間 O(HW min(H,W) + H + W²)，出力を含む空間 O(H(W+1) + W²)．
      T は非零要素で正確に割れる型を使う．2 元体なら atcoder::static_modint<2> でもよい．
*/

template <typename T>
std::pair<int, T> GaussElimination(vector<vector<T>> &a, int pivot_end = -1,
                                   bool diagonalize = false) {
  if (a.empty()) return {0, 1};
  int H = a.size(), W = a[0].size(), rank = 0;
  assert((int)b.size() == H);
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

template <typename T>
vector<vector<T>> LinearEquation(vector<vector<T>> a, vector<T> b) {
  int H = a.size(), W = a[0].size();
  for (int i = 0; i < H; i++) a[i].push_back(b[i]);
  auto p = GaussElimination(a, W, true);
  int rank = p.first;
  for (int i = rank; i < H; ++i) {
    if (a[i][W] != 0) return vector<vector<T>>{};
  }
  vector<vector<T>> res(1, vector<T>(W));
  vector<int> pivot(W, -1);
  for (int i = 0, j = 0; i < rank; ++i) {
    while (a[i][j] == 0) ++j;
    res[0][j] = a[i][W], pivot[j] = i;
  }
  for (int j = 0; j < W; ++j) {
    if (pivot[j] == -1) {
      vector<T> x(W);
      x[j] = 1;
      for (int k = 0; k < j; ++k) {
        if (pivot[k] != -1) x[k] = -a[pivot[k]][j];
      }
      res.push_back(x);
    }
  }
  return res;
}