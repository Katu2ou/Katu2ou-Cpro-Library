/*
<最小シュタイナー木 / Minimum Steiner Tree>
    - 非負重みの無向グラフで，指定した端点を全て連結にする最小費用の辺集合を求める．
      端点以外の頂点を経由できる．最適な辺の復元に加え，各頂点を追加端点にした費用も求める．
    - MinimumSteinerTree<T> の T は費用の型（既定 long long）．頂点番号は 0 始まり．
      到達不能の印に numeric_limits<T>::max() を使うため，有限な費用はこの値未満とする．

[できること]
        - MinimumSteinerTree(int n)
            頂点 0,...,n-1 のグラフを辺なしで初期化する．時間・空間 O(n)．

        - int add_edge(int u, int v, T w)
            u と v の間に費用 w >= 0 の無向辺を 1 本追加し，登録順に 0 始まりの辺番号を返す．
            両方向へ内部で登録するので呼び出しは 1 回でよい．多重辺も別番号になる．償却 O(1)．

        - Result solve(vector<int> terminals) const
            terminals には結びたい頂点番号を入れる．順序は任意で，重複端点は 1 個にまとめる．
            端点が 0 個または 1 個なら費用 0，採用辺は空．接続不能のときは cost が nullopt．
            m 辺，入力長 s，重複を除いた端点数 k として，端点整理に O(s log(s+1)) 時間．
            DP は O(3^k n + 2^k (n+m) log(n+m+1)) 時間，O(2^k n + m) 空間．
            k < 31 が必要で，実際には 2^k × n の表がメモリに収まる小さな k 向け．

    [構造]  Result のメンバ
        - optional<T> cost
            指定端点を全て結ぶ最小費用．if (res.cost) で存在を確認してから *res.cost で値を読む．
        - vector<int> edges
            最適解の 1 つで採用した辺番号の列．番号は add_edge の返り値に対応する．接続不能なら空．
        - vector<optional<T>> with_vertex
            with_vertex[v] は terminals に v を追加した場合の最小費用．接続不能なら nullopt．
            元の端点が空なら全て 0．追加端点の候補ごとに solve を繰り返す必要はない．
        - dp[mask][v] に端点部分集合 mask と v をつなぐ費用を持つ．
            v で 2 つの部分木を併合し，多始点 Dijkstra で接続先を移す．遷移を逆にたどって辺を復元する．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            MinimumSteinerTree<> st(5);
            st.add_edge(0,3,1);
            st.add_edge(1,3,1);
            st.add_edge(2,3,1);
            st.add_edge(3,4,5);
            auto res = st.solve({0,1,2});
            assert(res.cost == 3 && res.edges.size() == 3);  // 頂点 3 で合流
            assert(res.with_vertex[4] == 8);
        }

    [検証]  tests/abc-library/graph.cpp
*/
#ifndef KATU2OU_GRAPH_MINIMUM_STEINER_TREE_CPP
#define KATU2OU_GRAPH_MINIMUM_STEINER_TREE_CPP

#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

template<class T=long long>
class MinimumSteinerTree {
    struct Edge { int to,id; T cost; };
    struct Prev { int from=-1,id=-1; };
    std::vector<std::vector<Edge>> g;
    int next_id=0;
public:
    struct Result {
        std::optional<T> cost;
        std::vector<int> edges;
        std::vector<std::optional<T>> with_vertex;
    };
    explicit MinimumSteinerTree(int n) : g(n) {}
    int add_edge(int u,int v,T w) {
        assert(w>=T{});
        g[u].push_back({v,next_id,w});
        g[v].push_back({u,next_id,w});
        return next_id++;
    }
    Result solve(std::vector<int> terminals) const {
        std::sort(terminals.begin(),terminals.end());
        terminals.erase(std::unique(terminals.begin(),terminals.end()),terminals.end());
        int n=int(g.size()),k=int(terminals.size());
        if (!k) return {T{}, {}, std::vector<std::optional<T>>(n,T{})};
        assert(k<31);
        const T unreachable=std::numeric_limits<T>::max();
        int full=(1<<k)-1;
        std::vector<std::vector<T>> dp(full+1,std::vector<T>(n,unreachable));
        std::vector<std::vector<Prev>> prev(full+1,std::vector<Prev>(n));
        for (int i=0;i<k;++i) dp[1<<i][terminals[i]]=T{};
        for (int mask=1;mask<=full;++mask) {
            auto& d=dp[mask];
            for (int a=(mask-1)&mask;a;a=(a-1)&mask) {
                int b=mask^a;
                if (a>b) continue;
                for (int v=0;v<n;++v) if (dp[a][v]<d[v] && dp[b][v]<d[v]-dp[a][v]) {
                    d[v]=dp[a][v]+dp[b][v];
                    prev[mask][v]={a,-1};
                }
            }
            using State=std::pair<T,int>;
            std::priority_queue<State,std::vector<State>,std::greater<State>> pq;
            for (int v=0;v<n;++v) if (d[v]<unreachable) pq.emplace(d[v],v);
            while (!pq.empty()) {
                auto [dist,v]=pq.top();
                pq.pop();
                if (dist!=d[v]) continue;
                for (auto e:g[v]) if (dist<d[e.to] && e.cost<d[e.to]-dist) {
                    d[e.to]=dist+e.cost;
                    prev[mask][e.to]={v,e.id};
                    pq.emplace(d[e.to],e.to);
                }
            }
        }
        Result ans;
        ans.with_vertex.resize(n);
        for (int v=0;v<n;++v) if (dp[full][v]<unreachable) ans.with_vertex[v]=dp[full][v];
        int r=terminals[0];
        ans.cost=ans.with_vertex[r];
        if (!ans.cost) return ans;
        // 0 費用の経路が重なる場合も，既に接続した頂点間の辺を重ねて採用しない．
        std::vector<bool> used(n);
        used[r]=true;
        std::vector<std::pair<int,int>> todo{{full,r}};
        while (!todo.empty()) {
            auto [mask,v]=todo.back();
            todo.pop_back();
            auto [u,id]=prev[mask][v];
            if (id>=0) {
                if (!used[u]) ans.edges.push_back(id);
                used[u]=true;
                todo.emplace_back(mask,u);
            } else if (u>=0) {
                todo.emplace_back(u,v);
                todo.emplace_back(mask^u,v);
            }
        }
        return ans;
    }
};

#endif
