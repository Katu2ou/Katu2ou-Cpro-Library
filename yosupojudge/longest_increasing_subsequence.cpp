/*
  <Longest Increasing Subsequence>
    lis_indices(a) は狭義単調増加部分列のうち最長のものの添字列を返す．
    各長さで末尾が最小の要素を保持し，親ポインタで復元する．O(N log N) 時間，O(N) 領域．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/longest_increasing_subsequence

    [関数の引数と返り値]
      main() → int  狭義最長増加部分列の長さと添字列を出力する．正常終了時は 0．
      lis_indices(const vector<T>& a) → vector<int>  列 a の狭義最長増加部分列を作る添字列．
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
template <class T>
vector<int> lis_indices(const vector<T>& a) {
    vector<int> ends, prev(a.size(), -1);
    for (int i = 0; i < (int)a.size(); i++) {
        auto it = lower_bound(ends.begin(), ends.end(), a[i],
                              [&](int j, const T& x) { return a[j] < x; });
        if (it != ends.begin()) prev[i] = it[-1];
        if (it == ends.end())
            ends.push_back(i);
        else
            *it = i;
    }
    vector<int> ret;
    for (int i = ends.empty() ? -1 : ends.back(); i >= 0; i = prev[i]) ret.push_back(i);
    reverse(ret.begin(), ret.end());
    return ret;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    auto idx = lis_indices(a);
    cout << idx.size() << '\n';
    print_vec(idx);
}
