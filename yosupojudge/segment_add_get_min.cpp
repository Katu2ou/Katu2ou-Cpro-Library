/*
  <Segment Add Get Min>
    指定した半開区間でのみ有効な一次関数を追加し，各点での最小値を求める．

    [利用方法]
    LiChaoSegmentTree の構築前に問い合わせ座標を収集する．候補のない点には INFINITY を出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/datastructure/segment_tree/li_chao_segment_tree/segment_add_get_min.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/segment_add_get_min

    [関数の引数と返り値]
      main() → int  線分追加を反映し，各 x での最小値を出力する．線分がなければ INFINITY．正常終了時は 0．

    suisen::LiChaoSegmentTree::Line
      operator()(T x) → T  直線 ax+b の x での値．
      operator==(const Line& other) → bool  左右の値を比較した真偽値．
      operator-() → Line  符号を反転した値．

    suisen::LiChaoSegmentTree
      LiChaoSegmentTree()  既定の初期状態を作る．
      LiChaoSegmentTree(const vector<T>& query_coordinates)  問い合わせで使う全座標 query_coordinates を登録する．
      add_segment(T min_x, T max_x, T a, T b) → void
        閉区間 [min_x,max_x] に直線 ax+b を追加する．問題の [l,r) は l,r−1 を渡す．
      add_line(T a, T b) → void  登録座標の全域に直線 ax+b を追加する．
      operator()(T x) → optional<T>  登録座標 x における最適値（本問では最小値）．有効な線がなければ nullopt．
      query(T x) → optional<T>  登録座標 x における最適値（本問では最小値）．有効な線がなければ nullopt．
      ceil_pow2(int n) → int  n 以上の最小の 2 べき．
      floor_log2(int n) → int  正整数の 2 を底とする対数の床．
      get_index_range(int k) → pair<int, int>  節点 k が担当する添字の半開区間．
      add_segment(int k, Line f) → void  節点 k が担当する区間だけに直線 f を挿入する．
*/

#include <bits/stdc++.h>

#include <iostream>
#include <tuple>

// suisen/library/datastructure/segment_tree/li_chao_segment_tree.hpp
#ifndef SUISEN_LI_CHAO_SEGTREE
#define SUISEN_LI_CHAO_SEGTREE

#include <algorithm>
#include <cassert>
#include <optional>
#include <vector>

namespace suisen {
    template <typename T, bool is_min_query = true>
    class LiChaoSegmentTree {
        struct Line {
            static constexpr Line e{ T(0), std::numeric_limits<T>::max() };
            T a, b;
            bool operator==(const Line& other) const {
                return a == other.a and b == other.b;
            }
            T operator()(T x) const {
                return *this == e ? std::numeric_limits<T>::max() : a * x + b;
            }
            Line operator-() const { return Line{ -a, -b }; }
        };

    public:
        LiChaoSegmentTree() : LiChaoSegmentTree(std::vector<T>{}) {}

        // `query_coordinates` has to hold all coordinates x that will be passed to `operator()` or `query`.
        LiChaoSegmentTree(const std::vector<T>& query_coordinates) : pos(query_coordinates) {
            std::sort(pos.begin(), pos.end());
            pos.erase(std::unique(pos.begin(), pos.end()), pos.end());
            n = pos.size();
            m = ceil_pow2(n);
            log_m = floor_log2(m);
            pos.resize(m, pos.size() ? pos.back() : T(0));
            seg.resize(2 * m, Line::e);
        }

        // Add ax+b for x in [min_x, max_x] (CLOSED range).
        void add_segment(T min_x, T max_x, T a, T b) {
            Line f{ a, b };
            if constexpr (not is_min_query) f = -f;

            int l = std::lower_bound(pos.begin(), pos.end(), min_x) - pos.begin();
            int r = std::upper_bound(pos.begin(), pos.end(), max_x) - pos.begin();
            if (r == n) r = m;
            for (l += m, r += m; l < r; l >>= 1, r >>= 1) {
                if (l & 1) add_segment(l++, f);
                if (r & 1) add_segment(--r, f);
            }
        }

