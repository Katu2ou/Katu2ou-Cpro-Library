// https://atcoder.jp/contests/dp/tasks/dp_z
#include "../larsch.cpp"
#include <iostream>

int main() {
    int n;
    long long c;
    std::cin >> n >> c;
    std::vector<long long> h(n);
    for (auto& x : h) std::cin >> x;
    auto result = larsch_dp(n, [&](int j, int i) {
        const long long d = h[i] - h[j];
        return d * d + c;
    });
    std::cout << result.first.back() << '\n';
}
