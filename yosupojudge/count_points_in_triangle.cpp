/*
  <Count Points in Triangles>
    有向直線 A_i → A_j の左側にある点の集合を bitset で前計算する．
    count(a,b,c) は 3 半平面の共通部分を数え，境界上の点を除く．B の要素数は 500 以下．
    前計算 O(N²M)，質問あたり O(⌈M/64⌉)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/count_points_in_triangle

    [関数の引数と返り値]
      main() → int  各三角形の内部の点数を出力する．正常終了時は 0．
      dot(const Point& a, const Point& b) → i64  2 ベクトルの内積．
      cross(const Point& a, const Point& b) → i64  2 ベクトルの外積の符号付き成分．
      det(const Point& a, const Point& b, const Point& c) → i64  (b−a) と (c−a) の外積．正なら反時計回り．

    Point
      operator== / operator<(const Point& o) → bool  左右の値を比較した真偽値．

    Line
      Line()  既定の初期状態を作る．
      Line(Point a, Point b)  傾きと切片から一次関数を作る．

    TriangleCounter
      TriangleCounter(const vector<Point>& p, const vector<Point>& b)
        三角形の候補点 p の各有向辺について，左側にある b の点集合を作る．
      count(int i, int j, int k) → int  頂点 i,j,k から作る三角形の内部の点数．境界は除き，退化時は 0．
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


template <int M>
struct TriangleCounter {
    vector<Point> a;
    vector<vector<bitset<M>>> left;
    TriangleCounter(const vector<Point>& p, const vector<Point>& b)
        : a(p), left(a.size(), vector<bitset<M>>(a.size())) {
        for (int i = 0; i < (int)a.size(); i++)
            for (int j = 0; j < i; j++)
                for (int k = 0; k < (int)b.size(); k++) {
                    auto d = det(a[i], a[j], b[k]);
                    if (d > 0) left[i][j].set(k);
                    if (d < 0) left[j][i].set(k);
                }
    }
    int count(int i, int j, int k) const {
        auto d = det(a[i], a[j], a[k]);
        if (!d) return 0;
        if (d < 0) swap(j, k);
        return (left[i][j] & left[j][k] & left[k][i]).count();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    int m;
    cin >> m;
    vector<Point> b(m);
    for (auto& [x, y] : b) cin >> x >> y;
    TriangleCounter<500> tc(p, b);
    int q;
    cin >> q;
    while (q--) {
        int x, y, z;
        cin >> x >> y >> z;
        cout << tc.count(x, y, z) << '\n';
    }
}
