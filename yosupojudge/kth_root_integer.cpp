/*
  <Kth Root (Integer)>
    kth_root_integral(a,k) は a 以下の最大の k 乗数の底を返す．
    浮動小数点で初期値を求め，128 bit の整数乗算で丸め誤差を補正する．k ≥ 1．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  math/kth-root-integral.cpp
    https://judge.yosupo.jp/problem/kth_root_integer

    [関数の引数と返り値]
      main() → int  整数の k 乗根の床を出力する．正常終了時は 0．
      kth_root_integral(uint64_t a, uint64_t k) → uint64_t  ⌊a^(1/k)⌋．
      check(__uint128_t n)（kth_root_integral 内） → bool  n^k≤a か．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


/*
- 整数aのk乗根(切り捨て)を求める (a,kはuint64の範囲)
*/

uint64_t kth_root_integral(uint64_t a, uint64_t k) {
  if (a <= 1 || k == 1) return a;
  if (64 <= k) return 1;
  auto check = [&](__uint128_t n) {
    __uint128_t x = 1, m = n;
    for (int p = k; p; p >>= 1, m *= m)
      if (p & 1) x *= m;
    return x <= a;
  };
  uint64_t n = powl(a, (long double)(1.0) / k);
  while (!check(n)) --n;
  while (check(n + 1)) ++n;
  return n;
}



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        uint64_t a, k;
        cin >> a >> k;
        cout << kth_root_integral(a, k) << '\n';
    }
}
