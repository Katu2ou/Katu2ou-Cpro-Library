/*
  <Determinant of Matrix (Arbitrary Mod)>
    法 m が合成数でも行列式を返す．Euclid の互除法に沿った行の減算と交換を使い，逆元を避ける．
    非負剰余に直してから乗算する．m ≤ 10^9 で O(N³ log m) 時間．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod

    [関数の引数と返り値]
      main() → int  指定した法での行列式を出力する．正常終了時は 0．
      det_mod(vector<vector<ll>> a, ll mod) → ll  行列 a の行列式を mod で割った余り．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


ll det_mod(vector<vector<ll>> a, ll mod) {
    int n = a.size();
    ll ans = 1 % mod;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++)
            while (a[j][i]) {
                ll q = a[i][i] / a[j][i];
                for (int k = i; k < n; k++) a[i][k] = (a[i][k] - q * a[j][k] % mod + mod) % mod;
                swap(a[i], a[j]);
                ans = -ans;
            }
        ans = ans * a[i][i] % mod;
        if (!ans) return 0;
    }
    return (ans + mod) % mod;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll m;
    cin >> n >> m;
    vector<vector<ll>> a(n, vector<ll>(n));
    for (auto& row : a)
        for (auto& x : row) cin >> x;
    cout << det_mod(a, m) << '\n';
}
