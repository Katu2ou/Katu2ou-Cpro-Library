/*
  <Point Add Rectangle Sum>
    登録される座標をまとめ，疎な二次元 Fenwick 木で点加算と長方形和に答える．

    [利用方法]
    FenwickTree2DSparse に座標を登録してから更新する．対象は半開長方形 [l,r)×[d,u)．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/datastructure/fenwick_tree/fenwick_tree_2d_sparse/point_add_rectangle_sum.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/point_add_rectangle_sum

    [関数の引数と返り値]
      main() → int  一点加算を反映した長方形内の重みの和を出力する．正常終了時は 0．

    suisen::internal::FenwickTreeBase
      FenwickTreeBase()  既定の初期状態を作る．
      FenwickTreeBase(index_t n)  長さまたは初期列に従って区間集約用の配列を構築する．
      size() → int  配列の要素数．
      add(index_t i, T v) → void  添字 i の値に v を加える．
      sum(index_t l, index_t r) → T  半開区間 [l,r) の総和．
      operator[](int i) → auto  指定位置の値を読み書きする代理オブジェクト．
      operator()(int l, int r) → T  区間 [l,r) の和．
      get_internal_container() → Container&  部分和を持つ内部配列への参照．
      FenwickTreeBase(index_t n, Args &&...args)  長さまたは初期列に従って区間集約用の配列を構築する．
      sum(int r) → T  [0,r) の和．
      operator T() → T  指定した型に変換した値．
      operator++() → auto&  1 つ進める．前置なので更新後を返す．
      operator--() → auto&  1 つ戻す．前置なので更新後を返す．
      operator+= / operator-= / operator*= / operator/= / operator%= / operator =(T val) → auto&
        左辺を更新してその参照を返す．

    suisen::FenwickTree
      FenwickTree()  既定の初期状態を作る．
      FenwickTree(int n)  長さまたは初期列に従って区間集約用の配列を構築する．
      FenwickTree(vector<T>&& a)  長さまたは初期列に従って区間集約用の配列を構築する．
      FenwickTree(const vector<T>& a)  長さまたは初期列に従って区間集約用の配列を構築する．

    suisen::FenwickTree2DSparse
      FenwickTree2DSparse()  既定の初期状態を作る．
      FenwickTree2DSparse(int x_num)  x_num を使って座標登録用の領域を用意する．
      add_point(int x, int y) → void  更新する座標 (x,y) を事前登録する．
      build() → void  登録点の座標を圧縮し内部の木を構築する．
      sum(int l, int r, int d, int u) → T  長方形 [l,r)×[d,u) の和．l 省略時は x<r が対象．
      operator()(int l, int r, int d, int u) → T  長方形 [l,r)×[d,u) の和．l 省略時は x<r が対象．
      get(int x, int y) → T  点 (x,y) の値．
      add(int x, int y, const T& val) → void  点 (x,y) に val を加える．
      apply(int x, int y, F&& f) → void  点 (x,y) の値に関数 f を適用する．
      set(int x, int y, const T& val) → void  点 (x,y) を val に置き換える．
      comp_x(int x) → int  x の圧縮添字．
      comp_y(int k, int y) → int  内部配列 k での y の圧縮添字．
      sum(int r, int d, int u) → T  長方形 [l,r)×[d,u) の和．l 省略時は x<r が対象．
*/

#include <bits/stdc++.h>

#include <iostream>
#include <tuple>

// suisen/library/datastructure/fenwick_tree/fenwick_tree_2d_sparse.hpp
#ifndef SUISEN_SEGMENT_TREE_2D_SPARSE
#define SUISEN_SEGMENT_TREE_2D_SPARSE

#include <algorithm>
#include <cassert>
#include <limits>
#include <tuple>

// suisen/library/datastructure/fenwick_tree/fenwick_tree.hpp
#ifndef SUISEN_FENWICK_TREE
#define SUISEN_FENWICK_TREE

#include <vector>
#include <map>
#include <unordered_map>

