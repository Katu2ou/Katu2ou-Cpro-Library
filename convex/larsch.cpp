/*
  <LARSCH Algorithm | オンライン Monge DP>
    dp[i] = min_{0 <= j < i} (dp[j] + cost(j, i)) を i の昇順に求める．
    例えば，昇順の座標 x 上で j から i へ (x[i] - x[j])^2 + C で移動する最短路に使える．

    [使い方] C++17 以上．添字は 0-indexed．
      auto [dp, prev] = larsch_dp(n, cost, 0LL);
      n は状態数．dp[0] は第 3 引数（省略時は cost の戻り値型の 0）．
      dp の型は初期値と cost の戻り値の共通型．prev[0] = -1．
      prev[i] は最小値を与える最小の j．復元は i = prev[i] とたどる．
      n = 0 なら両方とも空．cost と dp[j] + cost(j, i) は計算する型に収める．
      十分条件は a < b < c < d で cost(a,c) + cost(b,d) <= cost(a,d) + cost(b,c)．
      負のコストも可．条件の検査は行わない．

    [使用例] AtCoder DP Z - Frog 3
      std::vector<long long> x{1, 2, 3, 4, 5};
      auto [dp, prev] = larsch_dp(5, [&](int j, int i) {
          long long d = x[i] - x[j];
          return d * d + 6;
      });
      // dp[4] == 20，経路 0 -> 2 -> 4

    [行最小値を直接求める場合]
      Larsch solver(n, value);  // value(row, col) は 0 <= col <= row < n で定義
      int j = solver.get_argmin();  // 0 行目から順に 1 回ずつ，計 n 回呼ぶ
      第 i 行の答えは最小値をとる最左列．下三角部分が totally monotone であること．
      すなわち a < b <= r < s で value(r,b) < value(r,a) なら value(s,b) < value(s,a)．
      第 i 行を求める際，未来の行の値も参照するが，参照する列は i 以下．
      第 j 列の値は第 j 行の呼び出し直前までに確定すればよい．
      DP では value(r,j) = dp[j] + cost(j,r+1) とする．

    [計算量] 1 回の評価と比較が O(1) のとき，全体で時間 O(n)，空間 O(n)．
      奇数行を再帰的に解き，偶数行では前後の最小位置の間だけを調べる．
      各段の候補列の追加・削除と走査は合計でその段の行数に比例し，行数は段ごとに半減する．
    [参考] https://noshi91.github.io/Library/algorithm/larsch.cpp.html
    [ローカル検証] tests/convex-test.cpp，tests/dp-z.cpp
*/
#ifndef KATU2OU_LARSCH_CPP
#define KATU2OU_LARSCH_CPP

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

template <class Value>
class Larsch {
    struct Column {
        int original, parent;  // 元の列番号，1 段上での列番号
    };
    struct Level {
        std::vector<Column> cols;
        int best = 0, pending = 0;
    };
    int n_, row_ = 0;
    Value value_;
    std::vector<Level> levels_;

    int column(int depth, int j) const {
        return depth == 0 ? j : levels_[depth].cols[j].original;
    }

    // この段の行 i は元の (i+1)*stride-1 行目に対応する．
    int solve_row(int depth, int i) {
        Level& level = levels_[depth];
        const int stride = 1 << depth, rows = n_ / stride;
        const int row = (i + 1) * stride - 1;
        auto better = [&](int j, int k) {
            return value_(row, column(depth, j)) < value_(row, column(depth, k));
        };

        if (i % 2 == 1) {
            // 直前に求めた，対角成分を除く最小位置と，新しく使える対角成分を比較．
            level.best = better(i, level.pending) ? i : level.pending;
            return level.best;
        }

        int right = i;
        if (i + 1 < rows) {
            // 子の行 k は親の奇数行 2k+1 のうち，列 0..2k を扱う．
            const int k = i / 2;
            auto& stack = levels_[depth + 1].cols;
            for (int j = (i == 0 ? 0 : i - 1); j <= i; ++j) {
                const int x = column(depth, j);
                // 先頭 k 列は過去の回答に使用済み．それより後ろだけを SMAWK と同様に削減．
                while (int(stack.size()) > k) {
                    const int r = int(stack.size()) * (2 * stride) - 1;
                    if (!(value_(r, x) < value_(r, stack.back().original))) break;
                    stack.pop_back();
                }
                if (int(stack.size()) < rows / 2) stack.push_back({x, j});
            }
            const int pos = solve_row(depth + 1, k);
            level.pending = right = stack[pos].parent;
        }
        // 最後に偶数行だけが残る場合は対角成分まで走査する．
        for (int j = level.best + 1; j <= right; ++j) {
            if (better(j, level.best)) level.best = j;
        }
        return level.best;
    }

public:
    explicit Larsch(int n, Value value) : n_(n), value_(std::move(value)) {
        assert(n >= 0);
        for (int rows = n; rows > 0; rows /= 2) {
            levels_.emplace_back();
            if (rows != n) levels_.back().cols.reserve(rows);
        }
    }

    int get_argmin() {
        assert(row_ < n_);
        return solve_row(0, row_++);
    }
};

template <class Cost, class Init = std::decay_t<std::invoke_result_t<Cost&, int, int>>>
auto larsch_dp(int n, Cost cost, Init initial = Init{}) {
    using T = std::common_type_t<Init, std::invoke_result_t<Cost&, int, int>>;
    assert(n >= 0);
    std::vector<T> dp(n, initial);
    std::vector<int> prev(n, -1);
    auto value = [&](int row, int j) -> T { return dp[j] + cost(j, row + 1); };
    Larsch solver(n > 0 ? n - 1 : 0, value);
    for (int i = 1; i < n; ++i) {
        prev[i] = solver.get_argmin();
        dp[i] = value(i - 1, prev[i]);
    }
    return std::make_pair(std::move(dp), std::move(prev));
}

#endif
