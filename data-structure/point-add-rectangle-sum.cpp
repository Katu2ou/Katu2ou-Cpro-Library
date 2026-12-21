/*
  <疎な 2 次元 Fenwick Tree による一点加算・一点代入・矩形和>
    PointAddRectangleSum<T, Coord> rs(positions);  // C++17．T は重み，Coord は座標（既定は long long）
    positions は更新する可能性のある座標 (x,y) を全て含む vector<pair<Coord,Coord>>．
    座標の重複はまとめ，各座標の初期値は 0．初期点は構築後に add で加える．
    質問の順序や矩形の端は事前登録不要．負の座標・重みも扱える．
    T{} が零元で，加減算の途中結果も T に収まること．

    [操作] 矩形の引数は Library Checker と同じ順序．
      rs.add(x,y,w)      // (x,y) の値に w を加算
      rs.set(x,y,w)      // (x,y) の値を w に変更．0 を代入すれば寄与を消せる
      rs.get(x,y)        // T．(x,y) の現在値．未登録なら 0
      rs.contains(x,y)   // bool．座標の組 (x,y) が登録済みか
      rs.sum(l,d,r,u)    // T．[l,r) × [d,u) の和．空なら 0
      rs.prefix_sum(x,y) // T．x' < x かつ y' < y の座標の和
    add と set は成功時 true，未登録の座標なら何も変更せず false を返す．

    [使用例]
      PointAddRectangleSum<> rs({{1,2}, {3,4}, {1,2}});
      rs.add(1,2,5);
      rs.add(1,2,-1);
      rs.set(3,4,7);
      auto s = rs.sum(0,0,4,5);  // 11
      rs.set(1,2,0);              // 以降は (3,4) の 7 だけが残る
      bool ok = rs.add(1,4,9);    // false．(1,4) は未登録

    [仕組み・計算量]
    圧縮した x の Fenwick Tree の各節点に，その節点で使う y だけの Fenwick Tree を持つ．
    登録点を y 順に走査して各節点の y 座標列を作るため，節点ごとのソートは不要．
    登録数 n として構築・空間 O(n log(n+2))，get・contains は O(log(n+2))，
    add・set・sum・prefix_sum は O(log²(n+2))．固定点の和・点数・順位は rectangle-sum.cpp を参照．
    [検証] tests/rectangle-sum-test.cpp，tests/point_add_rectangle_sum.cpp
    https://judge.yosupo.jp/problem/point_add_rectangle_sum
*/
#ifndef KATU2OU_POINT_ADD_RECTANGLE_SUM_CPP
#define KATU2OU_POINT_ADD_RECTANGLE_SUM_CPP

#include <algorithm>
#include <utility>
#include <vector>

template<class T = long long, class Coord = long long>
class PointAddRectangleSum {
    using Position = std::pair<Coord, Coord>;
    static int rank_lt(const std::vector<Coord>& a, Coord x) {
        return int(std::lower_bound(a.begin(), a.end(), x) - a.begin());
    }
    struct Node {
        std::vector<Coord> ys;
        std::vector<T> bit;

        void add(Coord y, const T& w) {
            for (int j = rank_lt(ys,y) + 1; j < int(bit.size()); j += j & -j)
                bit[j] += w;
        }
        T prefix(Coord y) const {
            T ans{};
            for (int j = rank_lt(ys,y); j > 0; j -= j & -j) ans += bit[j];
            return ans;
        }
    };
    std::vector<Position> points;
    std::vector<T> values;
    std::vector<Coord> xs;
    std::vector<Node> tree;

    // x と y が別々に登録済みでも，その組が存在するとは限らない．
    int index(Coord x, Coord y) const {
        Position p{x,y};
        auto it = std::lower_bound(points.begin(), points.end(), p);
        return it != points.end() && *it == p ? int(it - points.begin()) : -1;
    }
    void apply(int id, const T& delta) {
        values[id] += delta;
        auto [x,y] = points[id];
        for (int i = rank_lt(xs,x) + 1; i < int(tree.size()); i += i & -i)
            tree[i].add(y,delta);
    }

public:
    explicit PointAddRectangleSum(std::vector<Position> positions) : points(std::move(positions)) {
        std::sort(points.begin(), points.end());
        points.erase(std::unique(points.begin(), points.end()), points.end());
        values.resize(points.size());
        std::vector<std::pair<Coord,int>> by_y;
        by_y.reserve(points.size());
        for (auto [x,y] : points) {
            if (xs.empty() || xs.back() != x) xs.push_back(x);
            by_y.emplace_back(y, int(xs.size()));
        }
        std::sort(by_y.begin(), by_y.end());
        tree.resize(xs.size() + 1);
        for (auto [y,pos] : by_y) {
            for (int i = pos; i < int(tree.size()); i += i & -i) {
                auto& a = tree[i].ys;
                if (a.empty() || a.back() != y) a.push_back(y);
            }
        }
        for (auto& node : tree) node.bit.resize(node.ys.size() + 1);
    }

    bool contains(Coord x, Coord y) const { return index(x,y) >= 0; }
    T get(Coord x, Coord y) const {
        int id = index(x,y);
        return id < 0 ? T{} : values[id];
    }
    bool add(Coord x, Coord y, T w) {
        int id = index(x,y);
        if (id < 0) return false;
        apply(id,w);
        return true;
    }
    bool set(Coord x, Coord y, T w) {
        int id = index(x,y);
        if (id < 0) return false;
        apply(id,w - values[id]);
        return true;
    }
    T prefix_sum(Coord x, Coord y) const {
        T ans{};
        for (int i = rank_lt(xs,x); i > 0; i -= i & -i) ans += tree[i].prefix(y);
        return ans;
    }
    T sum(Coord l, Coord d, Coord r, Coord u) const {
        if (!(l < r && d < u)) return T{};
        return (prefix_sum(r,u) - prefix_sum(r,d)) - (prefix_sum(l,u) - prefix_sum(l,d));
    }
};

#endif
