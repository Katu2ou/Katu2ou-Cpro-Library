// 静的版は点列の走査，更新版は座標ごとの値を持つ map の走査と比較する．
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../rectangle-sum.cpp"
#include "../point-add-rectangle-sum.cpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <random>

using I = long long;
using Pos = std::pair<I,I>;

void boundaries() {
    RectangleSum<> empty({});
    PointAddRectangleSum<> none({});
    assert(empty.sum(-1,-1,1,1) == 0 && !empty.kth_y(-1,-1,1,1,0));
    assert(!none.set(0,0,1) && !none.add(0,0,1) && !none.contains(0,0));
    assert(none.sum(-1,-1,1,1) == 0 && none.get(0,0) == 0);

    RectangleSum<> single_y({{1,2}, {1,2,-1}, {2,2,0}});
    assert(single_y.sum(1,2,3,3) == 0 && single_y.count(1,2,3,3) == 3);
    assert(single_y.kth_y(1,2,3,3,2) == 2 && !single_y.kth_y(1,2,3,3,3));
    assert(!single_y.kth_y(1,2,3,3,INT_MAX));
    RectangleSum<> s({{LLONG_MIN,LLONG_MIN,3}, {LLONG_MAX,LLONG_MAX,-7},
                      {LLONG_MAX,LLONG_MAX,2}, {0,LLONG_MAX,8}});
    assert(s.get(LLONG_MAX,LLONG_MAX) == -5);
    assert(s.prefix_sum(LLONG_MAX,LLONG_MAX) == 3);
    assert(s.kth_y(LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX,0) == LLONG_MIN);
    assert(!s.kth_y(LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX,1));
    PointAddRectangleSum<> a({{LLONG_MIN,LLONG_MIN}, {LLONG_MAX,LLONG_MAX}});
    assert(a.add(LLONG_MIN,LLONG_MIN,3) && a.set(LLONG_MAX,LLONG_MAX,9));
    assert(!a.add(LLONG_MIN,LLONG_MAX,10) && !a.set(LLONG_MAX,LLONG_MIN,10));
    assert(a.get(LLONG_MAX,LLONG_MAX) == 9 && a.get(LLONG_MIN,LLONG_MAX) == 0);
    assert(a.sum(LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX) == 3);

    using Wide = __int128;
    RectangleSum<Wide,int> wide({{1,2,LLONG_MAX}, {1,2,LLONG_MAX}});
    PointAddRectangleSum<Wide,int> upd({{1,2}});
    assert(upd.add(1,2,LLONG_MAX) && upd.add(1,2,LLONG_MAX));
    assert(wide.get(1,2) == Wide(2) * LLONG_MAX);
    assert(upd.sum(1,2,2,3) == wide.sum(1,2,2,3));
    assert(upd.set(1,2,0) && upd.get(1,2) == 0);
}

int main() {
    boundaries();
    std::mt19937 rng(20261221);
    auto draw = [&](int a, int b) { return std::uniform_int_distribution<int>(a,b)(rng); };
    constexpr int trials = 200, steps = 500;
    for (int t = 0; t < trials; ++t) {
        std::vector<RectangleSum<>::Point> pts;
        std::vector<Pos> positions;
        std::map<Pos,I> values;
        int n = draw(0,80);
        for (int i = 0; i < n; ++i) {
            int x = draw(-8,8), y = draw(-8,8), w = draw(-100,100);
            pts.push_back({x,y,w});
            positions.emplace_back(x,y);
            values[{x,y}] += w;
        }
        RectangleSum<> s(pts);
        PointAddRectangleSum<> a(positions);
        for (auto p : pts) assert(a.add(p.x,p.y,p.weight));
        for (int step = 0; step < steps; ++step) {
            Pos pos{draw(-10,10),draw(-10,10)};
            if (n && step % 3) pos = positions[draw(0,n-1)];
            auto [x,y] = pos;
            auto it = values.find(pos);
            bool known = it != values.end();
            assert(a.contains(x,y) == known);
            int w = draw(-100,100);
            if (step % 2) {
                assert(a.add(x,y,w) == known);
                if (known) it->second += w;
            } else {
                assert(a.set(x,y,w) == known);
                if (known) it->second = w;
            }
            assert(a.get(x,y) == (known ? it->second : 0));

            int l = draw(-10,10), r = draw(-10,10), d = draw(-10,10), u = draw(-10,10);
            if (step % 10) {
                if (l > r) std::swap(l,r);
                if (d > u) std::swap(d,u);
            }
            std::vector<I> ys;
            I sum = 0, pref = 0, at = 0;
            for (auto p : pts) {
                if (p.x == x && p.y == y) at += p.weight;
                if (p.x < r && p.y < u) pref += p.weight;
                if (l <= p.x && p.x < r && d <= p.y && p.y < u) {
                    ys.push_back(p.y);
                    sum += p.weight;
                }
            }
            std::sort(ys.begin(), ys.end());
            int c = int(ys.size());
            auto result = s.query(l,d,r,u);
            assert(result.sum == sum && result.count == c);
            assert(s.get(x,y) == at && s.prefix_sum(r,u) == pref);
            assert(s.sum(l,d,r,u) == sum && s.count(l,d,r,u) == c);
            for (int k = -1; k <= c; ++k) {
                auto got = s.kth_y(l,d,r,u,k);
                if (k < 0 || k == c) assert(!got);
                else assert(got == ys[k]);
            }

            sum = pref = 0;
            for (auto [p,v] : values) {
                if (p.first < r && p.second < u) {
                    pref += v;
                    if (l <= p.first && d <= p.second) sum += v;
                }
            }
            assert(a.sum(l,d,r,u) == sum && a.prefix_sum(r,u) == pref);
        }
    }
    std::cout << "Rectangle sums OK (edge cases, " << trials * steps << " random steps)\n";
}
