/*
  <Rational Approximation>
    分子・分母の上限を n として，x/y の下側と上側で最も近い既約分数を返す．
    Stern–Brocot 木で同方向の移動回数をまとめる．片側に候補がないときは 0/1 または 1/0．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/rational_approximation

    [関数の引数と返り値]
      main() → int  分子・分母の上限を満たす上下の最良近似分数を出力する．正常終了時は 0．
      bounds(ll n, ll x, ll y) → array<ll, 4>
        分子・分母が n 以下で x/y を挟む最良近似の (下側分子, 分母, 上側分子, 分母)．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


array<ll, 4> bounds(ll n, ll x, ll y) {
    ll a = 0, b = 1, c = 1, d = 0;
    while (a + c <= n && b + d <= n) {
        ll l = x * b - y * a, r = y * c - x * d;
        if (l == r) return {a + c, b + d, a + c, b + d};
        if (l > r) {
            ll k = min({(l - 1) / r, (n - a) / c, d ? (n - b) / d : n});
            a += k * c;
            b += k * d;
        } else {
            ll k = min({(r - 1) / l, a ? (n - c) / a : n, (n - d) / b});
            c += k * a;
            d += k * b;
        }
    }
    return {a, b, c, d};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll n, x, y;
        cin >> n >> x >> y;
        auto [a, b, c, d] = bounds(n, x, y);
        cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
    }
}
