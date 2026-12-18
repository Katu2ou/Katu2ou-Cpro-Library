/*
  <Min Plus Convolution (Concave and Arbitrary)>
    第 1 列が凹な場合の min-plus 畳み込み．各 k について i+j=k を満たす a[i]+b[j] の最小値を返す．

    [利用方法]
    凹性により得られる単調性を利用して候補を絞る．入力順に 2 つの配列を渡す．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/hitonanode/cplib-cpp/blob/30eca5de7eb8e520cd13d5d7fd23d9edaeebe60e/other_algorithms/test/concave_min_plus_convolution.test.cpp (MIT)
    https://judge.yosupo.jp/problem/min_plus_convolution_concave_arbitrary

    [関数の引数と返り値]
      main() → int  凹列と任意列の min-plus 畳み込みを出力する．正常終了時は 0．
      SMAWK(int N, int M, const function<T(int i, int j)>& weight) → vector<pair<int, T>>
        N 行 M 列の評価関数 weight から各行の (最小列番号, 最小値) を並べた列．
      SMAWKAntiMonotone(int N, int M, const function<T(int i, int j)>& weight) → vector<pair<int, T>>
        N 行 M 列の評価関数 weight から各行の (最小列番号, 最小値) を並べた列．
      concave_max_plus_convolution(const vector<S>& a, const vector<S>& b) → vector<S>
        任意列 a と凹列 b から得る i+j=k ごとの a[i]+b[j] の最大値の列．
      concave_min_plus_convolution(const vector<S>& a, const vector<S>& b) → vector<S>
        任意列 a と凹列 b から得る i+j=k ごとの a[i]+b[j] の最小値の列．main では入力順を入れ替える．
      rec(auto&& self, const vector<int>& js, int ib, int ie, int id)（SMAWK 内） → void
        行と候補列の範囲を分割し該当する行の最小値を更新する．
      is_concave(const vector<S>& u)（concave_max_plus_convolution 内） → bool  列 u の隣接差が広義単調減少か．
      select(int i, int j)（concave_max_plus_convolution 内） → S  行 i，列 j で評価する畳み込みの候補値．
      is_concave(const vector<S>& u)（concave_min_plus_convolution 内） → bool  列 u の隣接差が広義単調減少か．
      is_valid(int i, int j)（concave_min_plus_convolution 内） → bool  第 2 列の添字 i−j が有効か．
      has_valid(int il, int ir, int jl, int jr)（concave_min_plus_convolution 内） → bool
        指定した行・列の範囲に有効な候補があるか．
      rec(auto&& self, int il, int ir, int jl, int jr)（concave_min_plus_convolution 内） → void
        行と候補列の範囲を分割し該当する行の最小値を更新する．
      select(int i, int j)（concave_min_plus_convolution 内） → S  行 i，列 j で評価する畳み込みの候補値．
*/

#include <bits/stdc++.h>

// hit/other_algorithms/smawk.hpp

#include <cassert>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

// SMAWK: finding minima of totally monotone function f(i, j) (0 <= i < N, 0 <= j < M) for each i
// Constraints: every submatrix of f(i, j) is monotone (= totally monotone).
// Complexity: O(N + M)
// Reference:
// https://topcoder-g-hatena-ne-jp.jag-icpc.org/spaghetti_source/20120923/1348327542.html
// http://web.cs.unlv.edu/larmore/Courses/CSC477/monge.pdf
// Verify: https://codeforces.com/contest/1423/submission/98368491
template <class T>
std::vector<std::pair<int, T>> SMAWK(int N, int M, const std::function<T(int i, int j)> &weight) {
    std::vector<std::pair<int, T>> minima(N);

    auto rec = [&](auto &&self, const std::vector<int> &js, int ib, int ie, int id) {
        if (ib > ie) return;
        std::vector<int> js2;
        int i = ib;
        for (int j : js) {
            while (!js2.empty() and weight(i, js2.back()) >= weight(i, j)) js2.pop_back(), i -= id;
            if (int(js2.size()) != (ie - ib) / id) js2.push_back(j), i += id;
        }
        self(self, js2, ib + id, ie, id * 2);

        for (int i = ib, q = 0; i <= ie; i += id * 2) {
            const int jt = (i + id <= ie ? minima[i + id].first : js.back());
            T fm = 0;
            bool init = true;
            for (; q < int(js.size()); ++q) {
                const T fq = weight(i, js[q]);
                if (init or fm > fq) fm = fq, minima[i] = std::make_pair(js[q], fq);
                init = false;
                if (js[q] == jt) break;
            }
        }
    };

    std::vector<int> js(M);
    std::iota(js.begin(), js.end(), 0);
    rec(rec, js, 0, N - 1, 1);

    return minima;
}

