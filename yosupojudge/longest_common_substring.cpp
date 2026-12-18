/*
  <Longest Common Substring>
    異なる文字列に属する接尾辞で，辞書順に隣接するものの共通接頭辞長を比較する．
    suffix_array と lcp_array を使う．結果は元の文字列それぞれの半開区間で返す．時間・空間 O(|s|+|t|)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/string.cpp
    https://judge.yosupo.jp/problem/longest_common_substring

    [関数の引数と返り値]
      main() → int  最長共通部分文字列を表す両文字列での半開区間を出力する．正常終了時は 0．
      longest_common_substring(const string& s, const string& t) → array<int, 3>
        最長共通部分文字列の (s での開始位置, t での開始位置, 長さ)．

    acl
      suffix_array(const vector<int>& s, int upper) → vector<int>
        s の接尾辞の開始添字を辞書順に並べた列．upper は文字値の上限．
      suffix_array(const vector<T>& s) → vector<int>  s の接尾辞の開始添字を辞書順に並べた列．upper は文字値の上限．
      suffix_array(const string& s) → vector<int>  s の接尾辞の開始添字を辞書順に並べた列．upper は文字値の上限．
      lcp_array(const vector<T>& s, const vector<int>& sa) → vector<int>
        接尾辞配列 sa で隣接する接尾辞どうしの最長共通接頭辞長．
      lcp_array(const string& s, const vector<int>& sa) → vector<int>
        接尾辞配列 sa で隣接する接尾辞どうしの最長共通接頭辞長．
      z_algorithm(const vector<T>& s) → vector<int>  i 番目が s と s[i:] の最長共通接頭辞長となる列．
      z_algorithm(const string& s) → vector<int>  i 番目が s と s[i:] の最長共通接頭辞長となる列．

    acl::internal
      sa_naive(const vector<int>& s) → vector<int>  接尾辞を直接比較して作る接尾辞配列．
      sa_doubling(const vector<int>& s) → vector<int>  比較長を倍にしながら作る接尾辞配列．
      cmp(int x, int y)（sa_doubling 内） → bool  接尾辞の先頭と後半の順位を使った比較結果．
      sa_is(const vector<int>& s, int upper) → vector<int>  文字値が 0 から upper の列 s の接尾辞配列．
      induce(const vector<int>& lms)（sa_is 内） → void  LMS 位置の順から他の接尾辞の順を誘導し sa に書き込む．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


namespace acl {
/*
  <string>

    [実装/関数]
        - vector<int> suffix_array(string s)
        - vector<int> suffix_array<T>(vector<T> s)
        - vector<int> suffix_array(vector<int> s, int upper)
            : 長さnの文字列sのsuffix arrayとして，長さnのvectorを返す．
            (Tはint,uint,ll,ull)
            : sの全ての要素xについて0<=x<=upperが必要

        - vector<int> lcp_array(string s, vector<int> sa)
        - vector<int> lcp_array<T>(vector<T> s, vector<int> sa)
            : 長さnの文字列sのLCP Arrayとして，長さn-1の配列を返す．
            i番目の要素は，s[sa[i],...,n), s[sa[i+1],...,n)のLCPの長さ
            : saはsのsuffix array

        - vector<int> z_algorithm(string s)
        - vector<int> z_algorithm<T>(vector<T> s)
            : 入力の長さをnとして長さnの配列を返す．i番目の要素は
                s[0,...,n) と s[i,...,n)のLCPの長さ


    [計算時間]
        - suffix_array 順にO(n) / O(nlogn) time O(n) space / O(n+upper)
        - lcp_array : O(n)
        - z_algorithm : O(n)

    [備考]
        -

    [参照]
        -

    [verified at]
        -

    [使用例]

*/

namespace internal {

std::vector<int> sa_naive(const std::vector<int>& s) {
    int n = int(s.size());
    std::vector<int> sa(n);
    std::iota(sa.begin(), sa.end(), 0);
    std::sort(sa.begin(), sa.end(), [&](int l, int r) {
        if (l == r) return false;
        while (l < n && r < n) {
            if (s[l] != s[r]) return s[l] < s[r];
            l++;
            r++;
        }
        return l == n;
    });
    return sa;
}

std::vector<int> sa_doubling(const std::vector<int>& s) {
    int n = int(s.size());
    std::vector<int> sa(n), rnk = s, tmp(n);
    std::iota(sa.begin(), sa.end(), 0);
    for (int k = 1; k < n; k *= 2) {
        auto cmp = [&](int x, int y) {
            if (rnk[x] != rnk[y]) return rnk[x] < rnk[y];
            int rx = x + k < n ? rnk[x + k] : -1;
            int ry = y + k < n ? rnk[y + k] : -1;
            return rx < ry;
        };
        std::sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++) {
            tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
        }
        std::swap(tmp, rnk);
    }
    return sa;
}

