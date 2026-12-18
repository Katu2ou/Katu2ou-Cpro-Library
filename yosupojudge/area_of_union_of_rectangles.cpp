/*
  <Area of Union of Rectangles>
    長方形の左右端をイベントとして走査し，被覆中の y 区間長と次のイベントまでの幅の積を足す．
    面積は 64 bit 整数．重なりは 1 回だけ数える．

    [利用方法]
    長方形の各辺を座標で指定する．区間は半開区間として扱う．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/algorithm/area_of_union_of_rectangles/area_of_union_of_rectangles.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/area_of_union_of_rectangles

    [関数の引数と返り値]
      main() → int  長方形の和集合の面積を出力する．正常終了時は 0．

    lazy_segtree::lazy_segtree
      lazy_segtree()  既定の初期状態を作る．
      lazy_segtree(int n)  長さ n の配列を単位元で初期化する．
      lazy_segtree(const vector<S>& v)  配列 v を初期値として木を構築する．
      set(int p, S x) → void  位置 p の値を x に置き換える．
      get(int p) → S  位置 p の現在値．
      prod(int l, int r) → S  [l,r) を左から結合した値．空なら単位元．
      all_prod() → S  配列全体の積．
      apply(int p, F f) → void  位置 p または [l,r) の各要素に作用 f を適用する．
      apply(int l, int r, F f) → void  位置 p または [l,r) の各要素に作用 f を適用する．
      max_right(int l) → int  l を固定し，区間積が単調な判定関数を満たす最大の右端 r．
      max_right(int l, G g) → int  l を固定し，区間積が単調な判定関数を満たす最大の右端 r．
      min_left(int r) → int  r を固定し，区間積が単調な判定関数を満たす最小の左端 l．
      min_left(int r, G g) → int  r を固定し，区間積が単調な判定関数を満たす最小の左端 l．
      update(int k) → void  節点 k の値を左右の子から再計算する．
      all_apply(int k, F f) → void  節点 k の区間全体に f を反映し遅延作用も合成する．
      push(int k) → void  節点 k の遅延作用を両方の子に伝える．

    suisen::internal::area_of_union_of_rectangles
      op(S<T> x, S<T> y) → S<T>  被覆数の最小値と，その値を取る区間の全長を結合した組．
      e() → S<T>  空区間に対する集約の単位元．
      mapping(int f, S<T> x) → S<T>  区間情報 x の被覆数に f を足した結果．
      composition(int f, int g) → int  被覆数の変化量 f,g の和．
      id() → int  被覆数を変えない 0．

    suisen
      area_of_union_of_rectangles(const vector<tuple<T, T, T, T>>& rects) → T  長方形列 rects の和集合の面積．

    atcoder::internal
      bit_ceil(unsigned int n) → unsigned int  n 以上の最小の 2 べき．
      countr_zero(unsigned int n) → int  非零整数の下位から連続する 0 の個数．
      countr_zero_constexpr(unsigned int n) → int  非零整数の下位から連続する 0 の個数．
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/algorithm/area_of_union_of_rectangles.hpp
#ifndef SUISEN_AREA_OF_UNION_OF_RECTANGLES
#define SUISEN_AREA_OF_UNION_OF_RECTANGLES

#include <limits>
#include <tuple>
#include <vector>

// acl/atcoder/lazysegtree

// acl/atcoder/lazysegtree.hpp
#ifndef ATCODER_LAZYSEGTREE_HPP
#define ATCODER_LAZYSEGTREE_HPP 1

#include <algorithm>
#include <cassert>
#include <functional>
#include <vector>

// acl/atcoder/internal_bit

// acl/atcoder/internal_bit.hpp
#ifndef ATCODER_INTERNAL_BITOP_HPP
#define ATCODER_INTERNAL_BITOP_HPP 1

#ifdef _MSC_VER
#include <intrin.h>
#endif

#if __cplusplus >= 202002L
#include <bit>
#endif

namespace atcoder {

namespace internal {

#if __cplusplus >= 202002L

using std::bit_ceil;

#else

// @return same with std::bit::bit_ceil
unsigned int bit_ceil(unsigned int n) {
    unsigned int x = 1;
    while (x < (unsigned int)(n)) x *= 2;
    return x;
}

#endif

// @param n `1 <= n`
// @return same with std::bit::countr_zero
int countr_zero(unsigned int n) {
#ifdef _MSC_VER
    unsigned long index;
    _BitScanForward(&index, n);
    return index;
#else
    return __builtin_ctz(n);
#endif
}

// @param n `1 <= n`
// @return same with std::bit::countr_zero
constexpr int countr_zero_constexpr(unsigned int n) {
    int x = 0;
    while (!(n & (1 << x))) x++;
    return x;
}

}  // namespace internal

}  // namespace atcoder

#endif  // ATCODER_INTERNAL_BITOP_HPP

namespace atcoder {

#if __cplusplus >= 201703L

template <class S,
          auto op,
          auto e,
          class F,
          auto mapping,
          auto composition,
          auto id>
struct lazy_segtree {
    static_assert(std::is_convertible_v<decltype(op), std::function<S(S, S)>>,
                  "op must work as S(S, S)");
    static_assert(std::is_convertible_v<decltype(e), std::function<S()>>,
                  "e must work as S()");
    static_assert(
        std::is_convertible_v<decltype(mapping), std::function<S(F, S)>>,
        "mapping must work as S(F, S)");
    static_assert(
        std::is_convertible_v<decltype(composition), std::function<F(F, F)>>,
        "composition must work as F(F, F)");
    static_assert(std::is_convertible_v<decltype(id), std::function<F()>>,
                  "id must work as F()");

#else

template <class S,
          S (*op)(S, S),
          S (*e)(),
          class F,
          S (*mapping)(F, S),
          F (*composition)(F, F),
          F (*id)()>
struct lazy_segtree {

#endif

  public:
    lazy_segtree() : lazy_segtree(0) {}
    explicit lazy_segtree(int n) : lazy_segtree(std::vector<S>(n, e())) {}
    explicit lazy_segtree(const std::vector<S>& v) : _n(int(v.size())) {
        size = (int)internal::bit_ceil((unsigned int)(_n));
        log = internal::countr_zero((unsigned int)size);
        d = std::vector<S>(2 * size, e());
        lz = std::vector<F>(size, id());
        for (int i = 0; i < _n; i++) d[size + i] = v[i];
        for (int i = size - 1; i >= 1; i--) {
            update(i);
        }
    }

    void set(int p, S x) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        d[p] = x;
        for (int i = 1; i <= log; i++) update(p >> i);
    }

    S get(int p) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        return d[p];
    }

    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return e();

        l += size;
        r += size;

        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }

        S sml = e(), smr = e();
        while (l < r) {
            if (l & 1) sml = op(sml, d[l++]);
            if (r & 1) smr = op(d[--r], smr);
            l >>= 1;
            r >>= 1;
        }

        return op(sml, smr);
    }

    S all_prod() { return d[1]; }

    void apply(int p, F f) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        d[p] = mapping(f, d[p]);
        for (int i = 1; i <= log; i++) update(p >> i);
    }
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return;

        l += size;
        r += size;

        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }

        {
            int l2 = l, r2 = r;
            while (l < r) {
                if (l & 1) all_apply(l++, f);
                if (r & 1) all_apply(--r, f);
                l >>= 1;
                r >>= 1;
            }
            l = l2;
            r = r2;
        }

        for (int i = 1; i <= log; i++) {
            if (((l >> i) << i) != l) update(l >> i);
            if (((r >> i) << i) != r) update((r - 1) >> i);
        }
    }

    template <bool (*g)(S)> int max_right(int l) {
        return max_right(l, [](S x) { return g(x); });
    }
    template <class G> int max_right(int l, G g) {
        assert(0 <= l && l <= _n);
        assert(g(e()));
        if (l == _n) return _n;
        l += size;
        for (int i = log; i >= 1; i--) push(l >> i);
        S sm = e();
        do {
            while (l % 2 == 0) l >>= 1;
            if (!g(op(sm, d[l]))) {
                while (l < size) {
                    push(l);
                    l = (2 * l);
                    if (g(op(sm, d[l]))) {
                        sm = op(sm, d[l]);
                        l++;
                    }
                }
                return l - size;
            }
            sm = op(sm, d[l]);
            l++;
        } while ((l & -l) != l);
        return _n;
    }

    template <bool (*g)(S)> int min_left(int r) {
        return min_left(r, [](S x) { return g(x); });
    }
    template <class G> int min_left(int r, G g) {
        assert(0 <= r && r <= _n);
        assert(g(e()));
        if (r == 0) return 0;
        r += size;
        for (int i = log; i >= 1; i--) push((r - 1) >> i);
        S sm = e();
        do {
            r--;
            while (r > 1 && (r % 2)) r >>= 1;
            if (!g(op(d[r], sm))) {
                while (r < size) {
                    push(r);
                    r = (2 * r + 1);
                    if (g(op(d[r], sm))) {
                        sm = op(d[r], sm);
                        r--;
                    }
                }
                return r + 1 - size;
            }
            sm = op(d[r], sm);
        } while ((r & -r) != r);
        return 0;
    }

  private:
    int _n, size, log;
    std::vector<S> d;
    std::vector<F> lz;

    void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
    void all_apply(int k, F f) {
        d[k] = mapping(f, d[k]);
        if (k < size) lz[k] = composition(f, lz[k]);
    }
    void push(int k) {
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = id();
    }
};

}  // namespace atcoder

#endif  // ATCODER_LAZYSEGTREE_HPP

namespace suisen {
    namespace internal::area_of_union_of_rectangles {
        constexpr int inf = std::numeric_limits<int>::max() / 2;

        template <typename T> struct S {
            int min_cnt;
            T len;
        };
        template <typename T> S<T> op(S<T> x, S<T> y) {
            if (x.min_cnt < y.min_cnt) return x;
            else if (x.min_cnt > y.min_cnt) return y;
            else return { x.min_cnt, x.len + y.len };
        }
        template <typename T> S<T> e() { return { inf , 0 }; }
        template <typename T> S<T> mapping(int f, S<T> x) { return { x.min_cnt + f, x.len }; }
        int composition(int f, int g) { return f + g; }
        int id() { return 0; }
    }

    /**
     * @brief Calculates area of union of rectangles in O(NlogN) time.
     * @tparam T type of coordinates
     * @param rects vector of { l, r, d, u }.
     * @return area of union of rectangles
     */
    template <typename T>
    T area_of_union_of_rectangles(const std::vector<std::tuple<T, T, T, T>> &rects) {
        if (rects.empty()) return T{0};

        using namespace internal::area_of_union_of_rectangles;

        const int k = rects.size();

        std::vector<std::tuple<T, T, T, bool>> event;
        event.reserve(2 * k);

        std::vector<T> ys;
        ys.reserve(2 * k);

        for (const auto &[l, r, d, u] : rects) {
            event.emplace_back(l, d, u, true);
            event.emplace_back(r, d, u, false);
            ys.push_back(d), ys.push_back(u);
        }
        std::sort(event.begin(), event.end(), [](const auto& e1, const auto &e2) { return std::get<0>(e1) < std::get<0>(e2); });
        std::sort(ys.begin(), ys.end()), ys.erase(std::unique(ys.begin(), ys.end()), ys.end());

        const int m = ys.size();

        std::vector<S<T>> init(m - 1);
        for (int i = 0; i < m - 1; ++i) {
            init[i] = { 0, ys[i + 1] - ys[i] };
        }
        atcoder::lazy_segtree<S<T>, op<T>, e<T>, int, mapping<T>, composition, id> seg(init);

        T ans = 0;
        T lx = std::get<0>(event.front());
        for (int i = 0; lx != std::get<0>(event.back());) {
            for (;; ++i) {
                auto [xi, d, u, b] = event[i];
                if (xi != lx) break;
                int ly = std::lower_bound(ys.begin(), ys.end(), d) - ys.begin();
                int ry = std::lower_bound(ys.begin(), ys.end(), u) - ys.begin();
                seg.apply(ly, ry, b ? +1 : -1);
            }
            T rx = std::get<0>(event[i]);
            auto [min_cnt, len] = seg.all_prod();
            ans += (rx - lx) * (ys.back() - ys.front() - (min_cnt == 0 ? len : T{0}));
            lx = rx;
        }
        return ans;
    }
} // namespace suisen

#endif // SUISEN_AREA_OF_UNION_OF_RECTANGLES

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<std::tuple<long long, long long, long long, long long>> rects(n);
    for (auto &[l, r, d, u] : rects) {
        std::cin >> l >> d >> r >> u;
    }

    std::cout << suisen::area_of_union_of_rectangles(rects) << std::endl;

    return 0;
}
