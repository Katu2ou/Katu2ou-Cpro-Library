/*
  <重み付き点集合の矩形和・点数・k 番目の y 座標（静的）>
    RectangleSum<T, Coord> rs(points);  // C++17．T は重み，Coord は座標（ともに既定は long long）
    points は vector<RectangleSum<T, Coord>::Point>．各点は {x,y,w} で，w の省略時は 1．
    同じ座標の点も別々に数える．負の座標・重みを扱え，問い合わせの座標は登録不要．
    T{} が零元で，加減算の途中結果も T に収まること．点更新には point-add-rectangle-sum.cpp を使う．

    vector<RectangleSum<>::Point> points; と書く

    [操作] 引数の順序は Library Checker と同じ．矩形は [l,r) × [d,u)．
      rs.sum(l,d,r,u)      // T．矩形内の重みの和
      rs.count(l,d,r,u)    // int．矩形内の点数
      rs.query(l,d,r,u)    // Result{sum, count}．和と点数をまとめて取得
      rs.kth_y(l,d,r,u,k)  // optional<Coord>．矩形内で y が小さい順に 0 始まりで k 番目
      rs.prefix_sum(x,y)   // T．x' < x かつ y' < y の点の重みの和
      rs.get(x,y)          // T．座標 (x,y) にある全ての点の重みの和
    空の矩形では和と点数は 0．kth_y は重みに関係なく重複も数え，範囲外なら nullopt．

    [使用例]
      RectangleSum<> rs({{1,2,5}, {1,2,-1}, {3,4,7}, {4,1}});
      auto [s,c] = rs.query(1,2,4,5);  // s = 11，c = 3
      auto y = rs.kth_y(1,2,4,5,1);    // *y = 2
      auto w = rs.get(1,2);             // w = 4

    [仕組み・計算量]
    x で整列した点列の y を座標圧縮し，重み付き Wavelet Matrix を構築する．
    各段で 0 側の個数と重みの累積和を持つと，y の上限未満の点をまとめて集計できる．
    n 点，y の種類数 m として構築 O(n log(n+2))，空間 O(n log(m+2))，各操作 O(log(n+2))．
    [検証] tests/rectangle-sum-test.cpp，tests/rectangle_sum.cpp
    https://judge.yosupo.jp/problem/rectangle_sum
*/
#ifndef KATU2OU_RECTANGLE_SUM_CPP
#define KATU2OU_RECTANGLE_SUM_CPP

#include <algorithm>
#include <optional>
#include <vector>

template<class T = long long, class Coord = long long>
class RectangleSum {
public:
    struct Point { Coord x, y; T weight = T(1); };
    struct Result { T sum; int count; };

private:
    struct Level {
        std::vector<int> zeros;
        std::vector<T> weights;
    };
    std::vector<Coord> xs, ys;
    std::vector<T> total;
    std::vector<Level> levels;

    static int rank_lt(const std::vector<Coord>& a, Coord x) {
        return int(std::lower_bound(a.begin(), a.end(), x) - a.begin());
    }
    static int rank_le(const std::vector<Coord>& a, Coord x) {
        return int(std::upper_bound(a.begin(), a.end(), x) - a.begin());
    }

    // x 順の [i,j) で，圧縮後の y が hi 未満の点を集計する．
    Result below(int i, int j, int hi) const {
        if (i == j || hi == 0) return {T{}, 0};
        if (hi == int(ys.size())) return {total[j] - total[i], j - i};
        Result ans{T{}, 0};
        for (int b = int(levels.size()) - 1; b >= 0; --b) {
            const auto& layer = levels[b];
            int l0 = layer.zeros[i], r0 = layer.zeros[j];
            if ((hi >> b) & 1) {
                ans.sum += layer.weights[j] - layer.weights[i];
                ans.count += r0 - l0;
                i = layer.zeros.back() + (i - l0);
                j = layer.zeros.back() + (j - r0);
            } else {
                i = l0;
                j = r0;
            }
        }
        return ans;
    }

public:
    explicit RectangleSum(std::vector<Point> points) {
        const int n = int(points.size());
        std::sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
            return a.x < b.x;
        });
        xs.reserve(n);
        ys.reserve(n);
        total.assign(n + 1, T{});
        for (int i = 0; i < n; ++i) {
            xs.push_back(points[i].x);
            ys.push_back(points[i].y);
            total[i+1] = total[i] + points[i].weight;
        }
        std::sort(ys.begin(), ys.end());
        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
        struct Entry { int rank; T weight; };
        std::vector<Entry> cur, next(n);
        cur.reserve(n);
        for (const auto& p : points) cur.push_back({rank_lt(ys, p.y), p.weight});

        for (int m = int(ys.size()) - 1; m > 0; m >>= 1) levels.emplace_back();
        for (int b = int(levels.size()) - 1; b >= 0; --b) {
            auto& layer = levels[b];
            layer.zeros.resize(n + 1);
            layer.weights.resize(n + 1);
            for (int i = 0; i < n; ++i) {
                bool zero = ((cur[i].rank >> b) & 1) == 0;
                layer.zeros[i+1] = layer.zeros[i] + zero;
                layer.weights[i+1] = layer.weights[i];
                if (zero) layer.weights[i+1] += cur[i].weight;
            }
            // 各側で元の順序を保つと，区間の両端を累積個数で移せる．
            int p0 = 0, p1 = layer.zeros.back();
            for (const auto& e : cur) next[((e.rank >> b) & 1) ? p1++ : p0++] = e;
            cur.swap(next);
        }
    }

    Result query(Coord l, Coord d, Coord r, Coord u) const {
        if (!(l < r && d < u)) return {T{}, 0};
        int i = rank_lt(xs, l), j = rank_lt(xs, r);
        auto a = below(i, j, rank_lt(ys, d)), b = below(i, j, rank_lt(ys, u));
        return {b.sum - a.sum, b.count - a.count};
    }
    T sum(Coord l, Coord d, Coord r, Coord u) const { return query(l,d,r,u).sum; }
    int count(Coord l, Coord d, Coord r, Coord u) const { return query(l,d,r,u).count; }
    T prefix_sum(Coord x, Coord y) const {
        return below(0, rank_lt(xs, x), rank_lt(ys, y)).sum;
    }
    T get(Coord x, Coord y) const {
        int i = rank_lt(xs, x), j = rank_le(xs, x);
        return below(i, j, rank_le(ys, y)).sum - below(i, j, rank_lt(ys, y)).sum;
    }
    std::optional<Coord> kth_y(Coord l, Coord d, Coord r, Coord u, int k) const {
        if (k < 0 || !(l < r && d < u)) return std::nullopt;
        int i = rank_lt(xs, l), j = rank_lt(xs, r);
        // y < d の点を飛ばして，縦帯全体での順位に直す．
        int skip = below(i, j, rank_lt(ys, d)).count;
        if (k >= j - i - skip) return std::nullopt;
        k += skip;
        int rank = 0;
        for (int b = int(levels.size()) - 1; b >= 0; --b) {
            const auto& z = levels[b].zeros;
            int l0 = z[i], r0 = z[j];
            if (k < r0 - l0) {
                i = l0;
                j = r0;
            } else {
                k -= r0 - l0;
                rank |= 1 << b;
                i = z.back() + (i - l0);
                j = z.back() + (j - r0);
            }
        }
        if (ys[rank] < u) return ys[rank];
        return std::nullopt;
    }
};

#endif
