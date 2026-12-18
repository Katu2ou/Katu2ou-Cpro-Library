/*
  <Associative Array>
    map で 64 bit 整数のキーから値への対応を管理する．未登録の値は 0．
    代入・参照は 1 回 O(log Q)，領域 O(Q)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/associative_array

    [関数の引数と返り値]
      main() → int  0 k v で値を代入し，1 k ごとにキー k の値（未登録は 0）を出力する．正常終了時は 0．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    map<ll, ll> a;
    while (q--) {
        int op;
        ll k;
        cin >> op >> k;
        if (op == 0)
            cin >> a[k];
        else
            cout << a[k] << '\n';
    }
}
