// https://judge.yosupo.jp/problem/segment_add_get_min
#include "../cht.cpp"
#include <iostream>

int main() {
    using T = long long;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    struct Op { int type; T l, r, a, b; };
    std::vector<Op> ops(n + q);
    std::vector<T> xs;
    for (int i = 0; i < n + q; ++i) {
        auto& op = ops[i];
        if (i >= n) std::cin >> op.type;
        std::cin >> op.l;
        if (op.type == 0) std::cin >> op.r >> op.a >> op.b;
        else xs.push_back(op.l);
    }
    CHT<T> cht(std::move(xs));
    for (auto [type,l,r,a,b] : ops) {
        if (type == 0) cht.add_segment(l,r,a,b);
        else if (auto ans = cht.query(l)) std::cout << ans->first << '\n';
        else std::cout << "INFINITY\n";
    }
}
