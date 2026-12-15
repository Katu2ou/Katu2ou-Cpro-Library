/*
  <Gcd of Gaussian Integers>
    Gaussian{x,y} はガウス整数 x+iy．実部・虚部をそれぞれ最近接整数に丸めて Euclid の互除法を行う．
    gaussian_gcd(a,b) は単数倍の違いを許した最大公約数を返す．両方が 0 なら 0．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/gcd_of_gaussian_integers
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


struct Gaussian {
    ll x, y;
    Gaussian operator*(Gaussian b) const { return {x * b.x - y * b.y, x * b.y + y * b.x}; }
    Gaussian operator-(Gaussian b) const { return {x - b.x, y - b.y}; }
    ll norm() const { return x * x + y * y; }
    Gaussian conjugate() const { return {x, -y}; }
};
Gaussian gaussian_gcd(Gaussian a, Gaussian b) {
    while (b.norm()) {
        auto z = a * b.conjugate();
        ll d = b.norm();
        auto nearest = [&](ll t) { return (t + (t < 0 ? -d / 2 : d / 2)) / d; };
        Gaussian q{nearest(z.x), nearest(z.y)}, r = a - b * q;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        Gaussian a, b;
        cin >> a.x >> a.y >> b.x >> b.y;
        auto g = gaussian_gcd(a, b);
        cout << g.x << ' ' << g.y << '\n';
    }
}
