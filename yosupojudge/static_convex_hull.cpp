/*
  <Static Convex Hull>
    点列を辞書順に並べて上側・下側の凸包を構成する．計算量は O(N log N)．
    convex_hull(p) は重複や辺上の中間点を除き，辞書順最小の点から反時計回りに返す．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/static_convex_hull

    [関数の引数と返り値]
      main() → int  凸包の頂点数と反時計回りの頂点列を出力する．正常終了時は 0．
      dot(const Point& a, const Point& b) → i64  2 ベクトルの内積．
      cross(const Point& a, const Point& b) → i64  2 ベクトルの外積の符号付き成分．
      det(const Point& a, const Point& b, const Point& c) → i64  (b−a) と (c−a) の外積．正なら反時計回り．
      convex_hull(vector<Point> pts, bool include_collinear = false) → vector<Point>
        点群 pts の凸包の頂点列．include_collinear で辺上の点も残す．
      should_pop(const Point& a, const Point& b, const Point& c)（convex_hull 内） → bool
        3 点 a,b,c の向きから中間点 b を取り除くかどうか．

    Point
      operator== / operator<(const Point& o) → bool  左右の値を比較した真偽値．

    Line
      Line()  既定の初期状態を作る．
      Line(Point a, Point b)  傾きと切片から一次関数を作る．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


using i64 = long long;

struct Point {
    i64 x, y;

    bool operator==(const Point &o) const noexcept {
        return x == o.x && y == o.y;
    }

    bool operator<(const Point &o) const noexcept {
        return x != o.x ? x < o.x : y < o.y;
    }
};

struct Line {
    Point a, b;

    Line() = default;

    Line(Point a, Point b) : a(a), b(b) {}
};

i64 dot(const Point &a, const Point &b) {
    return a.x * b.x + a.y * b.y;
}

i64 cross(const Point &a, const Point &b) {
    return a.x * b.y - a.y * b.x;
}

i64 det(const Point &a, const Point &b, const Point &c) noexcept {
    return cross(
        Point{b.x - a.x, b.y - a.y},
        Point{c.x - a.x, c.y - a.y}
    );
}

vector<Point> convex_hull(vector<Point> pts, bool include_collinear = false) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());

    int n = (int)pts.size();

    if (n <= 1) return pts;

    bool all_collinear = true;
    for (int i = 2; i < n; i++) {
        if (det(pts[0], pts[1], pts[i]) != 0) {
            all_collinear = false;
            break;
        }
    }

    if (all_collinear) {
        if (include_collinear) return pts;
        return vector<Point>{pts.front(), pts.back()};
    }

    auto should_pop = [&](const Point &a, const Point &b, const Point &c) {
        i64 d = det(a, b, c);

        if (include_collinear) {
            return d < 0;
        } else {
            return d <= 0;
        }
    };

    vector<Point> lower, upper;

    for (const auto &p : pts) {
        while ((int)lower.size() >= 2 &&
               should_pop(lower[(int)lower.size() - 2], lower.back(), p)) {
            lower.pop_back();
        }
        lower.push_back(p);
    }

    for (auto it = pts.rbegin(); it != pts.rend(); ++it) {
        while ((int)upper.size() >= 2 &&
               should_pop(upper[(int)upper.size() - 2], upper.back(), *it)) {
            upper.pop_back();
        }
        upper.push_back(*it);
    }

    lower.pop_back();
    upper.pop_back();

    lower.insert(lower.end(), upper.begin(), upper.end());

    return lower;
}



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<Point> p(n);
        for (auto& [x, y] : p) cin >> x >> y;
        auto h = convex_hull(p);
        cout << h.size() << '\n';
        for (auto [x, y] : h) cout << x << ' ' << y << '\n';
    }
}