namespace suisen {
    namespace internal {
        template <typename T, typename index_t = int, typename Container = std::vector<T>>
        class FenwickTreeBase {
        public:
            FenwickTreeBase() = default;
            explicit FenwickTreeBase(index_t n) : n(n) {}

            int size() const {
                return n;
            }
            void add(index_t i, T v) {
                for (++i; i <= n; i += (i & -i)) data[i - 1] += v;
            }
            T sum(index_t l, index_t r) const {
                return sum(r) - sum(l);
            }
            auto operator[](int i) {
                struct {
                    int i;
                    FenwickTreeBase& ft;
                    operator T() const { return ft.sum(i, i + 1); }
                    auto& operator++() { return *this += 1; }
                    auto& operator--() { return *this -= 1; }
                    auto& operator+=(T val) { ft.add(i, val); return *this; }
                    auto& operator-=(T val) { ft.add(i, -val); return *this; }
                    auto& operator*=(T val) { T cur = ft.sum(i, i + 1); ft.add(i, cur * val - cur); return *this; }
                    auto& operator/=(T val) { T cur = ft.sum(i, i + 1); ft.add(i, cur / val - cur); return *this; }
                    auto& operator%=(T val) { T cur = ft.sum(i, i + 1); ft.add(i, cur % val - cur); return *this; }
                    auto& operator =(T val) { T cur = ft.sum(i, i + 1); ft.add(i, val - cur); return *this; }
                } obj{ i, *this };
                return obj;
            }
            T operator()(int l, int r) const { return sum(l, r); }

            Container& get_internal_container() { return data; }
        protected:
            index_t n;
            Container data;
            template <typename ...Args>
            FenwickTreeBase(index_t n, Args &&...args) : n(n), data(std::forward<Args>(args)...) {}
        private:
            T sum(int r) const {
                T s{};
                for (; r; r -= r & -r) s += data[r - 1];
                return s;
            }
        };

        template <typename Key, typename Value, bool unordered>
        using cond_map_t = std::conditional_t<unordered, std::unordered_map<Key, Value>, std::map<Key, Value>>;

    } // namespace internal

    template <typename T>
    struct FenwickTree : public internal::FenwickTreeBase<T> {
        FenwickTree() : FenwickTree(0) {}
        explicit FenwickTree(int n) : internal::FenwickTreeBase<T>::FenwickTreeBase(n, n, T{}) {}
        explicit FenwickTree(std::vector<T>&& a) : internal::FenwickTreeBase<T>::FenwickTreeBase(a.size(), std::move(a)) {
            for (int i = 1; i <= this->n; ++i) {
                int p = i + (i & -i);
                if (p <= this->n) this->data[p - 1] += this->data[i - 1];
            }
        }
        explicit FenwickTree(const std::vector<T>& a) : FenwickTree(std::vector<T>(a)) {}
    };

    template <typename T, typename index_t, bool use_unordered_map = false>
    using MapFenwickTree = internal::FenwickTreeBase<T, index_t, internal::cond_map_t<index_t, T, use_unordered_map>>;

} // namespace suisen

#endif // SUISEN_FENWICK_TREE

namespace suisen {

    template <typename T>
    class FenwickTree2DSparse {
    public:
        FenwickTree2DSparse() = default;
        explicit FenwickTree2DSparse(int x_num) : n(x_num + 1), data(n), points(), pos_x(), pos_y(n) {}

        void add_point(int x, int y) {
            built = false;
            pos_x.push_back(x);
            points.emplace_back(x, y);
        }

        void build() {
            static constexpr int inf = std::numeric_limits<int>::max();
            built = true;
            pos_x.push_back(inf);
            std::sort(pos_x.begin(), pos_x.end());
            pos_x.erase(std::unique(pos_x.begin(), pos_x.end()), pos_x.end());
            assert(int(pos_x.size()) <= n);
            for (const auto& [x, y] : points) for (int k = comp_x(x) + 1; k <= n; k += k & -k) {
                pos_y[k - 1].push_back(y);
            }
            for (int k = 0; k < n; ++k) {
                pos_y[k].push_back(inf);
                std::sort(pos_y[k].begin(), pos_y[k].end());
                pos_y[k].erase(std::unique(pos_y[k].begin(), pos_y[k].end()), pos_y[k].end());
                data[k] = FenwickTree<T>(pos_y[k].size());
            }
        }

