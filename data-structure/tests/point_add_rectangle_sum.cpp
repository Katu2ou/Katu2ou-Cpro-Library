// https://judge.yosupo.jp/problem/point_add_rectangle_sum
#include "../point-add-rectangle-sum.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    struct Query { int type = 0; long long a, b, c, d; };
    std::vector<Query> queries(n + q);
    std::vector<std::pair<long long,long long>> positions;
    // 初期点も加算として処理する．登録が必要なのは加算先だけ．
    for (int i = 0; i < n + q; ++i) {
        auto& t = queries[i];
        if (i >= n) std::cin >> t.type;
        std::cin >> t.a >> t.b >> t.c;
        if (t.type == 0) positions.emplace_back(t.a, t.b);
        else std::cin >> t.d;
    }
    PointAddRectangleSum<> rs(std::move(positions));
    for (const auto& t : queries) {
        if (t.type == 0) rs.add(t.a,t.b,t.c);
        else std::cout << rs.sum(t.a,t.b,t.c,t.d) << '\n';
    }
}
