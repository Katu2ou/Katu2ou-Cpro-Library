/*
  <Vertex Add Path Sum>
    根から各頂点までの和を，部分木への区間加算と点取得で管理する．
    経路和は両端までの和から LCA までの和を 2 回引き，LCA 自身を足し戻す．各 O(log N)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  tree/euler-tour.cpp, aclibrary-algo/fenwicktree.cpp
    https://judge.yosupo.jp/problem/vertex_add_path_sum

    [関数の引数と返り値]
      main() → int  頂点加算後の指定経路の和を出力する．正常終了時は 0．
      add(int u, ll x)（main 内） → void  頂点 u に x を足し，入出時刻の差分を更新する．
      sum(int u)（main 内） → auto  根から頂点 u までの経路和．

    EulerTour
      EulerTour(const vector<vector<int>>& g, int root = 0)  木 g を root から巡回して各頂点の時刻と祖先を前計算する．
      is_ancestor(int a, int b) → bool  a が b の祖先か．a=b も真．
      lca(int u, int v) → int  2 頂点の最近共通祖先．
      dist(int u, int v) → int  u,v 間の木上の距離．
      subtree_size(int v) → int  v を根とする部分木の頂点数．
      preorder_idx(int v) → int  v の行きがけ順の番号．
      postorder_idx(int v) → int  v の帰りがけ順の番号．

    acl::fenwick_tree
      fenwick_tree()  既定の初期状態を作る．
      fenwick_tree(int n)  長さ n の配列を全て 0 で初期化する．
      add(int p, T x) → void  添字 p の値に x を加える．
      sum(int l, int r) → T  半開区間 [l,r) の総和．
      sum(int r) → U  [0,r) の和．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


/*
  <euler-tour>

    [実装/関数]
        - EulerTour et(vector<vector<int>> g, int root = 0)

        - vector<int> tin : 頂点vを初めて訪れた時刻(0,1,2,3,...,n-1)
        - vector<int> tout : 頂点vを抜けた直後の時刻(抜けた時のtinの値+1)
        - vector<int> euler : DFSの訪問順(サイズ2n-1 : 葉に対する値は1回のみ含む)
        - bool is_ancestor(int a, int b) : aがbの祖先であるか
        - int lca(int u, int v) : u,vの最小共通祖先
        - int dist(int u, int v) : uとvの辺数距離
        - int subtree_size(int v) : vを根とする部分木の頂点数

    [計算時間]
        -

    [備考]
        -

    [参照]
        - chatgpt

    [verified at]
        -

    [使用例]


*/
struct EulerTour {
    int n, LOG;
    std::vector<int> depth, tin, tout, euler, first;
    std::vector<std::array<int, 2>> ranges;  // [tin, tout)
    std::vector<std::vector<int>> up;        // up[k][v]

    explicit EulerTour(const std::vector<std::vector<int>>& g, int root = 0) : n(g.size()) {
        LOG = 32 - __builtin_clz(n);
        depth.assign(n, 0);
        tin.assign(n, 0);
        tout.assign(n, 0);
        first.assign(n, -1);
        up.assign(LOG, std::vector<int>(n, -1));
        ranges.assign(n, {0, 0});
        euler.reserve(2 * n - 1);

        int timer = 0;

        vector<int> stack{root}, next(n);
        while (!stack.empty()) {
            int v = stack.back();
            if (!next[v]) {
                tin[v] = timer++;
                first[v] = euler.size();
                euler.push_back(v);
                for (int k = 1; k < LOG; ++k) {
                    int u = up[k - 1][v];
                    if (u != -1) up[k][v] = up[k - 1][u];
                }
            }
            if (next[v] == int(g[v].size())) {
                tout[v] = timer;
                ranges[v] = {tin[v], tout[v]};
                stack.pop_back();
                if (!stack.empty()) euler.push_back(stack.back());
            } else {
                int to = g[v][next[v]++];
                if (to == up[0][v]) continue;
                up[0][to] = v;
                depth[to] = depth[v] + 1;
                stack.push_back(to);
            }
        }
    }

