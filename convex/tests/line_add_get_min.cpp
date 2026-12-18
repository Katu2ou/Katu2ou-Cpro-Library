// https://judge.yosupo.jp/problem/line_add_get_min
#include "../cht.cpp"
#include <iostream>

int main() {
    using T = long long;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    struct Op { int type; T a, b; };
    std::vector<Op> ops(n + q);
    std::vector<T> xs;
    for (int i = 0; i < n + q; ++i) {
        auto& op = ops[i];
        if (i >= n) std::cin >> op.type;
        std::cin >> op.a;
        if (op.type == 0) std::cin >> op.b;
        else xs.push_back(op.a);
    }
    CHT<T> cht(std::move(xs));
    for (auto [type,a,b] : ops) {
        if (type == 0) cht.add_line(a,b);
        else std::cout << *cht.get(a) << '\n';
    }
}
