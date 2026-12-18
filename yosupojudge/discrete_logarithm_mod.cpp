/*
  <Discrete Logarithm>
    modlog(x,y,m) は x^k ≡ y (mod m) の最小非負解を返す．存在しない場合は −1．
    元の Baby-step Giant-step に，指数 0 と非互いに素な場合の gcd による約分を追加した．
    法は 10^9 以下．時間 O(√m log m)，領域 O(√m)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  math/discrete_log.cpp
    https://judge.yosupo.jp/problem/discrete_logarithm_mod

    [関数の引数と返り値]
      main() → int  x^k≡y (mod m) の最小非負解を出力する．なければ −1．正常終了時は 0．
      coprime_log(ll x, ll y, ll p) → ll  x と p が互いに素のとき x^k≡y (mod p) の非負指数．なければ −1．
      modlog(ll x, ll y, ll m) → ll  x^k≡y (mod m) の最小非負指数．なければ −1．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


ll coprime_log(ll x, ll y, ll p) {
    ll H = sqrt(p) + 1;
    static std::pair<ll, ll> baby[100010];
    for (ll b = 0, xby = y; b < H; b++, xby = (xby * x) % p) {
        baby[b] = std::make_pair(xby, b);
    }
    std::sort(baby, baby + H);
    ll xH = 1;
    for (int i = 0; i < H; ++i) {
        xH = (xH * x) % p;
    }
    for (ll a = 1, xaH = xH; a <= H; a++, xaH = (xaH * xH) % p) {
        auto it = std::lower_bound(baby, baby + H, std::make_pair(xaH + 1, 0LL));
        if (it == baby) continue;
        it--;
        if (it->first == xaH) return a * H - it->second;
    }
    return -1;
}


ll modlog(ll x, ll y, ll m) {
    if (m == 1 || y == 1) return 0;
    ll shift = 0, mul = 1;
    for (;;) {
        ll g = gcd(x, m);
        if (g == 1) break;
        if (y % g) return -1;
        y /= g;
        m /= g;
        mul = mul * (x / g) % m;
        shift++;
        if (y == mul) return shift;
    }
    ll u = 1, v = 0, a = mul, b = m;
    while (b) {
        ll q = a / b;
        a -= q * b;
        swap(a, b);
        u -= q * v;
        swap(u, v);
    }
    y = (y * u % m + m) % m;
    if (y == 1) return shift;
    ll k = coprime_log(x % m, y, m);
    return k < 0 ? -1 : k + shift;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll x, y, m;
        cin >> x >> y >> m;
        cout << modlog(x, y, m) << '\n';
    }
}
