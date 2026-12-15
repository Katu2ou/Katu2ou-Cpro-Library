/*
  <Enumerate Quotients>
    quotients(n) は n/i の正の商を小さい順に重複なく返す．
    同じ商 q を取る最後の i は n/q なので，そこまで飛ばす．時間・領域 O(√n)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/enumerate_quotients
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T>
void print_vec(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}
vector<ll> quotients(ll n) {
    vector<ll> ret;
    for (ll i = 1; i <= n;) {
        ll q = n / i;
        ret.push_back(q);
        i = n / q + 1;
    }
    reverse(ret.begin(), ret.end());
    return ret;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    auto ans = quotients(n);
    cout << ans.size() << '\n';
    print_vec(ans);
}
