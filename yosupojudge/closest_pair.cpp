/*
  <Closest Pair of Points>
    点列を x 座標で分割し，境界に近い点だけを y 座標順に走査して最近点対を求める．
    closest_pair(p) は異なる 2 添字を返す．重複を許し，N ≥ 2 とする．O(N log N) 時間，O(N) 領域．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/closest_pair

    [関数の引数と返り値]
      main() → int  最も近い 2 点の添字を出力する．正常終了時は 0．
      dot(const Point& a, const Point& b) → i64  2 ベクトルの内積．
      cross(const Point& a, const Point& b) → i64  2 ベクトルの外積の符号付き成分．
      det(const Point& a, const Point& b, const Point& c) → i64  (b−a) と (c−a) の外積．正なら反時計回り．
      sq(ll x) → ll  x の二乗．
      distance2(Point a, Point b) → ll  2 点 a,b の距離の二乗．
      closest_pair(const vector<Point>& p) → pair<int, int>  最近点対の元の添字の組．
      rec(auto&& self, int l, int r)（closest_pair 内） → void
        [l,r) 内の最近点対を調べて最良値を更新し，添字を y 順に整列する．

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

ll sq(ll x) {
    return x * x;
}
ll distance2(Point a, Point b) {
    return sq(a.x - b.x) + sq(a.y - b.y);
}

pair<int, int> closest_pair(const vector<Point>& p) {
    int n = p.size();
    vector<int> id(n), buf(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int i, int j) { return p[i] < p[j]; });
    ll best = LLONG_MAX;
    pair<int, int> ans;
    auto rec = [&](auto&& self, int l, int r) -> void {
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        ll x = p[id[m]].x;
        self(self, l, m);
        self(self, m, r);
        merge(id.begin() + l, id.begin() + m, id.begin() + m, id.begin() + r, buf.begin() + l,
              [&](int i, int j) { return p[i].y < p[j].y; });
        copy(buf.begin() + l, buf.begin() + r, id.begin() + l);
        int k = l;
        for (int t = l; t < r; t++) {
            int i = id[t];
            if (sq(p[i].x - x) >= best) continue;
            for (int j = k - 1; j >= l && sq(p[i].y - p[buf[j]].y) < best; --j) {
                ll d = distance2(p[i], p[buf[j]]);
                if (d < best) best = d, ans = {i, buf[j]};
            }
            buf[k++] = i;
        }
    };
    rec(rec, 0, n);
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
        auto [a, b] = closest_pair(p);
        cout << a << ' ' << b << '\n';
    }
}
