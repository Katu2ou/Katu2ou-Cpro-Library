// https://judge.yosupo.jp/problem/rectangle_sum
#include "../rectangle-sum.cpp"
#include <iostream>
#include <utility>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<RectangleSum<>::Point> points(n);
    for (auto& p : points) std::cin >> p.x >> p.y >> p.weight;
    RectangleSum<> rs(std::move(points));
    while (q--) {
        long long l, d, r, u;
        std::cin >> l >> d >> r >> u;
        std::cout << rs.sum(l,d,r,u) << '\n';
    }
}
