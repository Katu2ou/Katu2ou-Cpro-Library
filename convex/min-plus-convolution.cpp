/*
  <Min-plus convolution | 任意列 × 任意列>
    c[k] = min_{i+j=k} (a[i] + b[j]) を k = 0,...,n+m-2 について求める．
    負数・重複可．凸性や単調性は不要．片方が空なら空を返す．

    [使い方] C++17 以上（GCC / Clang）．同じ型の整数列を渡す．larsch.cpp に依存する．
      std::vector<int> a{4, -1, 3, 0}, b{2, 7, -2};
      auto c = min_plus_convolution(a, b);  // {6, 1, 2, -3, 1, -2}
      auto d = min_plus_convolution<long long>(a, b);  // 足す前に long long へ拡張
      戻り値の要素型は既定で入力と同じ．すべての入力値と候補和が収まる型を使う．
      long long 同士の和が溢れる場合は <__int128> を指定する．INF も通常の数値として扱う．
      n + m - 1 は int に収める．

    [計算量] 一般の最悪時間 O(nm)，空間 O(n+m)．
      片方が凸（隣接差が広義単調増加）なら O(n+m) 時間．
      左から凸な区間に貪欲に分割し，区間数がそれぞれ p, q のとき
      O(n+m+min(pm,qn)) 時間．分割した片方の各区間と他方の列を畳み込み，
      結果を元の位置だけずらして最小値を取る．短い区間は直接計算する．

    [仕組み] 長さ h の凸な区間 u と任意列 v に対して A[k][j] = u[k-j] + v[j] を考える．
      j が大きい列ほど，k を 1 増やすときの増分が小さいため，この行列は Monge．
      無効な列の大小関係も単調性を保つように定義し，LARSCH で全行の最小値を求める．
    [ローカル検証] tests/convex-test.cpp，tests/min-plus.cpp
*/
#ifndef KATU2OU_MIN_PLUS_CONVOLUTION_CPP
#define KATU2OU_MIN_PLUS_CONVOLUTION_CPP

#ifndef KATU2OU_LARSCH_CPP
#include "larsch.cpp"
#endif
#include <cassert>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

template <class Result = void, class T>
auto min_plus_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    using S = std::conditional_t<std::is_void_v<Result>, T, Result>;
    static_assert(std::numeric_limits<T>::is_integer && std::numeric_limits<S>::is_integer);
    if (a.empty() || b.empty()) return std::vector<S>{};
    assert(a.size() + b.size() - 1 <= std::numeric_limits<int>::max());
    std::vector<S> c(a.size() + b.size() - 1, std::numeric_limits<S>::max());

    // 切れ目をまたぐ差分は使わない．差の符号を先に調べ，絶対値は符号なしで取る．
    // これにより最小値から最大値までの差も溢れずに比較できる．
    auto partition = [](const std::vector<T>& x) {
        using U = unsigned __int128;
        static_assert(sizeof(T) <= sizeof(U));
        std::vector<int> cuts{0};
        for (int i = 2; i < int(x.size()); ++i) {
            if (i - cuts.back() < 2) continue;
            const T p = x[i-2], q = x[i-1], r = x[i];
            // r - q >= q - p
            const bool convex = q >= p ? r >= q && U(r) - U(q) >= U(q) - U(p)
                                       : r >= q || U(q) - U(r) <= U(p) - U(q);
            if (!convex) cuts.push_back(i);
        }
        cuts.push_back(int(x.size()));
        return cuts;
    };
    const auto ca = partition(a), cb = partition(b);
    const bool swap_inputs = (ca.size() - 1) * b.size() > (cb.size() - 1) * a.size();
    const auto& u = swap_inputs ? b : a;
    const auto& v = swap_inputs ? a : b;
    const auto& cuts = swap_inputs ? cb : ca;
    const int m = int(v.size());

    for (int t = 1; t < int(cuts.size()); ++t) {
        const int l = cuts[t-1], h = cuts[t] - l;
        if (h <= 16 || m <= 16) {
            for (int i = l; i < l + h; ++i) {
                for (int j = 0; j < m; ++j) {
                    const S sum = S(u[i]) + S(v[j]);
                    if (sum < c[i+j]) c[i+j] = sum;
                }
            }
            continue;
        }

        // 候補は 0 <= j <= k．有効な列を最優先し，左にはみ出た列同士は右側を優先．
        // j >= m の列は常に最後に置く．これで無効な領域を含めても totally monotone．
        const int rows = h - 1 + m;
        Larsch solver(rows, [&](int k, int j) -> std::pair<int, S> {
            if (j >= m) return {m, 0};
            if (k - j >= h) return {m - j, 0};
            return {0, S(u[l + (k - j)]) + S(v[j])};
        });
        for (int k = 0; k < rows; ++k) {
            const int j = solver.get_argmin();
            assert(j < m && k - j < h);
            const S sum = S(u[l + (k - j)]) + S(v[j]);
            if (sum < c[l+k]) c[l+k] = sum;
        }
    }
    return c;
}

#endif
