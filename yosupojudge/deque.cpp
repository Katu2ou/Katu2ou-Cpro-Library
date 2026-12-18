/*
  <Deque>
    整数列の両端での追加・削除と 0 始まりの添字アクセスを行う．
    std::deque を使い，各操作は O(1)．削除と参照には有効な要素が必要．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/deque

    [関数の引数と返り値]
      main() → int  両端の追加・削除を処理し，操作 4 x ごとに 0 始まり x 番目の値を出力する．正常終了時は 0．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    deque<int> a;
    while (q--) {
        int op, x;
        cin >> op;
        if (op < 2 || op == 4) cin >> x;
        if (op == 0) a.push_front(x);
        if (op == 1) a.push_back(x);
        if (op == 2) a.pop_front();
        if (op == 3) a.pop_back();
        if (op == 4) cout << a[x] << '\n';
    }
}
