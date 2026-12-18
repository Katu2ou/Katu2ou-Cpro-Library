/*
  <Enumerate Primes>
    prime_enumerate(n) は n 以下の素数列を昇順で返す．
    2,3 の倍数を除いた篩を使う．0 始まりの添字 b, b+a, … の素数を出力する．時間 O(n log log n)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  convolution/gcd-lcm.cpp
    https://judge.yosupo.jp/problem/enumerate_primes

    [関数の引数と返り値]
      main() → int  素数の総数と指定間隔で取り出した素数列を出力する．正常終了時は 0．
      prime_enumerate(int N) → vector<int>  N 以下の素数を昇順に並べた列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．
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
vector<int> prime_enumerate(int N) {
  vector<bool> sieve(N / 3 + 1, 1);
  for (int p = 5, d = 4, i = 1, sqn = sqrt(N); p <= sqn; p += d = 6 - d, i++) {
    if (!sieve[i]) continue;
    for (int q = p * p / 3, r = d * p / 3 + (d * p % 3 == 2), s = 2 * p,
             qe = sieve.size();
         q < qe; q += r = s - r)
      sieve[q] = 0;
  }
  vector<int> ret{2, 3};
  for (int p = 5, d = 4, i = 1; p <= N; p += d = 6 - d, i++)
    if (sieve[i]) ret.push_back(p);
  while (!ret.empty() && ret.back() > N) ret.pop_back();
  return ret;
}



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, a, b;
    cin >> n >> a >> b;
    auto primes = prime_enumerate(n);
    vector<int> ans;
    for (int i = b; i < int(primes.size()); i += a) ans.push_back(primes[i]);
    cout << primes.size() << ' ' << ans.size() << '\n';
    print_vec(ans);
}
