/*
  <Represent A Number As Two Square Sum>
    n = x²+y² の非負整数解を列挙する．
    素数 p ≡ 1 (mod 4) をガウス整数に分解し，共役な 2 因子の指数の分配を列挙する．
    p ≡ 3 (mod 4) の指数が奇数なら解なし．絶対値と座標の交換で得た重複を除く．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  math/mirror_rebin.cpp, math/fast_factorization.cpp
    https://judge.yosupo.jp/problem/two_square_sum

    [関数の引数と返り値]
      main() → int  2 つの平方数の和として表す非負整数対を出力する．正常終了時は 0．
      Modpow(__int128_t a, ll n, ll mo) → ll  a^n mod mo．
      Multiple(__int128_t a, __int128_t b, ll mo) → ll  ab mod mo．
      Mirror_Rebin(ll n) → bool  n が素数かを Miller–Rabin 法で判定した結果．
      rho(ll n) → ll  n の非自明な因子を探索した結果．
      factor_rec(ll n, vector<ll>& ans) → void  n を再帰的に分解し素因子を ans に追加する．
      Fast_Factrization(ll n) → vector<pair<ll, ll>>  n の (素因数, 指数) の列．
      gaussian_gcd(Gaussian a, Gaussian b) → Gaussian  ガウス整数 a,b の最大公約数の一つ．
      two_squares(ll n) → set<pair<ll, ll>>  x²+y²=n となる非負整数の組の集合．
      next(ll z)（rho 内） → auto  Pollard の ρ 法で z から移る次の値．
      nearest(ll t)（gaussian_gcd 内） → auto  除算の分子 t から最寄りの整数に丸めた商．

    Gaussian
      norm() → ll  実部と虚部の二乗和．
      conjugate() → Gaussian  虚部の符号を反転した共役元．
      operator* / operator-(Gaussian b) → Gaussian  ガウス整数の演算結果．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


ll Modpow(__int128_t a, ll n, ll mo) {
	__int128_t r=1;
	a%=mo;
	while(n) r=r*((n%2)?a:1)%mo,a=a*a%mo,n>>=1;
	return r;
}

//modの値としてll全体(正)をとれる掛け算
ll Multiple(__int128_t a, __int128_t b, ll mo) {
    __int128_t r=0;
    a%=mo;
    b%=mo;
    r=a*b;
    r%=mo;
    return r;
}


//高速素数判定(2^64以下の整数に対しての確定的アルゴリズム) (nはint型の範囲, POW_MODを使うと10^18までOK)
bool Mirror_Rebin(ll n){
    if(n == 2) return true;
    if(n < 2 || n % 2 == 0) return false;

    ll m = n;
    m--;
    ll rad = 0;
    while(m % 2 == 0){
        rad++;
        m /= 2;
    }
    //vector<ll> vec = {2, 13, 23, 1662803}; //nがintの範囲ならこれで十分
    vector<ll> vec = {2,3,5,7,11,13,17,19,23,29,31,37}; //nが64bit用
    for(auto g: vec){
        if(n == g) return true;
    }
    for(int i = 0; i < vec.size(); i++){
        ll a = vec[i];
        ll val = Modpow(a,m,n);
        if(val == 1) continue;
        bool fin = false;
        for(int j = 0; j < rad; j++){
            if(val == n-1){
                fin = true;
                break;
            }
            val = Modpow(val,(ll)2,n);
        }
        if(!fin) return false;
    }
    return true;
}

///////////////////////////////////////////////////////////////////////////////////////////


// Pollard rho．一定区間の差の積をまとめて gcd に渡す．
ll rho(ll n) {
    if (n % 2 == 0) return 2;
    static mt19937_64 rng(998244353);
    for (;;) {
        ll c = 1 + rng() % (n - 1), x = rng() % n, y = x;
        auto next = [&](ll z) { return (Multiple(z, z, n) + c) % n; };
        for (;;) {
            ll x0 = x, y0 = y, prod = 1;
            for (int k = 0; k < 64; k++) {
                x = next(x);
                y = next(next(y));
                prod = Multiple(prod, abs(x - y), n);
            }
            ll d = gcd(prod, n);
            if (d == 1) continue;
            if (d < n) return d;
            do {
                x0 = next(x0);
                y0 = next(next(y0));
                d = gcd(abs(x0 - y0), n);
            } while (d == 1);
            if (d < n) return d;
            break;
        }
    }
}
void factor_rec(ll n, vector<ll>& ans) {
    if (n == 1) return;
    if (Mirror_Rebin(n)) {
        ans.push_back(n);
        return;
    }
    ll d = rho(n);
    factor_rec(d, ans);
    factor_rec(n / d, ans);
}
vector<pair<ll, ll>> Fast_Factrization(ll n) {
    vector<pair<ll, ll>> prime;
    vector<ll> small_prime = {2,  3,  5,  7,  11, 13, 17, 19, 23, 29, 31, 37, 41,
                              43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
    for (auto g : small_prime) {
        if (n % g == 0) {
            ll cnt = 0;
            while (n % g == 0) {
                n /= g;
                cnt++;
            }
            prime.push_back(make_pair(g, cnt));
        }
    }

    vector<ll> rest;
    factor_rec(n, rest);
    sort(rest.begin(), rest.end());
    for (ll p : rest) {
        if (prime.empty() || prime.back().first != p) prime.emplace_back(p, 0);
        ++prime.back().second;
    }
    return prime;
}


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
set<pair<ll, ll>> two_squares(ll n) {
    if (n == 0) return {{0, 0}};
    vector<Gaussian> values{{1, 0}};
    for (auto [p, e] : Fast_Factrization(n)) {
        if (p == 2) {
            while (e--)
                for (auto& z : values) z = z * Gaussian{1, 1};
            continue;
        }
        if (p % 4 == 3) {
            if (e % 2) return {};
            for (int k = 0; k < e / 2; k++)
                for (auto& z : values) z = z * Gaussian{p, 0};
            continue;
        }
        // Cornacchia 法で p を 2 平方和にする．
        ll a = 2;
        while (Modpow(a, (p - 1) / 2, p) == 1) ++a;
        ll u = p, v = Modpow(a, (p - 1) / 4, p);
        while (v > p / v) {
            ll w = u % v;
            u = v;
            v = w;
        }
        ll w = sqrtl(p - v * v);
        while (w * w < p - v * v) ++w;
        while (w * w > p - v * v) --w;
        Gaussian g{v, w};
        assert(g.norm() == p);
        vector<Gaussian> powers{{1, 0}}, next;
        for (int i = 1; i <= e; i++) powers.push_back(powers.back() * g);
        for (int i = 0; i <= e; ++i)
            for (auto z : values) next.push_back(z * powers[i] * powers[e - i].conjugate());
        values.swap(next);
    }
    set<pair<ll, ll>> ans;
    for (auto [x, y] : values) {
        ans.emplace(abs(x), abs(y));
        ans.emplace(abs(y), abs(x));
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll n;
        cin >> n;
        auto ans = two_squares(n);
        cout << ans.size() << '\n';
        for (auto [x, y] : ans) cout << x << ' ' << y << '\n';
    }
}
