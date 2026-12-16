/*
  <フロー分解>
    s から t への整数フローを，単純な s-t パスと単純閉路に分解する．
    ACL の mf_graph / mcf_graph，LowerBoundMaxFlow，LowerBoundMinCostFlow，
    DynamicMaxFlow のいずれも，フローを求めた後に使える．辺の流量は書き換えない．

    [使い方] C++17 以上．頂点・辺は 0-indexed．
      auto [paths, cycles] = decompose_flow(g, s, t);
      各要素は {流量, 通過順の辺番号列}．同じパスに 10^9 流れた場合も 1 組にまとめる．
      元の辺 i の流量が負の場合，逆向きに通ることを -i-1 で表す．
      多重辺・自己ループ・s から到達できない閉路も復元する．
      s != t，総流量は非負，各辺の流量の絶対値と総流量は long long に収める．
      途中の頂点で流量保存が成り立たない場合などは invalid_argument を投げる．

    [使用例]
      atcoder::mf_graph<int> g(3);
      g.add_edge(0, 1, 5);
      g.add_edge(1, 2, 3);
      g.flow(0, 2);
      auto [paths, cycles] = decompose_flow(g, 0, 2);
      // paths = {{3, {0, 1}}}，cycles は空

    [仕組み・計算量]
      t -> s に総流量を戻して循環にし，歩いて同じ頂点を再訪するたびに閉路を取り出す．
      補助辺を含む閉路からその辺を除くと s-t パスになる．各回で少なくとも 1 辺を使い切る．
      出力する辺番号の総数を L として，時間・空間とも O(V+E+L)．再帰は使わない．

    [ローカル検証] tests/flow-test.cpp，tests/dynamic-maxflow-test.cpp，tests/bipartitematching.cpp
*/

#ifndef KATU2OU_FLOW_DECOMPOSITION_CPP
#define KATU2OU_FLOW_DECOMPOSITION_CPP

#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

struct FlowDecomposition {
    using Part = std::pair<long long, std::vector<int>>;
    std::vector<Part> paths, cycles;
};

template <class Graph>
FlowDecomposition decompose_flow(Graph& g, int s, int t) {
    if (s < 0 || t < 0 || s == t) throw std::invalid_argument("invalid terminals");
    const auto& edges = g.edges();
    const int m = int(edges.size());
    int n = std::max(s, t) + 1;
    for (const auto& e : edges) n = std::max(n, std::max(e.from, e.to) + 1);

    std::vector<std::vector<int>> out(n);
    std::vector<__int128_t> balance(n);
    std::vector<int> to(m + 1);
    std::vector<long long> left(m + 1);
    for (int i = 0; i < m; ++i) {
        const auto& e = edges[i];
        if (!e.flow) continue;
        int u = e.from, v = e.to;
        long long f = e.flow;
        if (f < 0) {
            if (f == std::numeric_limits<long long>::min()) throw std::overflow_error("edge flow");
            std::swap(u, v);
            f = -f;
        }
        out[u].push_back(i);
        to[i] = v;
        left[i] = f;
        balance[u] += f;
        balance[v] -= f;
    }
    if (balance[s] < 0 || balance[s] != -balance[t]) throw std::invalid_argument("invalid s-t flow");
    for (int v = 0; v < n; ++v)
        if (v != s && v != t && balance[v]) throw std::invalid_argument("unbalanced vertex");
    if (balance[s] > std::numeric_limits<long long>::max()) throw std::overflow_error("total flow");
    out[t].push_back(m);
    to[m] = s;
    left[m] = (long long)balance[s];

    FlowDecomposition result;
    std::vector<int> pos(n, -1), walk;
    for (int root = 0; root < n; ++root) {
        if (out[root].empty()) continue;
        int v = root;
        pos[v] = 0;
        while (!out[v].empty()) {
            int id = out[v].back();
            if (!left[id]) {
                out[v].pop_back();
                continue;
            }
            walk.push_back(id);
            v = to[id];
            if (pos[v] == -1) {
                pos[v] = int(walk.size());
                continue;
            }
            // walk の末尾だけを閉路として取り出し，それ以前の道は次の探索に残す．
            int begin = pos[v];
            std::vector<int> ids(walk.begin() + begin, walk.end());
            walk.resize(begin);
            long long f = left[id];
            for (int i : ids) f = std::min(f, left[i]);
            for (int i : ids) {
                left[i] -= f;
                pos[to[i]] = -1;
            }
            pos[v] = begin;
            auto it = std::find(ids.begin(), ids.end(), m);
            bool path = it != ids.end();
            if (path) {
                std::rotate(ids.begin(), it + 1, ids.end());
                ids.pop_back();
            }
            for (int& i : ids) if (edges[i].flow < 0) i = -i - 1;
            (path ? result.paths : result.cycles).emplace_back(f, std::move(ids));
        }
        pos[root] = -1;
    }
    return result;
}

#endif
