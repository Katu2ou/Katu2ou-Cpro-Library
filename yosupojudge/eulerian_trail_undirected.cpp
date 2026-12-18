/*
  <Eulerian Trail (Undirected)>
    eulerian_trail(n, edges, false, &ids) で全辺をちょうど一度通る頂点列と辺番号列を求める．
    自己ループと多重辺に対応．存在しないときは空の頂点列を返す．時間・空間ともに O(N + M)．

    [利用方法]
    頂点は 0 始まり．各辺を 1 回ずつ入力し，末尾の main() のように呼び出す．
    使用ライブラリ  graph/eulerian-trail.cpp
    https://judge.yosupo.jp/problem/eulerian_trail_undirected

    [関数の引数と返り値]
      main() → int  無向オイラー路の有無と，存在時の頂点列・辺番号列を出力する．正常終了時は 0．
      eulerian_trail(int n, const vector<pair<int, int>>& edges, bool directed, vector<int>* ids = nullptr) → vector<int>
        directed で有向・無向を指定する．オイラー路の頂点列を返し，なければ空列．ids に辺番号も格納できる．
      print(const vector<int>& a) → void  列の要素を空白区切りで出力する．
*/

/*
  <オイラー路の構成 (Hierholzer 法)>
    - eulerian_trail(n, edges, directed) は全ての辺をちょうど 1 回ずつ通る
      路の頂点列を 1 つ返す．時間・空間計算量はともに O(N + M)．
    - 頂点は 0..n-1．edges には各辺 (u, v) を 1 回だけ入れる．
      directed が false なら無向辺，true なら u から v への有向辺．
      自己ループ・多重辺・孤立点があってもよい．
    - 返り値の長さは M + 1．閉路の場合は始点を末尾にも含む．
      路が存在しない場合と n == 0 の場合は空配列，n > 0 で辺がない場合は {0}．
    - 第 4 引数に &ids を渡すと，通る順に edges の添字を ids に格納する．
      ids[i] が頂点列の i 番目と i+1 番目を結ぶ．失敗時は ids も空になる．

    [使用例]
        vector<pair<int, int>> edges = {{0, 1}, {2, 1}};
        auto path = eulerian_trail(3, edges, false);  // {0, 1, 2}
        auto none = eulerian_trail(3, edges, true);   // {}

    [verified at]
        - https://judge.yosupo.jp/problem/eulerian_trail_undirected
        - https://judge.yosupo.jp/problem/eulerian_trail_directed
        - tests/eulerian-trail-test.cpp
*/

#include <algorithm>
#include <utility>
#include <vector>

std::vector<int> eulerian_trail(int n, const std::vector<std::pair<int, int>>& edges,
                                bool directed, std::vector<int>* ids = nullptr) {
    if (ids) ids->clear();
    if (n == 0) return {};
    if (edges.empty()) return {0};

    std::vector<std::vector<std::pair<int, int>>> adj(n);
    std::vector<int> degree(n);  // 無向なら次数，有向なら出次数 - 入次数
    for (int i = 0; i < (int)edges.size(); ++i) {
        auto [u, v] = edges[i];
        adj[u].emplace_back(v, i);
        ++degree[u];
        if (directed) {
            --degree[v];
        } else {
            adj[v].emplace_back(u, i);
            ++degree[v];
        }
    }

    // 閉路なら任意の辺の始点から，開いた路なら次数条件で決まる端点から始める．
    int start = edges.front().first;
    int candidates = 0;
    for (int v = 0; v < n; ++v) {
        if (directed && (degree[v] < -1 || degree[v] > 1)) return {};
        if (directed ? degree[v] == 1 : degree[v] % 2 == 1) {
            if (++candidates == 1) start = v;
        }
    }
    // 有向では次数差の総和は 0，無向では奇数次数の頂点数は偶数．
    if (candidates > (directed ? 1 : 2)) return {};

    std::vector<char> used(edges.size());
    std::vector<std::pair<int, int>> stack;  // (頂点，そこに来た辺の番号)
    std::vector<int> path;
    stack.reserve(edges.size() + 1);
    path.reserve(edges.size() + 1);
    stack.emplace_back(start, -1);
    while (!stack.empty()) {
        auto [v, in] = stack.back();
        if (adj[v].empty()) {
            // 行き止まりから順に路の末尾が確定する．
            path.push_back(v);
            if (ids && in != -1) ids->push_back(in);
            stack.pop_back();
        } else {
            auto [to, id] = adj[v].back();
            adj[v].pop_back();
            if (used[id]) continue;  // 無向辺の逆向きの分を飛ばす
            used[id] = true;
            stack.emplace_back(to, id);
        }
    }
    if (path.size() != edges.size() + 1) {  // 別の連結成分に辺が残った
        if (ids) ids->clear();
        return {};
    }
    std::reverse(path.begin(), path.end());
    if (ids) std::reverse(ids->begin(), ids->end());
    return path;
}

#include <iostream>

void print(const std::vector<int>& a) {
    for (int i = 0; i < (int)a.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << a[i];
    }
    std::cout << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::vector<std::pair<int, int>> edges(m);
        for (auto& [u, v] : edges) std::cin >> u >> v;
        std::vector<int> ids;
        auto path = eulerian_trail(n, edges, false, &ids);
        if (path.empty()) {
            std::cout << "No\n";
        } else {
            std::cout << "Yes\n";
            print(path);
            print(ids);
        }
    }
}
