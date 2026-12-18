/*
  <Furthest Pair of Points>
    凸包上の各頂点から最遠点を探し，距離を最大にする点対を返す．計算量は O(N log N)．
    furthest_pair(p) は元の点列の異なる 2 添字を返す．重複を許し，N ≥ 2 とする．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/furthest_pair

    [関数の引数と返り値]
      main() → int  最も遠い 2 点の添字を出力する．正常終了時は 0．
      dot(const Point& a, const Point& b) → i64  2 ベクトルの内積．
      cross(const Point& a, const Point& b) → i64  2 ベクトルの外積の符号付き成分．
      det(const Point& a, const Point& b, const Point& c) → i64  (b−a) と (c−a) の外積．正なら反時計回り．
      convex_hull(vector<Point> pts, bool include_collinear = false) → vector<Point>
        点群 pts の凸包の頂点列．include_collinear で辺上の点も残す．
      sq(ll x) → ll  x の二乗．
      distance2(Point a, Point b) → ll  2 点 a,b の距離の二乗．
      all_furthest_neighbors(const vector<Point>& p) → vector<int>  凸多角形 p の頂点 i ごとに最遠点の添字を並べた列．
      furthest_pair(const vector<Point>& p) → pair<int, int>  最遠点対の元の添字の組．
      should_pop(const Point& a, const Point& b, const Point& c)（convex_hull 内） → bool
        3 点 a,b,c の向きから中間点 b を取り除くかどうか．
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

pair<int, int> furthest_pair(const vector<Point>& p) {
    auto h = convex_hull(p);
    if (h.size() == 1) return {0, 1};
    auto v = all_furthest_neighbors(h);
    int a = 0;
    for (int i = 1; i < (int)v.size(); i++)
        if (distance2(h[i], h[v[i]]) > distance2(h[a], h[v[a]])) a = i;
    return {find(p.begin(), p.end(), h[a]) - p.begin(),
            find(p.begin(), p.end(), h[v[a]]) - p.begin()};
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
        auto [a, b] = furthest_pair(p);
        cout << a << ' ' << b << '\n';
    }
}
