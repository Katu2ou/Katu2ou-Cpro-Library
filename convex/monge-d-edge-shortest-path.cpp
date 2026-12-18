/*
  <Monge グラフの d 辺最短路 | Alien DP + LARSCH>
    頂点 0,...,n-1，辺 i -> j (i < j) を全て持つ完全 DAG を対象とする．
    0 から n-1 まで，ちょうど d 本の辺を使う最小費用と，その経路を求める．

    [使い方] C++17 以上（GCC / Clang）．同じフォルダの larsch.cpp に依存する．
      auto [dist, path] = monge_d_edge_shortest_path(n, d, cost);
        dist は __int128，path は両端を含む長さ d+1 の vector<int>．最適経路を 1 本返す．
      auto dist = monge_d_edge_shortest_distance(n, d, cost);
        最小費用 (__int128) だけが必要なときに使う．経路復元の処理を省略する．
      n は頂点数．1 <= d < n または (n,d) = (1,0) が必要．後者の経路は {0}．
      cost(i,j) は i < j に対する整数の辺重みを返す関数．負辺・同率最適解も可．
      任意の a < b < c < e で cost(a,c)+cost(b,e) <= cost(a,e)+cost(b,c) を仮定する．
      Monge 性は検査しない．cost の内部での積などは呼び出し側で十分な型に拡張する．
      64 bit 以下の整数重みなら内部の和・差・積は __int128 に収まる．さらに大きい重みを
      使う場合はペナルティの探索幅や途中の DP 値まで含めて __int128 に収めること．

    [使用例] 長さ 6 の区間を 3 分割し，長さの二乗和を最小化する．
      auto cost = [](int i, int j) { return 1LL * (j-i) * (j-i); };
      auto [dist, path] = monge_d_edge_shortest_path(7, 3, cost);
      // dist == 12，path == {0, 2, 4, 6}．出力時は範囲内なら (long long)dist とする．

    [計算量] C = max |cost(i,j)|，辺重みの取得が O(1) のとき，
      復元の有無によらず時間 O(n log(C+2))，追加空間 O(n)．C の指定や行列の構築は不要．
      1 回の緩和問題は O(n)．最適ペナルティ決定後の復元は追加 O(n) 時間以内．

    [仕組み] 辺数に関する最小費用は離散凸．全辺に整数 λ を加え，最短路のうち
      最少の辺数が d 以下になる最小の λ を探す．このとき最多の辺数は d 以上．
      同率で辺数が d を飛び越えたら，最少・最多の 2 経路からちょうど d 辺の経路を作る．
    [参考] https://noshi91.github.io/algorithm-encyclopedia/d-edge-shortest-path-monge
    [ローカル検証] tests/monge-d-edge-test.cpp，tests/abc355-g.cpp
*/
#ifndef KATU2OU_MONGE_D_EDGE_SHORTEST_PATH_CPP
#define KATU2OU_MONGE_D_EDGE_SHORTEST_PATH_CPP

#ifndef KATU2OU_LARSCH_CPP
#include "larsch.cpp"
#endif
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>

namespace monge_d_edge_detail {
using Wide = __int128;

template <class Cost>
Wide solve(int n, int d, Cost& cost, std::vector<int>* path) {
    using Weight = std::decay_t<decltype(cost(0, 1))>;
    static_assert(std::numeric_limits<Weight>::is_integer, "Monge edge weights must be integers");
    assert((n == 1 && d == 0) || (1 <= d && d < n));
    const int t = n - 1;
    auto w = [&](int i, int j) -> Wide { return cost(i, j); };
    if (d == t) {
        if (path) {
            path->resize(n);
            std::iota(path->begin(), path->end(), 0);
        }
        Wide sum = 0;
        for (int i = 0; i < t; ++i) sum += w(i, i + 1);
        return sum;
    }
    if (d == 1) {
        if (path) *path = {0, t};
        return w(0, t);
    }

    // i -> k に j を挿入する利得 w(i,k)-w(i,j)-w(j,k) は Monge 性により
    // j を固定して区間 [i,k] を広げるほど増える（広義）．全利得の最小・最大を線形走査．
    // 下端では全頂点を通る経路，上端では直通辺が最適解の一つになる．
    const Wide direct = w(0, t);
    Wide lo = w(0, 2) - w(0, 1) - w(1, 2);
    Wide hi = direct - w(0, 1) - w(1, t);
    for (int j = 2; j < t; ++j) {
        lo = std::min(lo, w(j - 1, j + 1) - w(j - 1, j) - w(j, j + 1));
        hi = std::max(hi, direct - w(0, j) - w(j, t));
    }

    std::vector<Wide> dp(n);
    std::vector<int> edges(n), prev(path ? n : 0);
    // 同額なら sign=+1 で辺数最少，-1 で最多．第 2 成分も列ごとの定数なので
    // 辞書順で比較しても Monge 性が保たれる．λ は遷移先ごとに最後に足す．
    auto run = [&](Wide penalty, int sign) {
        Larsch solver(t, [&](int row, int j) -> std::pair<Wide, int> {
            return {dp[j] + w(j, row + 1), sign * edges[j]};
        });
        for (int i = 1; i <= t; ++i) {
            const int j = solver.get_argmin();
            dp[i] = dp[j] + w(j, i) + penalty;
            edges[i] = edges[j] + 1;
            if (path) prev[i] = j;
        }
        return edges[t];
    };
    auto trace = [&]() {
        std::vector<int> p(edges[t] + 1);
        p.back() = t;
        for (int i = edges[t]; i > 0; --i) p[i - 1] = prev[p[i]];
        return p;
    };

    while (lo < hi) {
        const Wide mid = lo + (hi - lo) / 2;
        const int cnt = run(mid, +1);
        if (cnt == d) {
            if (path) *path = trace();
            return dp[t] - mid * d;
        }
        if (cnt > d) lo = mid + 1;
        else hi = mid;
    }

    const int a = run(lo, +1);
    const Wide answer = dp[t] - lo * d;
    if (!path) return answer;
    auto p = trace();
    if (a == d) {
        *path = std::move(p);
        return answer;
    }

    // p は a 辺，q は b 辺．q の先頭と p の末尾を使い，p より h=d-a 辺多くする．
    const int b = run(lo, -1);
    assert(a < d && d <= b);
    auto q = trace();
    if (b == d) {
        *path = std::move(q);
        return answer;
    }
    const int h = d - a;
    int i = 1;
    while (q[i + h] > p[i]) ++i;  // i=a までに必ず止まる
    // p[i-1] < q[i+h-1] < q[i+h] <= p[i]．この 2 辺の終点を交換すると，
    // Monge 性から合計費用は増えない．交換前の 2 経路がともに最短なので交換後も最短．
    path->reserve(d + 1);
    path->assign(q.begin(), q.begin() + i + h);
    path->insert(path->end(), p.begin() + i, p.end());
    return answer;
}
}  // namespace monge_d_edge_detail

template <class Cost>
std::pair<__int128, std::vector<int>> monge_d_edge_shortest_path(int n, int d, Cost&& cost) {
    std::vector<int> path;
    const auto dist = monge_d_edge_detail::solve(n, d, cost, &path);
    return {dist, std::move(path)};
}

template <class Cost>
__int128 monge_d_edge_shortest_distance(int n, int d, Cost&& cost) {
    return monge_d_edge_detail::solve(n, d, cost, nullptr);
}

#endif
