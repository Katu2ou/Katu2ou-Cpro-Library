/*
  <Primality Test>
    Mirror_Rebin(n) は正の 64 bit 符号付き整数に対して Miller–Rabin 法で素数判定する．
    12 個の小さな素数を底に使い，積は 128 bit に拡張して剰余を取る．1 件 O(log n)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  math/mirror_rebin.cpp
    https://judge.yosupo.jp/problem/primality_test

    [関数の引数と返り値]
      main() → int  各整数が素数かの判定を出力する．正常終了時は 0．
      Modpow(__int128_t a, ll n, ll mo) → ll  a^n mod mo．
      Multiple(__int128_t a, __int128_t b, ll mo) → ll  ab mod mo．
      Mirror_Rebin(ll n) → bool  n が素数かを Miller–Rabin 法で判定した結果．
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



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll n;
        cin >> n;
        cout << (Mirror_Rebin(n) ? "Yes" : "No") << '\n';
    }
}
