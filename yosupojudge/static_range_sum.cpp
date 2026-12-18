/*
  <Static Range Sum>
    先頭 i 項の和を s[i] とし，半開区間 [l,r) の総和を s[r]−s[l] で返す．
    構築 O(N)，クエリ O(1)．累積和を 64 bit 整数で保持する．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/static_range_sum

    [関数の引数と返り値]
      main() → int  各質問 [l,r) に対し累積和の差 sum[r]−sum[l]を出力する．正常終了時は 0．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<ll> sum(n + 1);
    for (int i = 0; i < n; ++i) {
        cin >> sum[i + 1];
        sum[i + 1] += sum[i];
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << sum[r] - sum[l] << '\n';
    }
}
