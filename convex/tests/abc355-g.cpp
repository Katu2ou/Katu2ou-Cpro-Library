// https://atcoder.jp/contests/abc355/tasks/abc355_g
// K 個の選択位置を 0 -> N+1 の経路の内部頂点にする．復元した位置でも目的値を再計算する．
#include "../monge-d-edge-shortest-path.cpp"
#include <cstdlib>
#include <iostream>

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<long long> p(n+1), sum(n+1), weighted(n+1);
    for (int i = 1; i <= n; ++i) {
        std::cin >> p[i];
        sum[i] = sum[i-1] + p[i];
        weighted[i] = weighted[i-1] + i*p[i];
    }
    auto cost = [&](int i, int j) -> long long {
        // 直通辺は K>=1 の解には使わない．全ての Monge 不等式を満たす有限値で補う．
        if (i == 0 && j == n+1) return 2LL*n*sum[n];
        if (i == 0) return j*sum[j] - weighted[j];
        if (j == n+1) return weighted[n] - weighted[i] - i*(sum[n] - sum[i]);
        const int mid = (i+j)/2;
        return weighted[mid] - weighted[i] - i*(sum[mid] - sum[i])
             + j*(sum[j] - sum[mid]) - (weighted[j] - weighted[mid]);
    };
    auto [dist, path] = monge_d_edge_shortest_path(n+2, k+1, cost);
    if (int(path.size()) != k+2 || path.front() != 0 || path.back() != n+1) return 1;
    for (int i = 1; i <= k+1; ++i) if (path[i-1] >= path[i]) return 1;
    long long actual = 0;
    for (int i = 1, j = 1; i <= n; ++i) {
        while (j < k && path[j]+path[j+1] < 2*i) ++j;
        actual += p[i] * std::abs(i-path[j]);
    }
    if (actual != dist) return 1;
    std::cout << actual << '\n';
}