        // void build_and_init(const std::vector<std::tuple<int, int, T>> &points) {
        //     build();
        //     for (const auto &[x, y, w] : points) {
        //         int kx = comp_x(x), ky = comp_y(kx, y);
        //         data[kx].get_internal_container()[ky] += w;
        //     }
        //     for (int kx = n; kx; --kx) {
        //         auto &data_kx = data[kx - 1].get_internal_container();
        //         const int m = data[kx - 1].size();
        //         for (int ky = m; ky; --ky) {
        //             const int pky = ky + (ky & -ky);
        //             if (pky > m) continue;
        //             data_kx[pky - 1] += data[ky - 1];
        //         }
        //         const int pkx = kx + (kx & -kx);
        //         if (pkx > n) continue;
        //         auto &data_pkx = data[pkx - 1].get_internal_container();
        //         for (int ky = m; ky; --ky) {
        //             int y = pos_y[kx - 1][ky - 1];
        //             data_pkx[comp_y(pkx - 1, y)] += data_kx[ky - 1];
        //         }
        //     }
        // }

        T sum(int l, int r, int d, int u) const {
            return (*this)(l, r, d, u);
        }
        T operator()(int l, int r, int d, int u) const {
            assert(built);
            return sum(r, d, u) - sum(l, d, u);
        }

        T get(int x, int y) const {
            return (*this)(x, x + 1, y, y + 1);
        }
        void add(int x, int y, const T& val) {
            for (int k = comp_x(x) + 1; k <= n; k += k & -k) data[k - 1].add(comp_y(k - 1, y), val);
        }
        template <typename F>
        void apply(int x, int y, F &&f) {
            T old_val = get(x, y);
            add(x, y, f(old_val) - old_val);
        }
        void set(int x, int y, const T &val) {
            apply(x, y, [&](const T&) { return val; });
        }

    private:
        int n, m;
        std::vector<FenwickTree<T>> data;
        std::vector<std::pair<int, int>> points;
        std::vector<int> pos_x;
        std::vector<std::vector<int>> pos_y;
        bool built = true;

        int comp_x(int x) const {
            return std::lower_bound(pos_x.begin(), pos_x.end(), x) - pos_x.begin();
        }
        int comp_y(int k, int y) const {
            return std::lower_bound(pos_y[k].begin(), pos_y[k].end(), y) - pos_y[k].begin();
        }

        T sum(int r, int d, int u) const {
            T res{};
            for (r = comp_x(r); r; r -= r & -r) res += data[r - 1].sum(comp_y(r - 1, d), comp_y(r - 1, u));
            return res;
        }
    };
} // namespace suisen

#endif // SUISEN_SEGMENT_TREE_2D_SPARSE

using suisen::FenwickTree2DSparse;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;

    FenwickTree2DSparse<long long> seg(n + q);

    std::vector<std::tuple<int, int, int>> init(n);
    for (int i = 0; i < n; ++i) {
        int x, y, w;
        std::cin >> x >> y >> w;
        init[i] = { x, y, w };
        seg.add_point(x, y);
    }
    std::vector<std::tuple<int, int, int, int, int>> queries(q);
    for (int i = 0; i < q; ++i) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int x, y, w;
            std::cin >> x >> y >> w;
            queries[i] = { t, x, y, w, 0 };
            seg.add_point(x, y);
        } else {
            int l, d, r, u;
            std::cin >> l >> d >> r >> u;
            queries[i] = { t, l, r, d, u };
        }
    }

    seg.build();

    for (auto [x, y, w] : init) {
        seg.add(x, y, w);
    }

    for (const auto &q : queries) {
        if (std::get<0>(q) == 0) {
            auto [t, x, y, w, _] = q;
            seg.add(x, y, w);
        } else {
            auto [t, l, r, d, u] = q;
            std::cout << seg.sum(l, r, d, u) << '\n';
        }
    }

    return 0;
}
