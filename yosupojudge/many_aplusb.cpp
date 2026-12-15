/*
  <Many A + B>
    整数の組を読みながら和を出力する．全体で O(T) 時間，追加領域は O(1)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/many_aplusb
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
    int t;
    cin >> t;
    while (t--) {
        ll a, b;
        cin >> a >> b;
        cout << add(a, b) << '\n';
    }
}
