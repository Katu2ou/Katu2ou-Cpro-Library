/*
  <Primitive Root>
    素数 p に対し Primitive_Root(p) は乗法群の生成元を 1 つ返す．
    p−1 を素因数分解し，すべての素因数 q で g^((p−1)/q) ≠ 1 を満たす g を探す．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  math/mirror_rebin.cpp, math/fast_factorization.cpp
    https://judge.yosupo.jp/problem/primitive_root

    [関数の引数と返り値]
      main() → int  各素数の原始根の一つを出力する．正常終了時は 0．
      Modpow(__int128_t a, ll n, ll mo) → ll  a^n mod mo．
      Multiple(__int128_t a, __int128_t b, ll mo) → ll  ab mod mo．
      Mirror_Rebin(ll n) → bool  n が素数かを Miller–Rabin 法で判定した結果．
      rho(ll n) → ll  n の非自明な因子を探索した結果．
      factor_rec(ll n, vector<ll>& ans) → void  n を再帰的に分解し素因子を ans に追加する．
      Fast_Factrization(ll n) → vector<pair<ll, ll>>  n の (素因数, 指数) の列．
      Primitive_Root(ll p) → ll  素数 p を法とする原始根の一つ．
      next(ll z)（rho 内） → auto  Pollard の ρ 法で z から移る次の値．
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


ll Primitive_Root(ll p) {
    if (p == 2) return 1;
    auto factors = Fast_Factrization(p - 1);
    for (ll g = 2;; g++) {
        bool ok = true;
        for (auto [q, e] : factors)
            if (Modpow(g, (p - 1) / q, p) == 1) {
                ok = false;
                break;
            }
        if (ok) return g;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll p;
        cin >> p;
        cout << Primitive_Root(p) << '\n';
    }
}
