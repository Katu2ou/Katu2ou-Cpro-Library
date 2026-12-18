/*
  <Number of Subsequences >
    空列を含む部分列の種類数を管理し，同じ値を直前に付け加えた時点の重複分を引く．
    返り値は空でない相異なる部分列の個数を 998244353 で割った余り．O(N log N) 時間．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/number_of_subsequences

    [関数の引数と返り値]
      main() → int  相異なる非空部分列の個数を出力する．正常終了時は 0．
      subsequence_count(const vector<int>& a) → int  列 a の空でない相異なる部分列の個数を 998244353 で割った余り．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int subsequence_count(const vector<int>& a) {
    const int mod = 998244353;
    map<int, int> prev;
    int dp = 1;
    for (int v : a) {
        int before = dp;
        dp = (2LL * dp - prev[v] + mod) % mod;
        prev[v] = before;
    }
    return (dp + mod - 1) % mod;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << subsequence_count(a) << '\n';
}
