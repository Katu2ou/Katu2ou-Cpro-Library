/*
  <Counting Square-free Integers>
    Möbius 関数を使い，素数の平方で割り切れない正整数を数える．
    小さい平方因子と商が小さい範囲を分ける．時間 O(n^(2/5) log log n)．

    [利用方法]
    count_square_free(n) は区間 [1,n] の無平方数の個数を返す．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/number/count_square_free/counting_squarefrees.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/counting_squarefrees

    [関数の引数と返り値]
      main() → int  N 以下の平方因子を持たない正整数の個数を出力する．正常終了時は 0．

    suisen
      floor_kth_root(T x, int k) → T  x の k 乗根の床．
      ceil_kth_root(T x, int k) → T  x の k 乗根の天井．
      count_square_free(long long n) → long long  1 以上 n 以下の平方因子を持たない整数の個数．
      quo(int i)（count_square_free 内） → int  添字 i に対応する整数商．
*/

#include <bits/stdc++.h>

// suisen/library/number/count_square_free.hpp
#ifndef SUISEN_COUNT_SQ_FREE
#define SUISEN_COUNT_SQ_FREE

#include <cmath>
#include <cstdint>
#include <vector>

// suisen/library/number/kth_root_round.hpp
#ifndef SUISEN_KTH_ROOT_ROUND
#define SUISEN_KTH_ROOT_ROUND

#include <cmath>
#include <type_traits>

namespace suisen {
    template <typename T, std::enable_if_t<std::is_integral_v<T>, std::nullptr_t> = nullptr>
    T floor_kth_root(T x, int k) {
        if (k == 1 or x == 0 or x == 1) return x;
        if (k == 2) return ::sqrtl(x);
        if (k >= 64) return 1;
        T res = ::powl(x, ::nextafterl(1 / (long double) k, 0));
        while (::powl(res + 1, k) <= x) ++res;
        return res;
    }
    template <typename T, std::enable_if_t<std::is_integral_v<T>, std::nullptr_t> = nullptr>
    T ceil_kth_root(T x, int k) {
        T res = floor_kth_root(x, k);
        res += ::powl(res, k) < x;
        return res;
    }
} // namespace suisen

#endif // SUISEN_KTH_ROOT_ROUND

namespace suisen {
    // O(n^(2/5) log log n)
    long long count_square_free(long long n) {
        if (n <= 0) return 0;
        if (n <= 3) return n;

        const int I = std::min<int>(floor_kth_root(n, 5) * 2, floor_kth_root(n / 4, 3));
        // NOTE. floor(sqrt(n/i)) = floor(sqrt(floor(n/i)))
        const int D = ::sqrtl(n / I);

        uint64_t ans = 0;

        std::vector<int> mobius(D + 1);
        mobius[1] = 1;
        std::vector<int8_t> sieve(D + 1, 1);
        for (int p = 2; p <= D; ++p) if (sieve[p]) {
            if (const int vmax = D / p; vmax < p) { // <==> p * p > D, so the sieve is complete.
                for (int v = vmax; v; --v) if (mobius[v]) mobius[v * p] = -mobius[v];
            } else {
                for (int v = vmax; v >= p; --v) {
                    if (mobius[v]) mobius[v * p] = -mobius[v];
                    sieve[v * p] = false;
                }
                for (int v = p - 1; v; --v) if (mobius[v]) mobius[v * p] = -mobius[v];
            }
        }

        for (int i = 1; i <= D; ++i) if (mobius[i]) ans += mobius[i] * (n / (1LL * i * i));

        auto& mertens = mobius;
        for (int i = 1; i <= D; ++i) mertens[i] += mertens[i - 1];

        std::vector<int> mertens_large(I + 1);
        for (int i = I - 1; i >= 1; --i) {
            const int xi = ::sqrtl(n / i);
            const int h = ::sqrt(xi), quo_num = 2 * h - (h == xi / h);
            auto quo = [xi, h, quo_num](int i) -> int {
                return i < h ? i + 1 : double(xi) / (2 * h - (quo_num & 1) - i);
            };
            long long sum = 1;
            for (int t = 1, l = 1; t < quo_num; ++t) {
                int r = quo(t), q = quo(quo_num - t - 1);
                sum -= 1LL * (r - l) * (q <= D ? mertens[q] : mertens_large[i * r * r]);
                l = r;
            }
            ans += (mertens_large[i] = sum);
        }
        return ans - 1LL * (I - 1) * mertens[D];
    }
} // namespace suisen

#endif // SUISEN_COUNT_SQ_FREE

#include <iostream>

int main() {
    long long n;
    std::cin >> n;
    std::cout << suisen::count_square_free(n) << std::endl;
}
