/*
  <Sort Points by Argument>
    偏角を (−π,π] の範囲で比較する．原点は偏角 0 と定める．
    arg_less(a,b) は座標の符号と外積のみで判定する．全体で O(N log N)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/sort_points_by_argument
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


bool arg_less(Point a, Point b) {
    auto group = [](Point p) {
        if (p.y < 0) return 0;
        if (p.y > 0) return 2;
        return p.x < 0 ? 3 : 1;
    };
    int x = group(a), y = group(b);
    return x == y ? cross(a, b) > 0 : x < y;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    sort(p.begin(), p.end(), arg_less);
    for (auto [x, y] : p) cout << x << ' ' << y << '\n';
}