// SA-IS, linear-time suffix array construction
// Reference:
// G. Nong, S. Zhang, and W. H. Chan,
// Two Efficient Algorithms for Linear Time Suffix Array Construction
template <int THRESHOLD_NAIVE = 10, int THRESHOLD_DOUBLING = 40>
std::vector<int> sa_is(const std::vector<int>& s, int upper) {
    int n = int(s.size());
    if (n == 0) return {};
    if (n == 1) return {0};
    if (n == 2) {
        if (s[0] < s[1]) {
            return {0, 1};
        } else {
            return {1, 0};
        }
    }
    if (n < THRESHOLD_NAIVE) {
        return sa_naive(s);
    }
    if (n < THRESHOLD_DOUBLING) {
        return sa_doubling(s);
    }

    std::vector<int> sa(n);
    std::vector<bool> ls(n);
    for (int i = n - 2; i >= 0; i--) {
        ls[i] = (s[i] == s[i + 1]) ? ls[i + 1] : (s[i] < s[i + 1]);
    }
    std::vector<int> sum_l(upper + 1), sum_s(upper + 1);
    for (int i = 0; i < n; i++) {
        if (!ls[i]) {
            sum_s[s[i]]++;
        } else {
            sum_l[s[i] + 1]++;
        }
    }
    for (int i = 0; i <= upper; i++) {
        sum_s[i] += sum_l[i];
        if (i < upper) sum_l[i + 1] += sum_s[i];
    }

    auto induce = [&](const std::vector<int>& lms) {
        std::fill(sa.begin(), sa.end(), -1);
        std::vector<int> buf(upper + 1);
        std::copy(sum_s.begin(), sum_s.end(), buf.begin());
        for (auto d : lms) {
            if (d == n) continue;
            sa[buf[s[d]]++] = d;
        }
        std::copy(sum_l.begin(), sum_l.end(), buf.begin());
        sa[buf[s[n - 1]]++] = n - 1;
        for (int i = 0; i < n; i++) {
            int v = sa[i];
            if (v >= 1 && !ls[v - 1]) {
                sa[buf[s[v - 1]]++] = v - 1;
            }
        }
        std::copy(sum_l.begin(), sum_l.end(), buf.begin());
        for (int i = n - 1; i >= 0; i--) {
            int v = sa[i];
            if (v >= 1 && ls[v - 1]) {
                sa[--buf[s[v - 1] + 1]] = v - 1;
            }
        }
    };

    std::vector<int> lms_map(n + 1, -1);
    int m = 0;
    for (int i = 1; i < n; i++) {
        if (!ls[i - 1] && ls[i]) {
            lms_map[i] = m++;
        }
    }
    std::vector<int> lms;
    lms.reserve(m);
    for (int i = 1; i < n; i++) {
        if (!ls[i - 1] && ls[i]) {
            lms.push_back(i);
        }
    }

    induce(lms);

    if (m) {
        std::vector<int> sorted_lms;
        sorted_lms.reserve(m);
        for (int v : sa) {
            if (lms_map[v] != -1) sorted_lms.push_back(v);
        }
        std::vector<int> rec_s(m);
        int rec_upper = 0;
        rec_s[lms_map[sorted_lms[0]]] = 0;
        for (int i = 1; i < m; i++) {
            int l = sorted_lms[i - 1], r = sorted_lms[i];
            int end_l = (lms_map[l] + 1 < m) ? lms[lms_map[l] + 1] : n;
            int end_r = (lms_map[r] + 1 < m) ? lms[lms_map[r] + 1] : n;
            bool same = true;
            if (end_l - l != end_r - r) {
                same = false;
            } else {
                while (l < end_l) {
                    if (s[l] != s[r]) {
                        break;
                    }
                    l++;
                    r++;
                }
                if (l == n || s[l] != s[r]) same = false;
            }
            if (!same) rec_upper++;
            rec_s[lms_map[sorted_lms[i]]] = rec_upper;
        }

        auto rec_sa =
            sa_is<THRESHOLD_NAIVE, THRESHOLD_DOUBLING>(rec_s, rec_upper);

        for (int i = 0; i < m; i++) {
            sorted_lms[i] = lms[rec_sa[i]];
        }
        induce(sorted_lms);
    }
    return sa;
}

}  // namespace internal

