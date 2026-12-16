/*
  <負辺除去・最小流量制限付き最小費用流と slope>
    各辺に流量の下限・上限と単位費用を指定できる．負の費用，負閉路，自己ループ，多重辺も可．
    s-t パスと無関係な閉路を含め，全辺の flow * cost の総和を最小化する．

    [使い方] C++17 以上と AtCoder Library を使用．頂点は 0-indexed．
      同じフォルダーの lower-bound-maxflow.cpp を自動で読み込む．
      1 ファイルに貼る場合は lower-bound-maxflow.cpp を先に貼る．
      LowerBoundMinCostFlow<Cap, Cost> g(n);
      g.add_edge(u, v, lower, upper, cost) は追加した辺の番号を返す．
      g.add_edge(u, v, upper, cost) では lower = 0．
      g.flow(s, t, limit) は [0, limit] 内で流量を最大にし，その中で費用を最小にする．
        返り値は optional<pair<Cap, Cost>>（流量，費用）．limit は省略可．
      g.flow_exact(s, t, f) はちょうど f 流すときの最小費用を optional<Cost> で返す．
      g.slope(s, t, limit) は [0, limit] の実行可能な流量 f と最小費用 C(f) の折れ線を
        vector<pair<Cap, Cost>> で返す．limit は省略可．実行不可能なら空配列．
        最小流量から昇順に，端点と傾きが変わる点だけを含む．先頭は (0, 0) とは限らない．
        終了時の各辺は最後の点（最大流量の最小費用解）に対応する．
      g.cost_at_flow(points, f) は slope の返り値から C(f) を二分探索と線形補間で求める．
        返り値は optional<Cost>．範囲外なら nullopt．元のグラフの流量は変更しない．
      g.circulation(b) は各頂点で 流出量 - 流入量 = b[v] を満たす最小費用を返す．
        b を省略すると全頂点の需給は 0．flow，flow_exact，circulation は実行不可能なら nullopt．
      毎回最初から解く．成功後の g.get_edge(i).flow，g.edges() は変換前の向きでの流量．
      失敗時は前の解が残るため，先に返り値を確認する．
      g.potential() は残余辺の cost + p[from] - p[to] が非負になる p を O(NM) で求める．

    [使用例]
      LowerBoundMinCostFlow<int, long long> g(2);
      int id = g.add_edge(0, 1, 1, 3, -4);
      g.add_edge(0, 1, 2, 5);
      auto c = g.flow_exact(0, 1, 4);  // *c == -7，g.get_edge(id).flow == 3
      auto ans = g.flow(0, 1);        // ans->first == 5，ans->second == -2
      auto points = g.slope(0, 1);    // {{1, -4}, {3, -12}, {5, -2}}
      auto c2 = g.cost_at_flow(points, 2);  // *c2 == -8

    [負辺除去]
      単価 c < 0 の辺 u -> v は上限 U まで流した状態を基準にする．
      v -> u に単価 -c で x 戻すと元の流量は U-x，費用は U*c + x*(-c)．
      下限 L があるので戻せるのは U-L まで．基準を変えた分の過不足を ACL の mcf_graph で解消する．
      実装では各段階で，この操作を d 単位で動かせる残余辺の換算費用に対して行う．
      各頂点の需給は変えないため，換算費用と元の費用で解の優劣は変わらない．
      最終費用は復元した元の辺から計算するので，定数項 U*c の補正は呼び出し側では不要．

    [計算量・制約]
      最初に下限付き最大流で実行可能解を求める．以後は容量スケーリングで最適化する．
      N 頂点 M 辺，U = max(upper - lower) として，最適化は
      O((M+1)(N+M) log(N+M+2) log(U+2)) 時間，O(N+M) 空間．
      slope は最小流量で最適化してから ACL の slope を 1 回呼ぶ．流量の幅を F として
      追加で O(NM + (F+1)(N+M) log(N+M+2)) 時間．最大流量の費用だけ欲しいときは flow を使う．
      Cap は int または long long．容量差・需給とその総和は long long に収める．
      費用の途中計算は __int128_t，最終費用は Cost に収める（大きい場合は __int128_t を指定）．
      https://atcoder.github.io/ac-library/production/document_ja/mincostflow.html

    [ローカル検証] tests/flow-test.cpp，tests/min_cost_b_flow.cpp，tests/assignment.cpp，tests/abc247-g.cpp
*/

