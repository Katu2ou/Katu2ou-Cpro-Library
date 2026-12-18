/*
  <Prefix-Substring LCS>
    S の接頭辞と T の部分文字列の LCS 長をオフラインで求める．
    prefix_substring_lcs(s,t,queries) の質問 (a,b,c) は S[0,a) と T[b,c) を表す．
    海藻法で LCS の差分の変化点を管理し，Fenwick 木で数える．O((|S| |T|+Q) log(|T|+1))．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/fenwicktree.cpp
    https://judge.yosupo.jp/problem/prefix_substring_lcs

    [関数の引数と返り値]
      main() → int  各接頭辞と指定部分文字列の LCS 長を出力する．正常終了時は 0．
      prefix_substring_lcs(const string& s, const string& t, const vector<array<int, 3>>& queries) → vector<int>
        各質問 (a,b,c) に対する s[0,a) と t[b,c) の LCS 長の列．

    acl::fenwick_tree
      fenwick_tree()  既定の初期状態を作る．
      fenwick_tree(int n)  長さ n の配列を全て 0 で初期化する．
      add(int p, T x) → void  添字 p の値に x を加える．
      sum(int l, int r) → T  半開区間 [l,r) の総和．
      sum(int r) → U  [0,r) の和．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


namespace acl {
/*
  <fenwick tree>
    -
    [実装/関数]
        - fenwick_tree<T> fw(int n) : 長さnの配列(初期値0)を作る
        - void fw.add(int p, T x) : a[p] += x をする
        - T fw.sum(int l int r) : a[l]+ ... + a[r-1] を返す Tが整数型なら，オーバーフローした時に
            mod 2^bit で等しい値を返す
    [計算時間]
        -

    [備考]
        -

    [参照]
        - https://atcoder.github.io/ac-library/production/document_ja/fenwicktree.html

    [verified at]
        -

    [使用例]

*/

namespace internal {

#ifndef _MSC_VER
template <class T>
using is_signed_int128 =
    typename std::conditional<std::is_same<T, __int128_t>::value ||
                                  std::is_same<T, __int128>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using is_unsigned_int128 =
    typename std::conditional<std::is_same<T, __uint128_t>::value ||
                                  std::is_same<T, unsigned __int128>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using make_unsigned_int128 =
    typename std::conditional<std::is_same<T, __int128_t>::value,
                              __uint128_t,
                              unsigned __int128>;

template <class T>
using is_integral = typename std::conditional<std::is_integral<T>::value ||
                                                  is_signed_int128<T>::value ||
                                                  is_unsigned_int128<T>::value,
                                              std::true_type,
                                              std::false_type>::type;

template <class T>
using is_signed_int = typename std::conditional<(is_integral<T>::value &&
                                                 std::is_signed<T>::value) ||
                                                    is_signed_int128<T>::value,
                                                std::true_type,
                                                std::false_type>::type;

template <class T>
using is_unsigned_int =
    typename std::conditional<(is_integral<T>::value &&
                               std::is_unsigned<T>::value) ||
                                  is_unsigned_int128<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using to_unsigned = typename std::conditional<
    is_signed_int128<T>::value,
    make_unsigned_int128<T>,
    typename std::conditional<std::is_signed<T>::value,
                              std::make_unsigned<T>,
                              std::common_type<T>>::type>::type;

#else

template <class T> using is_integral = typename std::is_integral<T>;

template <class T>
using is_signed_int =
    typename std::conditional<is_integral<T>::value && std::is_signed<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using is_unsigned_int =
    typename std::conditional<is_integral<T>::value &&
                                  std::is_unsigned<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using to_unsigned = typename std::conditional<is_signed_int<T>::value,
                                              std::make_unsigned<T>,
                                              std::common_type<T>>::type;

#endif

template <class T>
using is_signed_int_t = std::enable_if_t<is_signed_int<T>::value>;

template <class T>
using is_unsigned_int_t = std::enable_if_t<is_unsigned_int<T>::value>;

template <class T> using to_unsigned_t = typename to_unsigned<T>::type;

}  // namespace internal

// Reference: https://en.wikipedia.org/wiki/Fenwick_tree
template <class T> struct fenwick_tree {
    using U = internal::to_unsigned_t<T>;

  public:
    fenwick_tree() : _n(0) {}
    fenwick_tree(int n) : _n(n), data(n) {}

    void add(int p, T x) {
        assert(0 <= p && p < _n);
        p++;
        while (p <= _n) {
            data[p - 1] += U(x);
            p += p & -p;
        }
    }

    T sum(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        return sum(r) - sum(l);
    }

  private:
    int _n;
    std::vector<U> data;

    U sum(int r) {
        U s = 0;
        while (r > 0) {
            s += data[r - 1];
            r -= r & -r;
        }
        return s;
    }
};

} // namespace acl


vector<int> prefix_substring_lcs(const string& s, const string& t,
                                 const vector<array<int, 3>>& queries) {
    int m = s.size(), n = t.size();
    vector<vector<int>> row(m + 1);
    vector<int> ans(queries.size());
    for (int i = 0; i < (int)queries.size(); i++) row[queries[i][0]].push_back(i);
    // T の j 番目を追加するとき，左端 b が h[j] より大きい場合だけ LCS が 1 増える．
    vector<int> h(n);
    iota(h.begin(), h.end(), 0);
    for (int i = 1; i <= m; i++) {
        int carry = -1;
        for (int j = 0; j < n; j++)
            if (t[j] == s[i - 1] || carry > h[j]) swap(carry, h[j]);
        if (row[i].empty()) continue;
        vector<vector<int>> right(n + 1);
        for (int id : row[i]) right[queries[id][2]].push_back(id);
        acl::fenwick_tree<int> bit(n);
        for (int j = 0; j < n; j++) {
            if (h[j] >= 0) bit.add(h[j], 1);
            for (int id : right[j + 1]) {
                auto [a, b, c] = queries[id];
                ans[id] = c - b - bit.sum(b, c);
            }
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    string s, t;
    cin >> q >> s >> t;
    vector<array<int, 3>> queries(q);
    for (auto& [a, b, c] : queries) cin >> a >> b >> c;
    for (int x : prefix_substring_lcs(s, t, queries)) cout << x << '\n';
}
