/*
  <Rank of Matrix (Mod 2)>
    F2_Matrix の行 XOR を動的な 64 bit ブロック列に拡張した二元体上の階数計算．
    短い辺を行にして，総要素数だけが制限された細長い行列も扱う．空行列は階数 0．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  matrix/matrix-f2/f2-matrix.cpp
    https://judge.yosupo.jp/problem/matrix_rank_mod_2

    [関数の引数と返り値]
      main() → int  F₂ 上の入力行列の階数を出力する．正常終了時は 0．

    PackedMatrix
      PackedMatrix(int n, int m)  指定した行数と列数の零行列を用意する．
      set(int i, int j) → void  i 行 j 列のビットを立てる．
      sweep() → int  F₂ 上で行列を掃き出して得る階数．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


struct PackedMatrix {
    int h, w;
    vector<vector<uint64_t>> rows;
    PackedMatrix(int n, int m) : h(n), w((m + 63) / 64), rows(h, vector<uint64_t>(w)) {}
    void set(int i, int j) { rows[i][j / 64] |= uint64_t(1) << (j % 64); }
    int sweep() {
        int rank = 0;
        for (int b = 0; b < w && rank < h; b++) {
            uint64_t mask = 0;
            for (int i = rank; i < h; i++) mask |= rows[i][b];
            while (mask && rank < h) {
                uint64_t bit = mask & -mask;
                mask ^= bit;
                int p = rank;
                while (p < h && !(rows[p][b] & bit)) p++;
                if (p == h) continue;
                swap(rows[rank], rows[p]);
                for (int i = rank + 1; i < h; i++)
                    if (rows[i][b] & bit)
                        for (int j = b; j < w; j++) rows[i][j] ^= rows[rank][j];
                rank++;
            }
        }
        return rank;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    if (!n || !m) {
        cout << 0 << '\n';
        return 0;
    }
    PackedMatrix a(min(n, m), max(n, m));
    for (int i = 0; i < n; i++) {
        string row;
        cin >> row;
        for (int j = 0; j < m; j++)
            if (row[j] == '1') {
                if (n > m)
                    a.set(j, i);
                else
                    a.set(i, j);
            }
    }
    cout << a.sweep() << '\n';
}
