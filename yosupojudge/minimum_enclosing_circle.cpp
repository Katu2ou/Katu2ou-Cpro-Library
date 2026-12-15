/*
  <Minimum Enclosing Circle>
    乱択逐次構築で最小包含円を求める．期待 O(N) 時間．
    minimum_circle(p) は中心と正の分母を持つ円を返す．位置判定 sign は外側で正，円周上で 0．
    座標の絶対値 10⁴ 以下では，分母を払った距離の比較が __int128 に収まる．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/minimum_enclosing_circle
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


using wide = __int128_t;
struct Circle {
    ll x, y, d;  // 中心は (x/d,y/d)
    Point base;
    wide norm(Point a) const {
        wide u = a.x * d - x, v = a.y * d - y;
        return u * u + v * v;
    }
    wide sign(Point a) const { return norm(a) - norm(base); }
};
Circle diameter(Point a, Point b) {
    return {a.x + b.x, a.y + b.y, 2, a};
}
Circle circumcircle(Point a, Point b, Point c) {
    Point u{b.x - a.x, b.y - a.y}, v{c.x - a.x, c.y - a.y};
    ll d = 2 * cross(u, v), s = dot(u, u), t = dot(v, v);
    ll x = d * a.x + s * v.y - t * u.y, y = d * a.y + t * u.x - s * v.x;
    return d < 0 ? Circle{-x, -y, -d, a} : Circle{x, y, d, a};
}
Circle minimum_circle(vector<Point> p) {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    shuffle(p.begin(), p.end(), rng);
    Circle c = diameter(p[0], p[0]);
    for (int i = 1; i < (int)p.size(); ++i)
        if (c.sign(p[i]) > 0) {
            c = diameter(p[i], p[i]);
            for (int j = 0; j < i; ++j)
                if (c.sign(p[j]) > 0) {
                    c = diameter(p[i], p[j]);
                    for (int k = 0; k < j; ++k)
                        if (c.sign(p[k]) > 0) c = circumcircle(p[i], p[j], p[k]);
                }
        }
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    auto c = minimum_circle(p);
    for (auto q : p) cout << (c.sign(q) == 0);
    cout << '\n';
}
