/*
  <Strongly Connected Components (Incremental)>
    有向辺を追加した各時点で，同じ強連結成分内の頂点対の重みの積を合計する．
    追加時刻の分割統治で各辺の両端が初めて同一成分になる時刻を求める．
    incremental_scc(n,edges) が時刻別に返す併合を Union-Find に反映する．O((N+M) log(M+1))．

    深い有向グラフに備え，SCC の DFS は明示的なスタックで処理する．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/scc.cpp, aclibrary-algo/dsu.cpp, fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/incremental_scc

    [関数の引数と返り値]
      main() → int  有向辺の追加ごとに同一強連結成分内の頂点対の重みの積和を出力する．正常終了時は 0．
      incremental_scc(int n, const vector<pair<int, int>>& edges) → vector<vector<int>>
        辺の追加時刻ごとに，両端が初めて同じ強連結成分になる辺の番号をまとめた列．
      rec(auto&& self, int l, int r, vector<Arc> e)（incremental_scc 内） → void
        時刻範囲 [l,r] を二分し辺集合 e を併合時刻ごとに振り分ける．

    acl::scc_graph
      scc_graph()  既定の初期状態を作る．
      scc_graph(int n)  指定された頂点数で辺のないグラフを作る．
      add_edge(int from, int to) → void  from から to へ有向辺を追加する．
      scc() → vector<vector<int>>  強連結成分ごとの頂点列をトポロジカル順に並べたもの．

    acl::dsu
      dsu()  既定の初期状態を作る．
      dsu(int n)  n 個の独立な集合を作る．
      merge(int a, int b) → int  a,b を含む集合を併合し代表を返す．
      same(int a, int b) → bool  a,b が同じ集合か．
      leader(int a) → int  a の属する集合の代表．探索した経路を圧縮する．
      size(int a) → int  a が属する集合の要素数．
      groups() → vector<vector<int>>  連結成分ごとの要素列．

    LazyMontgomeryModInt
      get_r() → u32  Montgomery 還元用の法の逆元．
      LazyMontgomeryModInt()  既定の初期状態を作る．
      LazyMontgomeryModInt(const int64_t& b)  整数 b を現在の法で Montgomery 表現に直す．
      reduce(const u64& b) → u32  積 b を Montgomery 還元した値．
      pow(u64 n) → mint  自身を指定された非負整数乗にした剰余．
      inverse() → mint  法と互いに素な値の乗法逆元．
      get() → u32  通常の整数表示に戻した非負の剰余．
      get_mod() → u32  現在の法．
      operator+= / operator-= / operator*= / operator/=(const mint& b) → mint&  左辺を更新してその参照を返す．
      operator+ / operator- / operator* / operator/(const mint& b) → mint  法の下での演算結果．
      operator== / operator!=(const mint& b) → bool  左右の値を比較した真偽値．
      operator-() → mint  符号を反転した値．
      operator+() → mint  自身と同じ値．
      operator<<(ostream& os, const mint& b) → ostream&  値を出力して出力ストリームを返す．
      operator>>(istream& is, mint& b) → istream&  値を読み込んで入力ストリームを返す．

    acl::internal::csr
      csr(int n, const vector<pair<int, E>>& edges)  n 頂点の辺列 edges を始点別に詰める．

    acl::internal::scc_graph
      scc_graph(int n)  指定された頂点数で辺のないグラフを作る．
      num_vertices() → int  グラフの頂点数．
      add_edge(int from, int to) → void  from から to へ有向辺を追加する．
      scc_ids() → pair<int, vector<int>>  (強連結成分数, 各頂点のトポロジカル順の成分番号列)．
      enter(int v)（scc_ids 内） → void  頂点 v の訪問順を決めて探索スタックに積む．
      scc() → vector<vector<int>>  強連結成分ごとの頂点列をトポロジカル順に並べたもの．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


#include <bits/stdc++.h>
using namespace std;
template <uint32_t mod>
struct LazyMontgomeryModInt {
  using mint = LazyMontgomeryModInt;
  using i32 = int32_t;
  using u32 = uint32_t;
  using u64 = uint64_t;

  static constexpr u32 get_r() {
    u32 ret = mod;
    for (i32 i = 0; i < 4; ++i) ret *= 2 - mod * ret;
    return ret;
  }

  static constexpr u32 r = get_r();
  static constexpr u32 n2 = -u64(mod) % mod;
  static_assert(mod < (1 << 30), "invalid, mod >= 2 ^ 30");
  static_assert((mod & 1) == 1, "invalid, mod % 2 == 0");
  static_assert(r * mod == 1, "this code has bugs.");

  u32 a;

  constexpr LazyMontgomeryModInt() : a(0) {}
  constexpr LazyMontgomeryModInt(const int64_t &b)
      : a(reduce(u64(b % mod + mod) * n2)){};

  static constexpr u32 reduce(const u64 &b) {
    return (b + u64(u32(b) * u32(-r)) * mod) >> 32;
  }

  constexpr mint &operator+=(const mint &b) {
    if (i32(a += b.a - 2 * mod) < 0) a += 2 * mod;
    return *this;
  }

  constexpr mint &operator-=(const mint &b) {
    if (i32(a -= b.a) < 0) a += 2 * mod;
    return *this;
  }

  constexpr mint &operator*=(const mint &b) {
    a = reduce(u64(a) * b.a);
    return *this;
  }

  constexpr mint &operator/=(const mint &b) {
    *this *= b.inverse();
    return *this;
  }

  constexpr mint operator+(const mint &b) const { return mint(*this) += b; }
  constexpr mint operator-(const mint &b) const { return mint(*this) -= b; }
  constexpr mint operator*(const mint &b) const { return mint(*this) *= b; }
  constexpr mint operator/(const mint &b) const { return mint(*this) /= b; }
  constexpr bool operator==(const mint &b) const {
    return (a >= mod ? a - mod : a) == (b.a >= mod ? b.a - mod : b.a);
  }
  constexpr bool operator!=(const mint &b) const {
    return (a >= mod ? a - mod : a) != (b.a >= mod ? b.a - mod : b.a);
  }
  constexpr mint operator-() const { return mint() - mint(*this); }
  constexpr mint operator+() const { return mint(*this); }

  constexpr mint pow(u64 n) const {
    mint ret(1), mul(*this);
    while (n > 0) {
      if (n & 1) ret *= mul;
      mul *= mul;
      n >>= 1;
    }
    return ret;
  }

  constexpr mint inverse() const {
    int x = get(), y = mod, u = 1, v = 0, t = 0, tmp = 0;
    while (y > 0) {
      t = x / y;
      x -= t * y, u -= t * v;
      tmp = x, x = y, y = tmp;
      tmp = u, u = v, v = tmp;
    }
    return mint{u};
  }

  friend ostream &operator<<(ostream &os, const mint &b) {
    return os << b.get();
  }

  friend istream &operator>>(istream &is, mint &b) {
    int64_t t;
    is >> t;
    b = LazyMontgomeryModInt<mod>(t);
    return (is);
  }

  constexpr u32 get() const {
    u32 ret = reduce(a);
    return ret >= mod ? ret - mod : ret;
  }

  static constexpr u32 get_mod() { return mod; }
};
namespace acl {
/*
  <scc>
    - 強連結成分分解をする

    [実装/関数]
       - scc_graph graph(int n) : n頂点0辺の有向グラフを作る
       - void graph.add_edge(int from, int to) : 頂点fromから頂点toへ有向辺を足す
       - vector<vector<int>> graph.scc()
            : 次の条件を満たすような「頂点のリスト」のリストを返す
                - 全ての頂点がちょうど1つずつどれかのリストに含まれている
                - 内側のリストと強連結成分が一対一に対応する
                - リストはトポロジカルソートされている(異なる強連結成分に属するa,bであって，
                    aからbに到達可能なら，aはbよりも前に存在する)

    [計算時間]


    [備考]


    [参照]
        -

    [verified at]
        -

    [使用例]


*/