// Find minima of totally ANTI-monotone function f(i, j) (0 <= i < N, 0 <= j < M) for each i
// Constraints: every submatrix of f(i, j) is anti-monotone.
// Complexity: O(N + M)
template <class T>
std::vector<std::pair<int, T>>
SMAWKAntiMonotone(int N, int M, const std::function<T(int i, int j)> &weight) {
    auto minima = SMAWK<T>(N, M, [&](int i, int j) -> T { return weight(i, M - 1 - j); });
    for (auto &p : minima) p.first = M - 1 - p.first;
    return minima;
}

// Concave max-plus convolution
// **b MUST BE CONCAVE**
// Complexity: O(n + m)
// Verify: https://www.codechef.com/problems/MAXPREFFLIP
template <class S, S INF>
std::vector<S> concave_max_plus_convolution(const std::vector<S> &a, const std::vector<S> &b) {
    const int n = a.size(), m = b.size();

    auto is_concave = [&](const std::vector<S> &u) -> bool {
        for (int i = 1; i + 1 < int(u.size()); ++i) {
            if (u[i - 1] + u[i + 1] > u[i] + u[i]) return false;
        }
        return true;
    };
    assert(is_concave(b));

    auto select = [&](int i, int j) -> S {
        int aidx = j, bidx = i - j;
        if (bidx < 0 or bidx >= m or aidx >= n) return INF;
        return -(a[aidx] + b[bidx]);
    };
    const auto minima = SMAWK<S>(n + m - 1, n, select);
    std::vector<S> ret;
    for (auto x : minima) ret.push_back(-x.second);
    return ret;
}

// Concave min-plus convolution
// **b MUST BE CONCAVE**
// Complexity: O((n + m)log(n + m))
template <class S>
std::vector<S> concave_min_plus_convolution(const std::vector<S> &a, const std::vector<S> &b) {
    const int n = a.size(), m = b.size();

    auto is_concave = [&](const std::vector<S> &u) -> bool {
        for (int i = 1; i + 1 < int(u.size()); ++i) {
            if (u[i - 1] + u[i + 1] > u[i] + u[i]) return false;
        }
        return true;
    };
    assert(is_concave(b));

    std::vector<S> ret(n + m - 1);
    std::vector<int> argmin(n + m - 1, -1);

    // mat[i][j] = a[j] + b[i - j]
    auto is_valid = [&](int i, int j) { return 0 <= i - j and i - j < m; };
    auto has_valid = [&](int il, int ir, int jl, int jr) {
        if (il >= ir or jl >= jr) return false;
        return is_valid(il, jl) or is_valid(il, jr - 1) or is_valid(ir - 1, jl) or
               is_valid(ir - 1, jr - 1);
    };

    auto rec = [&](auto &&self, int il, int ir, int jl, int jr) -> void {
        if (!has_valid(il, ir, jl, jr)) return;

        if (is_valid(il, jr - 1) and is_valid(ir - 1, jl)) {
            auto select = [&](int i, int j) -> S { return a[j + jl] + b[(i + il) - (j + jl)]; };
            const auto res = SMAWKAntiMonotone<S>(ir - il, jr - jl, select);
            for (int idx = 0; idx < ir - il; ++idx) {
                const int i = il + idx;
                if (argmin[i] == -1 or res[idx].second < ret[i]) {
                    ret[i] = res[idx].second;
                    argmin[i] = res[idx].first + jl;
                }
            }
        } else {
            if (const int di = ir - il, dj = jr - jl; di > dj) {
                const int im = (il + ir) / 2;
                self(self, il, im, jl, jr);
                self(self, im, ir, jl, jr);
            } else {
                const int jm = (jl + jr) / 2;
                self(self, il, ir, jl, jm);
                self(self, il, ir, jm, jr);
            }
        }
    };

    rec(rec, 0, n + m - 1, 0, n);

    return ret;
    // return argmin;  // If you want argmin (0 <= argmin[idx] < len(a))
}

#include <iostream>
#include <vector>
using namespace std;

int main() {
    cin.tie(nullptr), ios::sync_with_stdio(false);

    int N, M;
    cin >> N >> M;
    vector<int> A(N), B(M);
    for (auto &a : A) cin >> a;
    for (auto &b : B) cin >> b;

    vector<int> ret = concave_min_plus_convolution<int>(B, A);

    for (int i = 0; i < N + M - 1; ++i) cout << ret[i] << " \n"[i + 1 == N + M - 1];
}

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/
