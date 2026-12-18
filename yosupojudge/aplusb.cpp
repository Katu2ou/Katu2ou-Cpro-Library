/*
  <A + B>
    整数 a, b を受け取り和を返す．1 回につき O(1) 時間，O(1) 領域．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/aplusb

    [関数の引数と返り値]
      main() → int  整数 a,b の和を出力する．正常終了時は 0．
      add(ll a, ll b) → ll  2 整数 a,b の和．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll add(ll a, ll b) {
    return a + b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, b;
    cin >> a >> b;
    cout << add(a, b) << '\n';
}
