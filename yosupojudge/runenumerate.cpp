/*
  <Run Enumerate>
    これ以上左右に延ばせない周期的な部分文字列を，最小周期ごとに列挙する．

    [利用方法]
    run_enumerate(s) の各結果を (周期,左端,右端) の順で出力する．区間は半開区間．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/string/run_enumerate/runenumerate.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/runenumerate

    [関数の引数と返り値]
      main() → int  連の個数と各連の周期・範囲を出力する．正常終了時は 0．

    suisen::Run
      Run()  既定の初期状態を作る．
      Run(int period, int l, int r)  周期 period と半開区間 [l,r) を組にして保持する．
      operator< / operator> / operator<= / operator>= / operator== / operator!=(const Run& r1, const Run& r2) → bool
        左右の値を比較した真偽値．

    suisen
      run_enumerate(Container& s, typename Container::value_type sentinel = numeric_limits<typename Container::value_type>::min()) → vector<Run>
        番兵 sentinel を利用して列挙した列 s の全ての連．
      div_conq(auto div_conq, int l, int r)（run_enumerate 内） → vector<Run>  [l,r) を二分して境界をまたぐ連を探す．
      add_ans(Run&& run)（run_enumerate 内） → void  候補 run を結果に登録する．

    atcoder::internal
      sa_naive(const vector<int>& s) → vector<int>  接尾辞を直接比較して作る接尾辞配列．
      sa_doubling(const vector<int>& s) → vector<int>  比較長を倍にしながら作る接尾辞配列．
      cmp(int x, int y)（sa_doubling 内） → bool  接尾辞の先頭と後半の順位を使った比較結果．
      sa_is(const vector<int>& s, int upper) → vector<int>  文字値が 0 から upper の列 s の接尾辞配列．
      induce(const vector<int>& lms)（sa_is 内） → void  LMS 位置の順から他の接尾辞の順を誘導し sa に書き込む．

    atcoder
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
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/string/run_enumerate.hpp
#ifndef SUISEN_RUN_ENUMERATE
#define SUISEN_RUN_ENUMERATE

#include <limits>
#include <tuple>

// acl/atcoder/string

// acl/atcoder/string.hpp
#ifndef ATCODER_STRING_HPP
#define ATCODER_STRING_HPP 1

#include <algorithm>
#include <cassert>
#include <numeric>
#include <string>
#include <vector>

namespace atcoder {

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
    assert(s.size() == sa.size());
    int n = int(s.size());
    assert(n >= 1);
    std::vector<int> rnk(n);
    for (int i = 0; i < n; i++) {
        assert(0 <= sa[i] && sa[i] < n);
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

}  // namespace atcoder

#endif  // ATCODER_STRING_HPP

namespace suisen {
    struct Run {
        int period;
        int l, r;
        Run() = default;
        Run(int period, int l, int r) : period(period), l(l), r(r) {}
        friend bool operator<(const Run& r1, const Run& r2) {
            return r1.period != r2.period ? r1.period < r2.period : r1.l != r2.l ? r1.l < r2.l : r1.r < r2.r;
        }
        friend bool operator>(const Run& r1, const Run& r2) { return r2 < r1; }
        friend bool operator<=(const Run& r1, const Run& r2) { return not (r2 < r1); }
        friend bool operator>=(const Run& r1, const Run& r2) { return not (r1 < r2); }
        friend bool operator==(const Run& r1, const Run& r2) { return r1.period == r2.period and r1.l == r2.l and r1.r == r2.r; }
        friend bool operator!=(const Run& r1, const Run& r2) { return not (r1 == r2); }
    };

    template <typename Container, typename = std::void_t<typename Container::value_type>>
    std::vector<Run> run_enumerate(Container& s, typename Container::value_type sentinel = std::numeric_limits<typename Container::value_type>::min()) {
        for (auto& e : s) assert(e != sentinel);

        std::vector<Run> glob_result;

        using T = typename Container::value_type;
        auto div_conq = [&](auto div_conq, int l, int r) -> std::vector<Run> {
            if (r - l <= 1) return {};

            const int m = (l + r) >> 1;
            std::vector<Run> run_l = div_conq(div_conq, l, m);
            std::vector<Run> run_r = div_conq(div_conq, m, r);

            std::vector<T> rl;
            std::copy(std::begin(s) + m, std::begin(s) + r, std::back_inserter(rl));
            rl.push_back(sentinel);
            std::copy(std::begin(s) + l, std::begin(s) + m, std::back_inserter(rl));
            std::vector<int> z_rl = atcoder::z_algorithm(rl);

            std::reverse(std::begin(rl), std::end(rl));
            std::vector<int> z_rl_rev = atcoder::z_algorithm(rl);

            const int siz = rl.size();

            std::vector<Run> result;

            auto add_ans = [&](Run&& run) { (run.l == l or run.r == r ? result : glob_result).emplace_back(std::move(run)); };

            const int len_l = m - l, len_r = r - m;
            std::vector<Run> run_m(len_r / 2 + 1);
            for (auto& run : run_r) {
                if (run.l != m) {
                    add_ans(std::move(run));
                    continue;
                }
                run_m[run.period] = std::move(run);
            }
            for (auto& run : run_l) {
                if (run.r != m) {
                    add_ans(std::move(run));
                    continue;
                }
                const int period = run.period;
                if (z_rl[siz - period] == period) {
                    if (run_m[period].period) {
                        run.r = run_m[period].r;
                        run_m[period] = Run{};
                        add_ans(std::move(run));
                    } else {
                        run.r = m + period + z_rl[period];
                        add_ans(std::move(run));
                    }
                } else {
                    run.r = m + z_rl[siz - period];
                    add_ans(std::move(run));
                }
            }
            for (auto& run : run_m) if (run.period) {
                const int period = run.period;
                if (z_rl[siz - period] == period) {
                    if (2 * period <= len_l and z_rl[siz - 2 * period] >= period) continue;
                    run.l = m - period - z_rl_rev[period];
                    add_ans(std::move(run));
                } else {
                    run.l = m - z_rl_rev[siz - period];
                    add_ans(std::move(run));
                }
            }

            for (int period = 1; period <= len_l; ++period) {
                bool skip_r = 2 * period <= len_r and z_rl[period] >= period;
                bool skip_l = 2 * period <= len_l and z_rl[siz - 2 * period] >= period;
                if (z_rl[siz - period] == period) {
                    if (skip_l or skip_r) continue;

                    const int beg_pos = m - period - z_rl_rev[period];
                    const int end_pos = m + period + z_rl[period];
                    add_ans(Run{ period, beg_pos, end_pos });
                } else {
                    if (not skip_r) {
                        const int beg_pos = m - z_rl_rev[siz - period];
                        const int end_pos = m + period + z_rl[period];
                        if (end_pos - beg_pos >= 2 * period) {
                            add_ans(Run{ period, beg_pos, end_pos });
                        }
                    }
                    if (not skip_l) {
                        const int beg_pos = m - period - z_rl_rev[period];
                        const int end_pos = m + z_rl[siz - period];
                        if (end_pos - beg_pos >= 2 * period) {
                            add_ans(Run{ period, beg_pos, end_pos });
                        }
                    }
                }
            }
            return result;
        };
        const int n = s.size();
        std::vector<std::tuple<int, int, int>> runs;
        for (Run& run : div_conq(div_conq, 0, n)) {
            runs.emplace_back(run.l, run.r, run.period);
        }
        for (Run& run : glob_result) {
            runs.emplace_back(run.l, run.r, run.period);
        }
        std::sort(std::begin(runs), std::end(runs));
        runs.erase(
            std::unique(
                std::begin(runs), std::end(runs),
                [](auto& r1, auto& r2) {
                    return std::get<0>(r1) == std::get<0>(r2) and std::get<1>(r1) == std::get<1>(r2);
                }
            ), std::end(runs)
                    );
        std::vector<Run> res;
        for (auto& [l, r, t] : runs) res.emplace_back(t, l, r);
        return res;
    }
} // namespace suisen

#endif // SUISEN_RUN_ENUMERATE

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;

    auto runs = suisen::run_enumerate(s);
    std::sort(std::begin(runs), std::end(runs));

    std::cout << runs.size() << '\n';
    for (const auto &run : runs) {
        std::cout << run.period << ' ' << run.l << ' ' << run.r << '\n';
    }

    return 0;
}
