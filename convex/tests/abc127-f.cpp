// https://atcoder.jp/contests/abc127/tasks/abc127_f
#include "../slope-trick.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    SlopeTrick<long long> f;
    int q;
    std::cin >> q;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            long long a, b;
            std::cin >> a >> b;
            f.add_abs(a);
            f.add_all(b);
        } else {
            std::cout << *f.argmin().first << ' ' << f.get_min() << '\n';
        }
    }
}
