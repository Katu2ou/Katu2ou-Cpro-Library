/*
  <下限・上限付き最大流，最小流量，流量範囲>
    有向辺ごとに lower <= flow <= upper を満たす s から t への非負整数流を求める．
    例えば二部マッチングで必ず使いたい頂点には，下限も上限も 1 の辺を張る．

    [使い方] C++17 以上と AtCoder Library を使用．頂点は 0-indexed．Cap は int または long long．
      LowerBoundMaxFlow<Cap> g(n);
      g.add_edge(u, v, lower, upper) は追加した辺の番号を返す．
      g.add_edge(u, v, upper) では lower = 0．lower <= upper なら負の下限・上限も可．
      自己ループ・多重辺も扱える．
      g.flow(s, t, limit) と g.max_flow(s, t, limit) は最大流量，g.min_flow(s, t, limit) は
        最小流量を optional<Cap> で返す．対象は [0, limit]，limit は省略可．
      g.flow_range(s, t, limit) は optional<pair<Cap, Cap>> で {最小流量, 最大流量} を返す．
        区間内の全整数が実行可能．終了時の各辺の流量は最大流に対応する．
        以上の関数は実行不可能なら nullopt．流量 0 で成功する場合と区別する．
      g.flow_exact(s, t, f) はちょうど f 流せるかを bool で返す．成功時にはその流れを復元する．
      g.flow(s, t,F).has_value() : 流量がF以下かつ最小流量制限を満たすフローがあるか判定して，
      存在するならその最大流量を，存在しないならnullptrを返す
      (Fを省略しても良い g.flow(s,t)で判定ができる)
      g.circulation() は全頂点で流入量 = 流出量にできるかを返す．
      g.circulation(b) では各頂点 v で 流出量 - 流入量 = b[v] とする．
      毎回最初から解く．成功後に g.get_edge(i).flow，g.edges() で元の辺の流量を参照できる．
      失敗時は前の解が残るため，先に返り値を確認する．

    [使用例]
      LowerBoundMaxFlow<int> g(3);
      int id = g.add_edge(0, 1, 2, 5);
      g.add_edge(1, 2, 4);
      auto range = g.flow_range(0, 2);  // {2, 4}
      bool ok = g.flow_exact(0, 2, 3);  // true，g.get_edge(id).flow == 3
      auto f = g.flow(0, 2);  // *f == 4，g.get_edge(id).flow == 4
      auto ng = g.flow(0, 2, 1);  // 下限 2 を満たせず nullopt

    [仕組み・計算量]
      各辺に下限を先に流し，頂点ごとの過不足を超始点・超終点で解消する．
      t -> s の補助辺で循環にし，実行可能解を得てから補助辺を消す．
      残余グラフで t -> s に流すと元の流量が減り，s -> t に流すと増える．
      ACL の mf_graph を使用．補助辺を含む頂点数 V，辺数 E に対して O(V^2 E) 時間，O(V + E) 空間．
      容量差と需給の計算・総和は long long に収める．
      https://atcoder.github.io/ac-library/production/document_ja/maxflow.html

    [ローカル検証] tests/flow-test.cpp，tests/abc285-g.cpp
*/

#ifndef KATU2OU_LOWER_BOUND_MAXFLOW_CPP
#define KATU2OU_LOWER_BOUND_MAXFLOW_CPP

#include <atcoder/maxflow>
#include <cassert>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

template <class Cap = long long>
struct LowerBoundMaxFlow {
    struct edge {
        int from, to;
        Cap lower, upper, flow;
    };

    explicit LowerBoundMaxFlow(int n) : n_(n) {}

    int add_edge(int from, int to, Cap lower, Cap upper) {
        assert(0 <= from && from < n_ && 0 <= to && to < n_);
        assert(lower <= upper);
        edges_.push_back({from, to, lower, upper, 0});
        return int(edges_.size()) - 1;
    }
    int add_edge(int from, int to, Cap upper) { return add_edge(from, to, 0, upper); }

    edge get_edge(int i) const { return edges_.at(i); }
    const std::vector<edge>& edges() const { return edges_; }

    std::optional<Cap> flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        return max_flow(s, t, limit);
    }

    std::optional<Cap> max_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        auto result = solve(Goal::maximum, s, t, limit);
        if (!result) return std::nullopt;
        return result->second;
    }

    std::optional<Cap> min_flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        auto result = solve(Goal::minimum, s, t, limit);
        if (!result) return std::nullopt;
        return result->first;
    }

    std::optional<std::pair<Cap, Cap>> flow_range(int s, int t,
                                                  Cap limit = std::numeric_limits<Cap>::max()) {
        return solve(Goal::range, s, t, limit);
    }

    bool flow_exact(int s, int t, Cap f) {
        assert(0 <= s && s < n_ && 0 <= t && t < n_ && s != t && f >= 0);
        std::vector<Cap> b(n_);
        b[s] = f;
        b[t] = -f;
        return circulation(b);
    }

    bool circulation(const std::vector<Cap>& b = {}) {
        assert(b.empty() || int(b.size()) == n_);
        return solve(Goal::circulation, -1, -1, 0, b).has_value();
    }

  private:
    int n_;
    std::vector<edge> edges_;

    enum class Goal { minimum, maximum, range, circulation };

    // 片方の端点だけを求める場合は，もう一方への増流を省略する．
    std::optional<std::pair<Cap, Cap>> solve(Goal goal, int s, int t, Cap limit,
                                              const std::vector<Cap>& balance = {}) {
        assert(goal == Goal::circulation ||
               (0 <= s && s < n_ && 0 <= t && t < n_ && s != t && limit >= 0));
        std::vector<long long> b(balance.begin(), balance.end());
        if (b.empty()) b.resize(n_);
        const int ss = n_, tt = n_ + 1;
        atcoder::mf_graph<long long> g(n_ + 2);
        for (const auto& e : edges_) {
            g.add_edge(e.from, e.to, (long long)e.upper - e.lower);
            b[e.from] -= e.lower;
            b[e.to] += e.lower;
        }
        int back = goal == Goal::circulation ? -1 : g.add_edge(t, s, limit);
        long long supply = 0, demand = 0;
        for (int v = 0; v < n_; ++v) {
            if (b[v] > 0) {
                g.add_edge(ss, v, b[v]);
                supply += b[v];
            } else if (b[v] < 0) {
                g.add_edge(v, tt, -b[v]);
                demand -= b[v];
            }
        }
        if (supply != demand || g.flow(ss, tt, supply) != supply) return std::nullopt;

        long long lo = 0, hi = 0;
        if (back != -1) {
            lo = g.get_edge(back).flow;
            // 補助辺の逆辺も消す．超始点・超終点に接続する辺は飽和済みで増加路に使えない．
            g.change_edge(back, 0, 0);
            if (goal != Goal::maximum) lo -= g.flow(t, s, lo);
            hi = lo;
            if (goal != Goal::minimum) hi += g.flow(s, t, limit - lo);
        }
        for (int i = 0; i < int(edges_.size()); ++i)
            edges_[i].flow = Cap(edges_[i].lower + g.get_edge(i).flow);
        return std::make_pair(Cap(lo), Cap(hi));
    }
};

#endif