        // Add ax+b for x in (-infty, infty)
        void add_line(T a, T b) {
            add_segment(std::numeric_limits<T>::min(), std::numeric_limits<T>::max(), a, b);
        }

        /**
         * Get min(/max) at x.
         * If no segment is added to x, then returns nullopt.
         * It is required that x is contained in the vector passed to constructor.
         * If the vector does not contain x, the assertion will fail.
         */
        std::optional<T> operator()(T x) const {
            int p = std::lower_bound(pos.begin(), pos.end(), x) - pos.begin();
            assert(pos[p] == x);
            T res = std::numeric_limits<T>::max();
            bool none = true;
            for (p += m; p; p >>= 1) {
                none &= seg[p] == Line::e;
                res = std::min(res, seg[p](x));
            }
            if (none) return std::nullopt;
            if constexpr (is_min_query) {
                return std::make_optional(res);
            } else {
                return std::make_optional(-res);
            }
        }

        /**
         * Get min(/max) at x.
         * If no segment is added to x, then returns nullopt.
         * It is required that x is contained in the vector passed to constructor.
         * If the vector does not contain x, the assertion will fail.
         */
        std::optional<T> query(T x) const {
            return (*this)(x);
        }

    private:
        std::vector<T> pos;
        int n, m, log_m;
        std::vector<Line> seg;

        static int ceil_pow2(int n) {
            int k = 1;
            while (k < n) k <<= 1;
            return k;
        }
        static int floor_log2(int n) {
            return 31 - __builtin_clz(n);
        }

        std::pair<int, int> get_index_range(int k) {
            int log_w = log_m - floor_log2(k), w = 1 << log_w;
            int l = (k << log_w) - m;
            return { l, l + w };
        }

        void add_segment(int k, Line f) {
            auto [l, r] = get_index_range(k);
            for (int w = r - l; w;) {
                Line& g = seg[k];
                const T xl = pos[l], xm = pos[(l + r) >> 1], xr = pos[r - 1];
                T fl = f(xl), fm = f(xm), fr = f(xr);
                T gl = g(xl), gm = g(xm), gr = g(xr);
                if (fm < gm) std::swap(f, g), std::swap(fl, gl), std::swap(fm, gm), std::swap(fr, gr);
                k <<= 1, w >>= 1;
                if (fl < gl) {
                    k |= 0, r -= w;
                } else if (fr < gr) {
                    k |= 1, l += w;
                } else {
                    break;
                }
            }
        }
    };
} // namespace suisen

#endif // SUISEN_LI_CHAO_SEGTREE

using suisen::LiChaoSegmentTree;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long long> pos;
    std::vector<std::tuple<long long, long long, long long, long long>> init(n);
    std::vector<std::tuple<int, long long, long long, long long, long long>> queries(q);
    for (int i = 0; i < n; ++i) {
        long long l, r, a, b;
        std::cin >> l >> r >> a >> b;
        init[i] = { l, r, a, b };
    }
    for (int i = 0; i < q; ++i) {
        int t;
        std::cin >> t;
        long long l = 0, r = 0, a = 0, b = 0;
        if (t == 0) {
            std::cin >> l >> r >> a >> b;
        } else {
            std::cin >> l;
        }
        queries[i] = { t, l, r, a, b };
        if (t == 1) {
            pos.push_back(l);
        }
    }
    LiChaoSegmentTree<long long> seg(pos);
    for (const auto &[l, r, a, b] : init) {
        seg.add_segment(l, r - 1, a, b);
    }
    for (const auto &[t, l, r, a, b] : queries) {
        if (t == 0) {
            seg.add_segment(l, r - 1, a, b);
        } else {
            auto res = seg(l);
            if (res.has_value()) {
                std::cout << *res << '\n';
            } else {
                std::cout << "INFINITY" << '\n';
            }
        }
    }
    return 0;
}
