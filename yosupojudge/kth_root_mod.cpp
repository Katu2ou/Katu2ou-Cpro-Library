/*
  <Kth Root (Mod)>
    素数 p について x^k ≡ y (mod p) の解を 1 つ求め，存在しなければ −1 を返す．
    p−1 を k と互いに素な部分 u と残り v に分ける．位数 u の成分は指数の逆元で処理する．
    位数 v の成分だけを Baby-step Giant-step 法で解く．k=0 では 0^0=1 とする．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  math/mirror_rebin.cpp, math/fast_factorization.cpp, math/extgcd.cpp
    https://judge.yosupo.jp/problem/kth_root_mod

    [関数の引数と返り値]
      main() → int  素数法での k 乗根の一つを出力する．なければ −1．正常終了時は 0．
      Modpow(__int128_t a, ll n, ll mo) → ll  a^n mod mo．
      Multiple(__int128_t a, __int128_t b, ll mo) → ll  ab mod mo．
      Mirror_Rebin(ll n) → bool  n が素数かを Miller–Rabin 法で判定した結果．
      rho(ll n) → ll  n の非自明な因子を探索した結果．
      factor_rec(ll n, vector<ll>& ans) → void  n を再帰的に分解し素因子を ans に追加する．
      Fast_Factrization(ll n) → vector<pair<ll, ll>>  n の (素因数, 指数) の列．
      Primitive_Root(ll p) → ll  素数 p を法とする原始根の一つ．
      extgcd(T a, T b, T& x, T& y) → T  gcd(a,b) を返し，ax+by=gcd(a,b) の係数を x,y に書き込む．
      inverse_mod(ll a, ll m) → ll  m を法とした a の逆元．
      subgroup_log(ll base, ll target, ll order, ll p) → ll
        位数 order の部分群で base^i≡target (mod p) となる指数．なければ −1．
      kth_root_mod(ll k, ll y, ll p) → ll  x^k≡y (mod p) の解の一つ．なければ −1．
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

/*
  <extgcd>
    - ax + by = gcd(a,b) なる(x,y)を計算する

    [実装/関数]
        - T extgcd(T a, T b, T &x, T &y)
            : x, y は型Tの変数．x = 0, y = 0 として渡す．
            : ax + by = gcd(a,b) なる (x,y) にx, yを変化させる．また，関数の返り値としてgcd(a,b) を返す．
                (a,bの符号によらずgcdは非負の値として得られる)
            : 得られるx,yは正であるとは限らない．
            : |x| <= |b/gcd(a,b)| を満たすはず

    [計算時間]
        - O(log max(|a|,|b|))

    [備考]
        -

    [参照]
        -

    [verified at]
        -

    [使用例]

*/

template<typename T>
T extgcd(T a, T b, T &x, T &y) {
    if (b == 0) {
        if (a >= 0) {
            x = 1;
            y = 0;
            return a;
        } else {
            x = -1;
            y = 0;
            return -a;
        }
    }

    T d = extgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return d;
}


ll inverse_mod(ll a, ll m) {
    ll x = 0, y = 0;
    extgcd(a, m, x, y);
    return (x % m + m) % m;
}
// base の位数は order で，target はその部分群に属する．
ll subgroup_log(ll base, ll target, ll order, ll p) {
    ll w = sqrt(order) + 1;
    unordered_map<int, int> baby;
    baby.reserve(2 * w);
    ll x = 1;
    for (int i = 0; i < w; i++) {
        baby.emplace(x, i);
        x = x * base % p;
    }
    ll step = Modpow(x, p - 2, p);
    for (int i = 0; i * w < order; i++) {
        auto it = baby.find(target);
        if (it != baby.end()) return i * w + it->second;
        target = target * step % p;
    }
    return -1;
}
ll kth_root_mod(ll k, ll y, ll p) {
    if (k == 0) return y == 1 ? 1 : -1;
    if (y <= 1) return y;
    ll d = gcd(k, p - 1);
    if (Modpow(y, (p - 1) / d, p) != 1) return -1;
    ll u = p - 1;
    while (gcd(u, k) > 1) u /= gcd(u, k);
    ll v = (p - 1) / u;
    // y の位数 u 成分に対応する解．
    ll ans = Modpow(y, v * inverse_mod(k * v % u, u), p);
    if (v == d) return ans;
    // 位数 v 成分を生成元 h の冪で表す．h^k の位数は v/d．
    ll h = Modpow(Primitive_Root(p), u, p);
    ll target = Modpow(y, u * inverse_mod(u, v), p);
    ll e = subgroup_log(Modpow(h, k, p), target, v / d, p);
    return ans * Modpow(h, e, p) % p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll k, y, p;
        cin >> k >> y >> p;
        cout << kth_root_mod(k, y, p) << '\n';
    }
}