namespace internal {

template <class E> struct csr {
    std::vector<int> start;
    std::vector<E> elist;
    csr(int n, const std::vector<std::pair<int, E>>& edges)
        : start(n + 1), elist(edges.size()) {
        for (auto e : edges) {
            start[e.first + 1]++;
        }
        for (int i = 1; i <= n; i++) {
            start[i] += start[i - 1];
        }
        auto counter = start;
        for (auto e : edges) {
            elist[counter[e.first]++] = e.second;
        }
    }
};

// Reference:
// R. Tarjan,
// Depth-First Search and Linear Graph Algorithms
struct scc_graph {
  public:
    scc_graph(int n) : _n(n) {}

    int num_vertices() { return _n; }

    void add_edge(int from, int to) { edges.push_back({from, {to}}); }

    // @return pair of (# of scc, scc id)
    std::pair<int, std::vector<int>> scc_ids() {
        auto g = csr<edge>(_n, edges);
        int now_ord = 0, group_num = 0;
        std::vector<int> visited, low(_n), ord(_n, -1), ids(_n);
        visited.reserve(_n);
        // 大きな閉路でも呼び出しスタックを消費しないように明示的に DFS を行う．
        struct Frame {int v, next;};
        std::vector<Frame> dfs;
        auto enter = [&](int v){
            low[v] = ord[v] = now_ord++;
            visited.push_back(v);
            dfs.push_back({v, g.start[v]});
        };
        for (int root = 0; root < _n; ++root) {
            if (ord[root] >= 0) continue;
            enter(root);
            while (!dfs.empty()) {
                int v = dfs.back().v;
                if (dfs.back().next < g.start[v + 1]) {
                    int to = g.elist[dfs.back().next++].to;
                    if (ord[to] < 0) enter(to);
                    else low[v] = std::min(low[v], ord[to]);
                    continue;
                }
                if (low[v] == ord[v]) {
                    while (true) {
                        int u = visited.back();
                        visited.pop_back();
                        ord[u] = _n;
                        ids[u] = group_num;
                        if (u == v) break;
                    }
                    ++group_num;
                }
                dfs.pop_back();
                if (!dfs.empty()) {
                    int parent = dfs.back().v;
                    low[parent] = std::min(low[parent], low[v]);
                }
            }
        }
        for (auto& x : ids) {
            x = group_num - 1 - x;
        }
        return {group_num, ids};
    }

