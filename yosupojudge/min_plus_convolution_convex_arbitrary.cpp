/*
  <Min Plus Convolution (Convex and Arbitrary)>
    第 1 列が凸な場合の min-plus 畳み込み．各 k について i+j=k を満たす a[i]+b[j] の最小値を返す．

    [利用方法]
    凸性により最小位置が単調に動くことを利用する．第 2 列は任意．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/convolution/min_plus_convolution/min_plus_convolution_convex_arbitrary.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary

    [関数の引数と返り値]
      main() → int  凸列と任意列の min-plus 畳み込みを出力する．正常終了時は 0．

    suisen
      monotone_minima(size_t n, size_t m, const Compare& compare) → vector<int>
        行内の 2 列を比べる compare を使い，n 行 m 列の各行の最小列番号を求めた列．
      rec(auto rec, size_t u, size_t d, size_t l, size_t r)（monotone_minima 内） → void
        行区間 [u,d) の最小列を候補 [l,r) から探して記録する．
      monotone_minima(size_t n, size_t m, const Matrix& matrix) → vector<int>
        最小位置が広義単調増加な n 行 m 列の行列の各行の最小列番号．
      min_plus_convolution_convex_convex(const vector<T>& a, const vector<T>& b) → vector<T>
        凸列 a,b に対し i+j=k ごとに a[i]+b[j] の最小値を並べた列．
      min_plus_convolution_convex_arbitrary(const vector<T>& a, const vector<T>& b) → vector<T>
        凸列 a と任意列 b に対し i+j=k ごとの a[i]+b[j] の最小値を並べた列．
*/

#include <bits/stdc++.h>

// suisen/library/convolution/min_plus_convolution.hpp
#ifndef SUISEN_MIN_PLUS_CONVOLUTION
#define SUISEN_MIN_PLUS_CONVOLUTION

#include <cassert>
#include <cstddef>
#include <limits>
#include <vector>

// suisen/library/algorithm/monotone_minima.hpp
#ifndef SUISEN_MONOTONE_MINIMA
#define SUISEN_MONOTONE_MINIMA

#include <cassert>
#include <cstddef>
#include <vector>

namespace suisen {
    /**
     * @param n # rows
     * @param m # cols
     * @param compare (row, col1, col2 (> col1)) -> bool (= A(row, col1) <= A(row, col2))
     * @return std::vector<int> res s.t. res[i] = argmin_j f(i,j)
     */
    template <typename Compare, std::enable_if_t<std::is_invocable_r_v<bool, Compare, size_t, size_t, size_t>, std::nullptr_t> = nullptr>
    std::vector<int> monotone_minima(size_t n, size_t m, const Compare &compare) {
        std::vector<int> res(n);
        auto rec = [&](auto rec, size_t u, size_t d, size_t l, size_t r) -> void {
            if (u == d) return;
            assert(l < r);
            const size_t row = (u + d) >> 1;
            size_t argmin = l;
            for (size_t col = l + 1; col < r; ++col) if (not compare(row, argmin, col)) argmin = col;
            res[row] = argmin;
            rec(rec, u, row, l, argmin + 1);
            rec(rec, row + 1, d, argmin, r);
        };
        rec(rec, 0, n, 0, m);
        return res;
    }

    /**
     * @param n # rows
     * @param m # cols
     * @param matrix (row, col) -> value
     * @return std::vector<int> res s.t. res[i] = argmin_j f(i,j)
     */
    template <typename Matrix, std::enable_if_t<std::is_invocable_v<Matrix, size_t, size_t>, std::nullptr_t> = nullptr>
    std::vector<int> monotone_minima(size_t n, size_t m, const Matrix &matrix) {
        return monotone_minima(n, m, [&matrix](size_t i, size_t j1, size_t j2) { return matrix(i, j1) <= matrix(i, j2); });
    }
} // namespace suisen

#endif // SUISEN_MONOTONE_MINIMA

namespace suisen {
    template <typename T>
    std::vector<T> min_plus_convolution_convex_convex(const std::vector<T> &a, const std::vector<T> &b) {
        const int n = a.size(), m = b.size();
        assert(n and m);
        // check if convex
        for (int i = 2; i < n; ++i) assert(a[i - 1] - a[i - 2] <= a[i] - a[i - 1]);
        // check if convex
        for (int j = 2; j < m; ++j) assert(b[j - 1] - b[j - 2] <= b[j] - b[j - 1]);

        std::vector<T> c(n + m - 1);
        c[0] = a[0] + b[0];
        for (int k = 0, i = 0; k < n + m - 2; ++k) {
            int j = k - i;
            if (j == m - 1 or (i < n - 1 and a[i + 1] + b[j] < a[i] + b[j + 1])) {
                c[k + 1] = a[++i] + b[j];
            } else {
                c[k + 1] = a[i] + b[++j];
            }
        }
        return c;
    }

    template <typename T>
    std::vector<T> min_plus_convolution_convex_arbitrary(const std::vector<T> &a, const std::vector<T> &b) {
        const int n = a.size(), m = b.size();
        assert(n and m);
        // check if convex
        for (int i = 2; i < n; ++i) assert(a[i - 1] - a[i - 2] <= a[i] - a[i - 1]);

        std::vector<int> argmin = monotone_minima(
            n + m - 1, m,
            [&](int k, int j1, int j2) {
                const int i1 = k - j1, i2 = k - j2;
                // upper right triangle
                if (i2 < 0) return true;
                // lower left triangle
                if (i1 >= n) return false;
                return a[i1] + b[j1] < a[i2] + b[j2];
            }
        );
        std::vector<T> c(n + m - 1);
        for (int k = 0; k < n + m - 1; ++k) {
            const int j = argmin[k], i = k - j;
            c[k] = a[i] + b[j];
        }
        return c;
    }
} // namespace suisen

#endif // SUISEN_MIN_PLUS_CONVOLUTION

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> a(n), b(m);
    for (auto &e : a) std::cin >> e;
    for (auto &e : b) std::cin >> e;

    std::vector<int> c = suisen::min_plus_convolution_convex_arbitrary(a, b);
    for (int i = 0; i < n + m - 1; ++i) {
        std::cout << c[i];
        if (i + 1 != n + m - 1) std::cout << ' ';
    }
    std::cout << '\n';
}
