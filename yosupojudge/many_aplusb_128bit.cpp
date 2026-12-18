/*
  <Many A + B (128 bit)>
    符号付き 128 bit 整数を十進文字列と相互変換する．桁数に比例する時間で読み書きできる．
    加算結果の絶対値が 2^127 未満であることを仮定する．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/many_aplusb_128bit

    [関数の引数と返り値]
      main() → int  各テストケースの 128 bit 整数の和を 10 進でを出力する．正常終了時は 0．
      parse128(const string& s) → i128  10 進表記 s を符号付き 128 bit 整数に直した値．
      decimal(i128 x) → string  整数 x の 10 進文字列．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

using i128 = __int128_t;
i128 parse128(const string& s) {
    i128 x = 0;
    for (char c : s)
        if (c != '-') x = x * 10 + (c - '0');
    return s[0] == '-' ? -x : x;
}
string decimal(i128 x) {
    bool neg = x < 0;
    if (neg) x = -x;
    string s;
    do {
        s += '0' + x % 10;
        x /= 10;
    } while (x);
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        string x, y;
        cin >> x >> y;
        cout << decimal(parse128(x) + parse128(y)) << '\n';
    }
}