#ifndef KATU2OU_MINCOSTFLOW_NEGATIVE_CPP
#define KATU2OU_MINCOSTFLOW_NEGATIVE_CPP

#ifndef KATU2OU_LOWER_BOUND_MAXFLOW_CPP
#include "lower-bound-maxflow.cpp"
#endif
#include <atcoder/mincostflow>
#include <algorithm>
#include <cstdint>
#include <utility>

template <class Cap = long long, class Cost = long long>
struct LowerBoundMinCostFlow {
    struct edge {
        int from, to;
        Cap lower, upper, flow;
        Cost cost;
    };

    explicit LowerBoundMinCostFlow(int n) : n_(n) {}

    int add_edge(int from, int to, Cap lower, Cap upper, Cost cost) {
        assert(0 <= from && from < n_ && 0 <= to && to < n_);
        assert(lower <= upper);
        edges_.push_back({from, to, lower, upper, 0, cost});
        return int(edges_.size()) - 1;
    }
    int add_edge(int from, int to, Cap upper, Cost cost) {
        return add_edge(from, to, 0, upper, cost);
    }

    edge get_edge(int i) const { return edges_.at(i); }
    const std::vector<edge>& edges() const { return edges_; }

    std::optional<std::pair<Cap, Cost>> flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        auto g = bounds();
        auto f = g.flow(s, t, limit);
        if (!f) return std::nullopt;
        return std::make_pair(*f, minimize(g));
    }

    std::optional<Cost> flow_exact(int s, int t, Cap f) {
        auto g = bounds();
        if (!g.flow_exact(s, t, f)) return std::nullopt;
        return minimize(g);
    }

    using Curve = std::vector<std::pair<Cap, Cost>>;

    Curve slope(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        auto g = bounds();
        auto lo = g.min_flow(s, t, limit);
        if (!lo) return {};
        Cost base = minimize(g);
        if (*lo == limit) return {{*lo, base}};

        // 最小流量の最適解から始めると，残余グラフの全辺を非負に換算できる．
        auto p = potential();
        Residual h(n_, edges_, p, 1);
        Curve points;
        // 追加流量 x の経路上でポテンシャルの差は始点と終点の分だけが残る．
        for (auto [x, y] : h.graph.slope(s, t, limit - *lo)) {
            Wide cost = Wide(base) + y + x * (p[t] - p[s]);
            assert(std::numeric_limits<Cost>::min() <= cost && cost <= std::numeric_limits<Cost>::max());
            points.emplace_back(Cap(*lo + x), Cost(cost));
        }
        h.apply(edges_, 1);
        return points;
    }

    static std::optional<Cost> cost_at_flow(const Curve& points, Cap f) {
        if (points.empty() || f < points.front().first || f > points.back().first)
            return std::nullopt;
        auto it = std::lower_bound(points.begin(), points.end(), f,
                                   [](const auto& point, Cap x) { return point.first < x; });
        if (it->first == f) return it->second;
        auto [x, y] = *(it - 1);
        Wide unit = (Wide(it->second) - y) / (it->first - x);
        return Cost(y + unit * (f - x));
    }

    std::optional<Cost> circulation(const std::vector<Cap>& b = {}) {
        auto g = bounds();
        if (!g.circulation(b)) return std::nullopt;
        return minimize(g);
    }

    std::vector<__int128_t> potential() const { return residual_potential(1); }

  private:
    using Wide = __int128_t;
    int n_;
    std::vector<edge> edges_;

    // d 単位で使える残余辺だけを ACL に渡し，元の辺番号と向きを保存する．
    struct Residual {
        atcoder::mcf_graph<long long, Wide> graph;
        std::vector<std::pair<int, int>> arcs;

        Residual(int n, const std::vector<edge>& es, const std::vector<Wide>& p, long long d)
            : graph(n) {
            for (int i = 0; i < int(es.size()); ++i) {
                const auto& e = es[i];
                Wide w = e.cost + p[e.from] - p[e.to];
                long long up = ((long long)e.upper - e.flow) / d;
                long long down = ((long long)e.flow - e.lower) / d;
                if (up) {
                    graph.add_edge(e.from, e.to, up, w);
                    arcs.emplace_back(i, 1);
                }
                if (down) {
                    graph.add_edge(e.to, e.from, down, -w);
                    arcs.emplace_back(i, -1);
                }
            }
        }

        void apply(std::vector<edge>& es, long long d) {
            for (int j = 0; j < int(arcs.size()); ++j) {
                auto [i, sign] = arcs[j];
                es[i].flow += sign * graph.get_edge(j).flow * d;
            }
        }
    };

    LowerBoundMaxFlow<Cap> bounds() const {
        LowerBoundMaxFlow<Cap> g(n_);
        for (const auto& e : edges_) g.add_edge(e.from, e.to, e.lower, e.upper);
        return g;
    }

    // 全頂点を距離 0 で初期化した Bellman-Ford．最適化済みの残余グラフには負閉路がない．
    std::vector<Wide> residual_potential(long long d) const {
        std::vector<Wide> p(n_);
        for (int k = 1; k < n_; ++k) {
            bool changed = false;
            for (const auto& e : edges_) {
                int u = e.from, v = e.to;
                if ((long long)e.upper - e.flow >= d && p[v] > p[u] + e.cost) {
                    p[v] = p[u] + e.cost;
                    changed = true;
                }
                if ((long long)e.flow - e.lower >= d && p[u] > p[v] - e.cost) {
                    p[u] = p[v] - e.cost;
                    changed = true;
                }
            }
            if (!changed) break;
        }
        return p;
    }

    Cost minimize(const LowerBoundMaxFlow<Cap>& g) {
        long long step = 1;
        for (int i = 0; i < int(edges_.size()); ++i) {
            auto& e = edges_[i];
            e.flow = g.get_edge(i).flow;
            while (step <= ((long long)e.upper - e.lower) / 2) step *= 2;
        }
        std::vector<Wide> p(n_);
        // d 単位の循環だけを加えて最適化．前段の 2d 単位では負の残余辺がないので，
        // 新たに負になる向きの残余容量は d 単位で高々 1．各段の必要流量は高々 M．
        for (long long d = step; d; d /= 2) {
            std::vector<long long> b(n_);
            for (auto& e : edges_) {
                int u = e.from, v = e.to;
                long long up = ((long long)e.upper - e.flow) / d;
                long long down = ((long long)e.flow - e.lower) / d;
                Wide w = e.cost + p[u] - p[v];
                // 負の向きに先に流し切る．単価 0 なら両方向をそのまま残す．
                long long push = w < 0 ? up : (w > 0 ? -down : 0);
                e.flow += push * d;
                b[u] -= push;
                b[v] += push;
            }
            long long need = 0;
            for (auto x : b) if (x > 0) need += x;
            if (!need) continue;

            const int ss = n_, tt = n_ + 1;
            Residual h(n_ + 2, edges_, p, d);
            for (int v = 0; v < n_; ++v) {
                if (b[v] > 0) h.graph.add_edge(ss, v, b[v], 0);
                if (b[v] < 0) h.graph.add_edge(v, tt, -b[v], 0);
            }
            // 直前の実行可能解に戻す方法が必ずある．
            auto res = h.graph.flow(ss, tt, need);
            assert(res.first == need);
            h.apply(edges_, d);
            // 換算費用 0 の辺だけを使った場合，新しく生じる逆辺の換算費用も 0．
            if (d > 1 && res.second != 0) p = residual_potential(d);
        }
        Wide cost = 0;
        for (const auto& e : edges_) cost += Wide(e.flow) * e.cost;
        assert(std::numeric_limits<Cost>::min() <= cost && cost <= std::numeric_limits<Cost>::max());
        return Cost(cost);
    }
};

#endif