    /* ---- basic helpers ---- */
    bool is_ancestor(int a, int b) const {  // a が b の祖先？
        return tin[a] <= tin[b] && tout[b] <= tout[a];
    }
    int lca(int u, int v) const {
        if (is_ancestor(u, v)) return u;
        if (is_ancestor(v, u)) return v;
        for (int k = LOG - 1; k >= 0; --k)
            if (up[k][u] != -1 && !is_ancestor(up[k][u], v)) u = up[k][u];
        return up[0][u];
    }
    int dist(int u, int v) const {
        int w = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[w];
    }
    int subtree_size(int v) const { return tout[v] - tin[v]; }  // 頂点数
    int preorder_idx(int v) const { return tin[v]; }
    int postorder_idx(int v) const { return tout[v] - 1; }
};
namespace acl {
/*
  <fenwick tree>
    -
    [実装/関数]
        - fenwick_tree<T> fw(int n) : 長さnの配列(初期値0)を作る
        - void fw.add(int p, T x) : a[p] += x をする
        - T fw.sum(int l int r) : a[l]+ ... + a[r-1] を返す Tが整数型なら，オーバーフローした時に
            mod 2^bit で等しい値を返す
    [計算時間]
        -

    [備考]
        -

    [参照]
        - https://atcoder.github.io/ac-library/production/document_ja/fenwicktree.html

    [verified at]
        -

    [使用例]

*/

namespace internal {

#ifndef _MSC_VER
template <class T>
using is_signed_int128 =
    typename std::conditional<std::is_same<T, __int128_t>::value ||
                                  std::is_same<T, __int128>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using is_unsigned_int128 =
    typename std::conditional<std::is_same<T, __uint128_t>::value ||
                                  std::is_same<T, unsigned __int128>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using make_unsigned_int128 =
    typename std::conditional<std::is_same<T, __int128_t>::value,
                              __uint128_t,
                              unsigned __int128>;

template <class T>
using is_integral = typename std::conditional<std::is_integral<T>::value ||
                                                  is_signed_int128<T>::value ||
                                                  is_unsigned_int128<T>::value,
                                              std::true_type,
                                              std::false_type>::type;

template <class T>
using is_signed_int = typename std::conditional<(is_integral<T>::value &&
                                                 std::is_signed<T>::value) ||
                                                    is_signed_int128<T>::value,
                                                std::true_type,
                                                std::false_type>::type;

template <class T>
using is_unsigned_int =
    typename std::conditional<(is_integral<T>::value &&
                               std::is_unsigned<T>::value) ||
                                  is_unsigned_int128<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using to_unsigned = typename std::conditional<
    is_signed_int128<T>::value,
    make_unsigned_int128<T>,
    typename std::conditional<std::is_signed<T>::value,
                              std::make_unsigned<T>,
                              std::common_type<T>>::type>::type;

#else

template <class T> using is_integral = typename std::is_integral<T>;

template <class T>
using is_signed_int =
    typename std::conditional<is_integral<T>::value && std::is_signed<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using is_unsigned_int =
    typename std::conditional<is_integral<T>::value &&
                                  std::is_unsigned<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using to_unsigned = typename std::conditional<is_signed_int<T>::value,
                                              std::make_unsigned<T>,
                                              std::common_type<T>>::type;

#endif

template <class T>
using is_signed_int_t = std::enable_if_t<is_signed_int<T>::value>;

template <class T>
using is_unsigned_int_t = std::enable_if_t<is_unsigned_int<T>::value>;

template <class T> using to_unsigned_t = typename to_unsigned<T>::type;

}  // namespace internal

// Reference: https://en.wikipedia.org/wiki/Fenwick_tree
template <class T> struct fenwick_tree {
    using U = internal::to_unsigned_t<T>;

  public:
    fenwick_tree() : _n(0) {}
    fenwick_tree(int n) : _n(n), data(n) {}

    void add(int p, T x) {
        assert(0 <= p && p < _n);
        p++;
        while (p <= _n) {
            data[p - 1] += U(x);
            p += p & -p;
        }
    }

    T sum(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        return sum(r) - sum(l);
    }

  private:
    int _n;
    std::vector<U> data;

    U sum(int r) {
        U s = 0;
        while (r > 0) {
            s += data[r - 1];
            r -= r & -r;
        }
        return s;
    }
};

} // namespace acl



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<vector<int>> g(n);
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    EulerTour et(g);
    acl::fenwick_tree<ll> ft(n + 1);
    auto add = [&](int u, ll x) {
        ft.add(et.tin[u], x);
        ft.add(et.tout[u], -x);
    };
    auto sum = [&](int u) { return ft.sum(0, et.tin[u] + 1); };
    for (int i = 0; i < n; i++) add(i, a[i]);
    while (q--) {
        int t, u;
        cin >> t >> u;
        if (!t) {
            ll x;
            cin >> x;
            a[u] += x;
            add(u, x);
        } else {
            int v;
            cin >> v;
            int w = et.lca(u, v);
            cout << sum(u) + sum(v) - 2 * sum(w) + a[w] << '\n';
        }
    }
}
