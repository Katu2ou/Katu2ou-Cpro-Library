/*
  <Minimum Enclosing Circle>
    乱択逐次構築で最小包含円を求める．期待 O(N) 時間．
    minimum_circle(p) は中心と正の分母を持つ円を返す．位置判定 sign は外側で正，円周上で 0．
    座標の絶対値 10⁴ 以下では，分母を払った距離の比較が __int128 に収まる．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/minimum_enclosing_circle

    [関数の引数と返り値]
      main() → int  各点が最小包含円の円周上にあるかを表すビット列を出力する．正常終了時は 0．
      dot(const Point& a, const Point& b) → i64  2 ベクトルの内積．
      cross(const Point& a, const Point& b) → i64  2 ベクトルの外積の符号付き成分．
      det(const Point& a, const Point& b, const Point& c) → i64  (b−a) と (c−a) の外積．正なら反時計回り．
      diameter(Point a, Point b) → Circle  a,b を直径の両端とする円．
      circumcircle(Point a, Point b, Point c) → Circle  3 点 a,b,c の外接円．
      minimum_circle(vector<Point> p) → Circle  点群 p を全て含む最小の円．

    Point
      operator== / operator<(const Point& o) → bool  左右の値を比較した真偽値．

    Line
      Line()  既定の初期状態を作る．
      Line(Point a, Point b)  傾きと切片から一次関数を作る．

    Circle
      norm(Point a) → wide  中心と点 a の距離の二乗に分母の二乗を掛けた値．
      sign(Point a) → wide  点 a が円の外なら正，円周上なら 0，内側なら負となる差．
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