    std::vector<std::vector<int>> scc() {
        auto ids = scc_ids();
        int group_num = ids.first;
        std::vector<int> counts(group_num);
        for (auto x : ids.second) counts[x]++;
        std::vector<std::vector<int>> groups(ids.first);
        for (int i = 0; i < group_num; i++) {
            groups[i].reserve(counts[i]);
        }
        for (int i = 0; i < _n; i++) {
            groups[ids.second[i]].push_back(i);
        }
        return groups;
    }

  private:
    int _n;
    struct edge {
        int to;
    };
    std::vector<std::pair<int, edge>> edges;
};

}  // namespace internal

struct scc_graph {
  public:
    scc_graph() : internal(0) {}
    scc_graph(int n) : internal(n) {}

    void add_edge(int from, int to) {
        int n = internal.num_vertices();
        assert(0 <= from && from < n);
        assert(0 <= to && to < n);
        internal.add_edge(from, to);
    }

    std::vector<std::vector<int>> scc() { return internal.scc(); }

  private:
    internal::scc_graph internal;
};


} // namespace acl
namespace acl {
/*
  <disjoint union set>
    -
    [実装/関数]
        - dsu d(int n) : n頂点0辺の無向グラフを作る
        - int d.merge(int a, int b) : 辺(a,b)を足し，a,bが連結ならその代表元，非連結なら新たな代表元を返す
        - bool d.same(int a, int b)
        - int d.leader(int a) : aの代表元を返す
        - int d.size(int a) : aの属する連結成分のサイズを返す
        - vector<vector<int>> d.groups() : 「一つの連結成分の頂点番号のリスト」のリストを返す

    [計算時間]
        -

    [備考]
        -

    [参照]
        - https://atcoder.github.io/ac-library/production/document_ja/index.html

    [verified at]
        -

    [使用例]

*/


// Implement (union by size) + (path compression)
// Reference:
// Zvi Galil and Giuseppe F. Italiano,
// Data structures and algorithms for disjoint set union problems
struct dsu {
  public:
    dsu() : _n(0) {}
    dsu(int n) : _n(n), parent_or_size(n, -1) {}

