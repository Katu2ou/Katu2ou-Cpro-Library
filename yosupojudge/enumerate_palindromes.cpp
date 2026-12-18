/*
  <Enumerate Palindromes>
    manacher(s) は文字間も含めた各中心の回文半径を線形時間で求める．
    元の実装の半径配列の重複宣言を取り除いた．両端を除き，各中心での回文の全長を出力する．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  string/manacher.cpp
    https://judge.yosupo.jp/problem/enumerate_palindromes

    [関数の引数と返り値]
      main() → int  各中心での最長回文の長さを出力する．正常終了時は 0．
      manacher(string& u) → vector<int>  u の各文字と文字間を中心にした最長回文の半径列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T>
void print_vec(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}
//回文検出
/*
入力: 長さnの文字列s
出力: 長さ2n+1のvector<int> radで、各要素はsのi文字目(or文字と文字の間)を中心とする
     回文の長さの最大値 (L文字目からR文字目までの部分列が回文かどうかの判定は
     rad[(L+R)/2-1]>=R-L+1であるかどうかで判定できる)
*/

vector<int> manacher(string &u){
    int n = u.size();
    string s(2 * n + 1, 0);


    for (int i = 0; i < n; i++) s[2 * i + 1] = u[i];
    n = 2 * n + 1;

    vector<int> rad(n);
    int c = 0, r = 0;

    while (c < n) {
        // cを中心に同じ文字がどこまで連続するか
        while (0 <= c - r && c + r < n && s[c - r] == s[c + r]) r++;
        rad[c] = r;

        //回文の長さに応じて利用可能な範囲を確認しつつメモ
        int k = 1;
        while (0 <= c - k && k + rad[c - k] < r) {
        rad[c + k] = rad[c - k];
        k++;
        }
        //すでに計算が終わった分だけ中心と探索半径をずらす
        c += k;
        r -= k;
    }
    //'＃'分の補正
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0)
        rad[i] = (rad[i] - 1) / 2;
        else
        rad[i] /= 2;
    }

    return rad;
}



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    auto rad = manacher(s);
    vector<int> a;
    for (int i = 1; i + 1 < (int)rad.size(); i++) a.push_back(2 * rad[i] - (i & 1));
    print_vec(a);
}
