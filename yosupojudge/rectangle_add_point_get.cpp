/*
  <Rectangle Add Point Get>
    長方形への加算と点の値の問い合わせを処理する．

    [利用方法]
    OfflineRectangleAddPointGet に入力順で要求を登録し，点取得に対する答えを順に出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/datastructure/fenwick_tree/offline_rectangle_add_point_get/rectangle_add_point_get.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/rectangle_add_point_get

    [関数の引数と返り値]
      main() → int  長方形加算を反映した各指定点の値を出力する．正常終了時は 0．

    suisen::OfflineRectangleAddPointGet
      add(Index l, Index r, Index d, Index u, T w) → void  半開長方形 [l,r)×[d,u) に w を加える操作を記録する．
      get(Index x, Index y) → void  点 (x,y) の値を求める質問を登録する．
      solve() → vector<T>  登録した全長方形の重みを各登録点で合計した列．点の登録順に返す．
      comp_key(const Key& k1, const Key& k2)（solve 内） → bool  走査イベント k1,k2 の順序比較．
      floor_pow2(int x) → int  x 以下の最大の 2 べき．

    atcoder::fenwick_tree
      fenwick_tree()  既定の初期状態を作る．
      fenwick_tree(int n)  長さ n の配列を全て 0 で初期化する．
      add(int p, T x) → void  添字 p の値に x を加える．
      sum(int l, int r) → T  半開区間 [l,r) の総和．
      sum(int r) → U  [0,r) の和．
*/

#include <bits/stdc++.h>

// suisen/library/datastructure/fenwick_tree/offline_rectangle_add_point_get.hpp
#ifndef SUISEN_OFFLINE_RECT_ADD_POINT_GET
#define SUISEN_OFFLINE_RECT_ADD_POINT_GET

#include <algorithm>
#include <array>
#include <numeric>
#include <vector>

// acl/atcoder/fenwicktree

// acl/atcoder/fenwicktree.hpp
#ifndef ATCODER_FENWICKTREE_HPP
#define ATCODER_FENWICKTREE_HPP 1

#include <cassert>
#include <vector>

// acl/atcoder/internal_type_traits

// acl/atcoder/internal_type_traits.hpp
#ifndef ATCODER_INTERNAL_TYPE_TRAITS_HPP
#define ATCODER_INTERNAL_TYPE_TRAITS_HPP 1

#include <cassert>
#include <numeric>
#include <type_traits>

namespace atcoder {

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

}  // namespace atcoder

#endif  // ATCODER_INTERNAL_TYPE_TRAITS_HPP

namespace atcoder {

// Reference: https://en.wikipedia.org/wiki/Fenwick_tree
template <class T> struct fenwick_tree {
    using U = internal::to_unsigned_t<T>;

  public:
    fenwick_tree() : _n(0) {}
    explicit fenwick_tree(int n) : _n(n), data(n) {}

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

}  // namespace atcoder

#endif  // ATCODER_FENWICKTREE_HPP

namespace suisen {
    template <typename T, typename Index = int>
    struct OfflineRectangleAddPointGet {
    private:
        using Rectangle = std::array<Index, 4>;
        using Point = std::array<Index, 2>;
    public:
        void add(Index l, Index r, Index d, Index u, T w) {
            assert(l <= r and d <= u);
            if (l == r or d == u) return;
            _rects.push_back({ l, r, d, u });
            _weights.push_back(w);
        }
        void get(Index x, Index y) {
            _points.push_back({ x, y });
            _times.push_back(_rects.size());
        }