std::vector<int> suffix_array(const std::vector<int>& s, int upper) {
    assert(0 <= upper);
    for (int d : s) {
        assert(0 <= d && d <= upper);
    }
    auto sa = internal::sa_is(s, upper);
    return sa;
}

template <class T> std::vector<int> suffix_array(const std::vector<T>& s) {
    int n = int(s.size());
    std::vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int l, int r) { return s[l] < s[r]; });
    std::vector<int> s2(n);
    int now = 0;
    for (int i = 0; i < n; i++) {
        if (i && s[idx[i - 1]] != s[idx[i]]) now++;
        s2[idx[i]] = now;
    }
    return internal::sa_is(s2, now);
}

std::vector<int> suffix_array(const std::string& s) {
    int n = int(s.size());
    std::vector<int> s2(n);
    for (int i = 0; i < n; i++) {
        s2[i] = s[i];
    }
    return internal::sa_is(s2, 255);
}

// Reference:
// T. Kasai, G. Lee, H. Arimura, S. Arikawa, and K. Park,
// Linear-Time Longest-Common-Prefix Computation in Suffix Arrays and Its
// Applications
template <class T>
std::vector<int> lcp_array(const std::vector<T>& s,
                           const std::vector<int>& sa) {
    int n = int(s.size());
    assert(n >= 1);
    std::vector<int> rnk(n);
    for (int i = 0; i < n; i++) {
        rnk[sa[i]] = i;
    }
    std::vector<int> lcp(n - 1);
    int h = 0;
    for (int i = 0; i < n; i++) {
        if (h > 0) h--;
        if (rnk[i] == 0) continue;
        int j = sa[rnk[i] - 1];
        for (; j + h < n && i + h < n; h++) {
            if (s[j + h] != s[i + h]) break;
        }
        lcp[rnk[i] - 1] = h;
    }
    return lcp;
}

std::vector<int> lcp_array(const std::string& s, const std::vector<int>& sa) {
    int n = int(s.size());
    std::vector<int> s2(n);
    for (int i = 0; i < n; i++) {
        s2[i] = s[i];
    }
    return lcp_array(s2, sa);
}

// Reference:
// D. Gusfield,
// Algorithms on Strings, Trees, and Sequences: Computer Science and
// Computational Biology
template <class T> std::vector<int> z_algorithm(const std::vector<T>& s) {
    int n = int(s.size());
    if (n == 0) return {};
    std::vector<int> z(n);
    z[0] = 0;
    for (int i = 1, j = 0; i < n; i++) {
        int& k = z[i];
        k = (j + z[j] <= i) ? 0 : std::min(j + z[j] - i, z[i - j]);
        while (i + k < n && s[k] == s[i + k]) k++;
        if (j + z[j] < i + z[i]) j = i;
    }
    z[0] = n;
    return z;
}

std::vector<int> z_algorithm(const std::string& s) {
    int n = int(s.size());
    std::vector<int> s2(n);
    for (int i = 0; i < n; i++) {
        s2[i] = s[i];
    }
    return z_algorithm(s2);
}

} // namespace acl


array<int, 3> longest_common_substring(const string& s, const string& t) {
    string u = s + char(0) + t;
    int n = s.size();
    auto sa = acl::suffix_array(u), lcp = acl::lcp_array(u, sa);
    int a = 0, b = 0, best = 0;
    for (int i = 0; i < (int)lcp.size(); i++) {
        int x = sa[i], y = sa[i + 1];
        if (x > y) swap(x, y);
        if (x < n && n < y && lcp[i] > best) {
            best = lcp[i];
            a = x;
            b = y - n - 1;
        }
    }
    return {a, b, best};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    auto [a, b, k] = longest_common_substring(s, t);
    cout << a << ' ' << a + k << ' ' << b << ' ' << b + k << '\n';
}
