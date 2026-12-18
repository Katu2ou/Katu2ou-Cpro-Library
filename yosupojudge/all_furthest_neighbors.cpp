/*
  <All Furthest Neighbors of a Convex Polygon>
    反時計回りの狭義凸多角形の各頂点について最遠の頂点を 1 つずつ求める．
    all_furthest_neighbors(p) は添字の配列を返す．単調性を使った分割統治で O(N log N)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/all_furthest_neighbors

    [関数の引数と返り値]
      main() → int  凸多角形の各頂点から最も遠い頂点の番号を出力する．正常終了時は 0．
      dot(const Point& a, const Point& b) → i64  2 ベクトルの内積．
      cross(const Point& a, const Point& b) → i64  2 ベクトルの外積の符号付き成分．
      det(const Point& a, const Point& b, const Point& c) → i64  (b−a) と (c−a) の外積．正なら反時計回り．
      sq(ll x) → ll  x の二乗．
      distance2(Point a, Point b) → ll  2 点 a,b の距離の二乗．
      all_furthest_neighbors(const vector<Point>& p) → vector<int>  凸多角形 p の頂点 i ごとに最遠点の添字を並べた列．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．
      rec(auto&& self, int l, int r, int lo, int hi)（all_furthest_neighbors 内） → void
        [l,r) の各頂点の最遠点を候補 [lo,hi] から再帰的に求めて記録する．

    Point
      operator== / operator<(const Point& o) → bool  左右の値を比較した真偽値．

    Line
      Line()  既定の初期状態を作る．
      Line(Point a, Point b)  傾きと切片から一次関数を作る．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T>
void print_vec(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}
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

ll sq(ll x) {
    return x * x;
}
ll distance2(Point a, Point b) {
    return sq(a.x - b.x) + sq(a.y - b.y);
}

// 頂点を 2 周分に展開すると，最遠点の添字は単調非減少になる．
// 逆転があると，凸四角形の対辺の和が対角線の和以上になり矛盾する．
vector<int> all_furthest_neighbors(const vector<Point>& p) {
    int n = p.size();
    vector<int> ans(n);
    auto rec = [&](auto&& self, int l, int r, int lo, int hi) -> void {
        if (l >= r) return;
        int i = (l + r) / 2, best = max(lo, i + 1);
        for (int j = best + 1; j <= min(hi, i + n - 1); ++j)
            if (distance2(p[i], p[j % n]) > distance2(p[i], p[best % n])) best = j;
        ans[i] = best % n;
        self(self, l, i, lo, best);
        self(self, i + 1, r, best, hi);
    };
    if (n > 1) rec(rec, 0, n, 1, 2 * n - 2);
    return ans;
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
        print_vec(all_furthest_neighbors(p));
    }
}