    int merge(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        int x = leader(a), y = leader(b);
        if (x == y) return x;
        if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;
        return x;
    }

    bool same(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        return leader(a) == leader(b);
    }

    int leader(int a) {
        assert(0 <= a && a < _n);
        if (parent_or_size[a] < 0) return a;
        return parent_or_size[a] = leader(parent_or_size[a]);
    }

    int size(int a) {
        assert(0 <= a && a < _n);
        return -parent_or_size[leader(a)];
    }

    std::vector<std::vector<int>> groups() {
        std::vector<int> leader_buf(_n), group_size(_n);
        for (int i = 0; i < _n; i++) {
            leader_buf[i] = leader(i);
            group_size[leader_buf[i]]++;
        }
        std::vector<std::vector<int>> result(_n);
        for (int i = 0; i < _n; i++) {
            result[i].reserve(group_size[i]);
        }
        for (int i = 0; i < _n; i++) {
            result[leader_buf[i]].push_back(i);
        }
        result.erase(
            std::remove_if(result.begin(), result.end(),
                           [&](const std::vector<int>& v) { return v.empty(); }),
            result.end());
        return result;
    }

  private:
    int _n;
    // root node: -1 * component size
    // otherwise: parent
    std::vector<int> parent_or_size;
};
} // namespace acl


using mint = LazyMontgomeryModInt<998244353>;
vector<vector<int>> incremental_scc(int n, const vector<pair<int, int>>& edges) {
    int m = edges.size();
    vector<vector<int>> groups(m);
    struct Arc {
        int a, b, time;
    };
    vector<Arc> all;
    for (int i = 0; i < m; i++) all.push_back({edges[i].first, edges[i].second, i});
    vector<int> id(n, -1);
    auto rec = [&](auto&& self, int l, int r, vector<Arc> e) -> void {
        if (e.empty() || l >= m) return;
        if (l == r) {
            for (auto x : e) groups[l].push_back(x.time);
            return;
        }
        int mid = (l + r) / 2, k = 0;
        // 各再帰で使う頂点だけを詰め，時刻 mid の強連結成分を求める．
        for (auto x : e) {
            if (id[x.a] < 0) id[x.a] = k++;
            if (id[x.b] < 0) id[x.b] = k++;
        }
        vector<Arc> left, right;
        {
            acl::internal::scc_graph g(k);
            for (auto x : e)
                if (x.time <= mid) g.add_edge(id[x.a], id[x.b]);
            auto component = g.scc_ids().second;
            for (auto x : e) {
                int a = component[id[x.a]], b = component[id[x.b]];
                if (a == b) {
                    if (x.time <= mid) left.push_back(x);
                } else
                    right.push_back({a, b, x.time});
            }
            for (auto x : e) id[x.a] = id[x.b] = -1;
        }
        vector<Arc>().swap(e);
        self(self, l, mid, move(left));
        self(self, mid + 1, r, move(right));
    };
    rec(rec, 0, m, move(all));
    return groups;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<mint> x(n);
    for (auto& v : x) cin >> v;
    vector<pair<int, int>> edges(m);
    for (auto& [a, b] : edges) cin >> a >> b;
    auto groups = incremental_scc(n, edges);
    acl::dsu uf(n);
    mint ans = 0;
    for (auto& group : groups) {
        for (int i : group) {
            auto [a, b] = edges[i];
            int u = uf.leader(a), v = uf.leader(b);
            if (u == v) continue;
            ans += x[u] * x[v];
            mint sum = x[u] + x[v];
            x[uf.merge(u, v)] = sum;
        }
        cout << ans << '\n';
    }
}
