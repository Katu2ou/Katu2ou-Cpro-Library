// https://atcoder.jp/contests/abc217/tasks/abc217_h
#include "../slope-trick.cpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    SlopeTrick<long long> f;
    // 始点を 1 動かしても被害の改善は高々 n．始点 0 が必ず最適になるようにする．
    f.add_abs(0, n + 1);
    long long last = 0;
    for (int i = 0; i < n; ++i) {
        long long t, x;
        int d;
        std::cin >> t >> d >> x;
        f.shift(last - t, t - last);
        if (d == 0) f.add_a_minus_x(x);
        else f.add_x_minus_a(x);
        last = t;
    }
    std::cout << f.get_min() << '\n';
}
