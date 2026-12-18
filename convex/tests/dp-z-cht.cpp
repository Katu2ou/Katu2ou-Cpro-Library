// https://atcoder.jp/contests/dp/tasks/dp_z
#include "../monotone-cht.cpp"
#include <iostream>

int main() {
    int n;
    long long c;
    std::cin >> n >> c;
    MonotoneCHT<long long> cht;
    long long dp = 0;
    for (int i = 0; i < n; ++i) {
        long long h;
        std::cin >> h;
        if (i) dp = cht.get(h) + h*h + c;
        cht.add_line(-2*h, dp + h*h);
    }
    std::cout << dp << '\n';
}
