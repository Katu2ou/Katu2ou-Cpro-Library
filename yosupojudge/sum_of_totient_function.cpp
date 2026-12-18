/*
  <Sum of Totient Function>
    Σ_{d∣n} φ(d)=n の累積和を用いる．
    小さい n は篩で前計算し，大きい n は n/i が等しい区間をまとめて再帰・メモ化する．
    sum_phi(n) は 1 から n までの和を 998244353 で割った余り．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/sum_of_totient_function

    [関数の引数と返り値]
      main() → int  N 以下の Euler の φ 関数の総和を出力する．正常終了時は 0．

    TotientPrefix
      TotientPrefix(int n)  上限 n に応じて小さい範囲の φ の累積和を前計算する．
      sum_phi(ll n) → ll  1 から n までの Euler の φ 関数の総和を法で割った余り．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


struct TotientPrefix {
    static constexpr ll mod = 998244353;
    vector<int> pref;
    map<ll, ll> cache;
    explicit TotientPrefix(int n) : pref(n + 1) {
        iota(pref.begin(), pref.end(), 0);
        for (int p = 2; p <= n; p++)
            if (pref[p] == p)
                for (int j = p; j <= n; j += p) pref[j] -= pref[j] / p;
        for (int i = 1; i <= n; i++) pref[i] = (pref[i] + pref[i - 1]) % mod;
    }
    ll sum_phi(ll n) {
        if (n < (ll)pref.size()) return pref[n];
        if (auto it = cache.find(n); it != cache.end()) return it->second;
        ll ans = (n % mod) * ((n + 1) % mod) % mod * ((mod + 1) / 2) % mod;
        for (ll l = 2, r; l <= n; l = r + 1) {
            r = n / (n / l);
            ans = (ans - ((r - l + 1) % mod) * sum_phi(n / l)) % mod;
        }
        return cache[n] = (ans + mod) % mod;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    TotientPrefix phi(min(n, 4000000LL));
    cout << phi.sum_phi(n) << '\n';
}