        std::vector<T> solve() const {
            std::vector<T> ans(_points.size());

            const int rect_num = _rects.size();

            using Key = std::pair<Index, int>;
            constexpr auto comp_key = [](const Key &k1, const Key& k2) { return k1.first < k2.first; };

            /**
             * [---------------------8]
             * [---------4]............[----------12]
             * [---2]......[---6]......[--10]........[----14]
             * [1]...[3]...[5]...[7]...[9]...[11]....[13]....
             *
             * ---------------- rectangles ----------------->
             */

            // Event      (l,d,+w), (l,u,-w), (r,d,-w), (r,u,+w)
            // Index(x)      2i        2i       2i+1      2i+1
            // Index(y)      2i       2i+1       2i       2i+1
            std::vector<Key> es_asc_x(2 * rect_num), es_asc_y(2 * rect_num);
            for (int i = 0; i < rect_num; ++i) {
                es_asc_x[2 * i + 0] = Key{ _rects[i][0], 2 * i + 0 }; // l
                es_asc_x[2 * i + 1] = Key{ _rects[i][1], 2 * i + 1 }; // r
                es_asc_y[2 * i + 0] = Key{ _rects[i][2], 2 * i + 0 }; // d
                es_asc_y[2 * i + 1] = Key{ _rects[i][3], 2 * i + 1 }; // u
            }
            std::vector<std::vector<Key>> ps_asc_x(rect_num), ps_asc_y(rect_num);
            for (int pid = 0; pid < int(_points.size()); ++pid) if (_times[pid]) {
                const int r = floor_pow2(_times[pid]);
                ps_asc_x[r - 1].emplace_back(_points[pid][0], pid); // x
                ps_asc_y[r - 1].emplace_back(_points[pid][1], pid); // y
            }

            std::vector<int> ps_comp_y(_points.size()), es_comp_y(2 * rect_num);

            for (int r = 1; r <= rect_num; ++r) {
                const int w = -r & r, l = r - w;
                for (int t = 1; t < w; t <<= 1) {
                    // Merge Sort
                    // r=8 : {8}  -> {7,8}   -> {5,6,7,8}    -> {1,2,3,4,5,6,7,8}
                    // r=12: {12} -> {11,12} -> {9,10,11,12}
                    auto it_r_x = es_asc_x.begin() + 2 * r, it_m_x = it_r_x - 2 * t, it_l_x = it_m_x - 2 * t;
                    std::inplace_merge(it_l_x, it_m_x, it_r_x, comp_key);
                    auto it_r_y = es_asc_y.begin() + 2 * r, it_m_y = it_r_y - 2 * t, it_l_y = it_m_y - 2 * t;
                    std::inplace_merge(it_l_y, it_m_y, it_r_y, comp_key);
                }

                const int point_num = ps_asc_x[r - 1].size();
                if (point_num == 0) continue;
                if (r == (-r & r)) {
                    std::sort(ps_asc_x[r - 1].begin(), ps_asc_x[r - 1].end(), comp_key);
                    std::sort(ps_asc_y[r - 1].begin(), ps_asc_y[r - 1].end(), comp_key);
                }
                int num_y = 0;
                {
                    std::vector<Key> mixed_asc_y(es_asc_y.begin() + 2 * l, es_asc_y.begin() + 2 * r);
                    const int mid_siz = mixed_asc_y.size(), siz = mid_siz + point_num;
                    mixed_asc_y.reserve(siz);
                    for (const auto& [y, pid] : ps_asc_y[r - 1]) mixed_asc_y.emplace_back(y, ~pid);
                    std::inplace_merge(mixed_asc_y.begin(), mixed_asc_y.begin() + mid_siz, mixed_asc_y.end(), comp_key);
                    for (int t = 0; t < siz; ++t) {
                        const Key pkey = t ? mixed_asc_y[t - 1] : Key{ 0, 0 }, key = mixed_asc_y[t];
                        num_y += t and comp_key(pkey, key) and (pkey.second < 0) and (key.second >= 0);
                        const int i = key.second;
                        (i >= 0 ? es_comp_y[i] : ps_comp_y[~i]) = num_y;
                    }
                    ++num_y;
                }
                atcoder::fenwick_tree<T> ft(num_y);
                for (int j = 0, i = 2 * l; j < point_num; ++j) {
                    const auto &[px, pid] = ps_asc_x[r - 1][j];
                    for (; i < 2 * r; ++i) {
                        const auto &[ex, eid] = es_asc_x[i];
                        if (px < ex) break;
                        const T& w = _weights[eid >> 1];
                        ft.add(es_comp_y[eid & ~1], (eid & 1) ? -w : +w);
                        ft.add(es_comp_y[eid | 1], (eid & 1) ? +w : -w);
                    }
                    ans[pid] += ft.sum(0, ps_comp_y[pid] + 1);
                }
                for (Key &key : ps_asc_x[r - 1]) if (int d = _times[key.second] - r) {
                    ps_asc_x[r + floor_pow2(d) - 1].push_back(std::move(key));
                }
                ps_asc_x[r - 1].clear(), ps_asc_x[r - 1].shrink_to_fit();
                for (Key &key : ps_asc_y[r - 1]) if (int d = _times[key.second] - r) {
                    ps_asc_y[r + floor_pow2(d) - 1].push_back(std::move(key));
                }
                ps_asc_y[r - 1].clear(), ps_asc_y[r - 1].shrink_to_fit();
            }
            return ans;
        }
    private:
        std::vector<Rectangle> _rects{};
        std::vector<T> _weights{};
        std::vector<Point> _points{};
        std::vector<int> _times{};

        static int floor_pow2(int x) { return 1 << (31 - __builtin_clz(x)); }
    };
} // namespace suisen

#endif // SUISEN_OFFLINE_RECT_ADD_POINT_GET

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;

    suisen::OfflineRectangleAddPointGet<long long> processor;

    for (int i = 0; i < n; ++i) {
        int l, d, r, u, w;
        std::cin >> l >> d >> r >> u >> w;
        processor.add(l, r, d, u, w);
    }
    for (int i = 0; i < q; ++i) {
        int query_type;
        std::cin >> query_type;
        if (query_type == 0) {
            int l, d, r, u, w;
            std::cin >> l >> d >> r >> u >> w;
            processor.add(l, r, d, u, w);
        } else {
            int x, y;
            std::cin >> x >> y;
            processor.get(x, y);
        }
    }

    for (long long ans : processor.solve()) {
        std::cout << ans << '\n';
    }
}
