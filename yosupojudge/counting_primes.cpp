/*
  <Counting Primes>
    prime_count(n) で n 以下の素数の個数を返す．
    n/i の値のみを状態とし，小さい素数から順に最小素因子がその素数である合成数を除く．
    時間 O(n^(3/4)/log n)，領域 O(√n)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/counting_primes

    [関数の引数と返り値]
      main() → int  N 以下の素数の個数を出力する．正常終了時は 0．
      prime_count(ll n) → ll  n 以下の素数の個数．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


ll prime_count(ll n) {
    if (n < 2) return 0;
    int m = sqrtl(n);
    vector<ll> lo(m + 1), hi(m + 1);
    for (int i = 1; i <= m; i++) {
        lo[i] = i - 1;
        hi[i] = n / i - 1;
    }
    for (int p = 2; p <= m; p++) {
        if (lo[p] == lo[p - 1]) continue;
        ll square = 1LL * p * p, base = lo[p - 1];
        int limit = min<ll>(m, n / square);
        for (int i = 1; i <= limit; ++i) {
            ll j = 1LL * i * p;
            hi[i] -= (j <= m ? hi[j] : lo[n / j]) - base;
        }
        for (int i = m; i >= square; --i) lo[i] -= lo[i / p] - base;
    }
    return hi[1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    cout << prime_count(n) << '\n';
}
