/*
  <Dynamic Tree Subtree Add Subtree Sum>
    Euler Tour Tree で辺の差し替えと部分木和を処理する．巡回列を暗黙 Treap で管理する．
    link(u,v) で異なる木を接続し，cut(u,v) で既存の辺を削除する．
    subtree(v,p) は p を親とした v の部分木和を返す．subtree(v,p,x) で部分木に x を加算する．
    各操作は期待 O(log N) 時間．切断した辺のノードも保持するため領域は O(N+Q)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum

    [関数の引数と返り値]
      main() → int  辺の変更と部分木加算を処理し，質問された部分木の和を出力する．正常終了時は 0．

    Node
      Node(unsigned priority, bool vertex, ll value)  引数を節点の初期データにし，子のない状態から始める．

    EulerTourTree
      EulerTourTree(const vector<ll>& a)  頂点の初期値 a から独立な木を作る．
      size(Ptr p) → int  p 以下の列の長さ．空なら 0．
      sum(Ptr p) → ll  p 以下の頂点値の和．空なら 0．
      apply(Ptr p, ll d) → void  部分木 p の各頂点に d を加算する．
      push(Ptr p) → void  p の遅延加算を子へ伝える．
      pull(Ptr p) → void  p の長さ・和・親子関係を再計算する．
      join(Ptr a, Ptr b) → Ptr  列 a の後に b を連結した根．
      split(Ptr p, int k) → pair<Ptr, Ptr>  p を先頭 k 要素と残りに分けた 2 根．
      locate(Ptr p) → pair<Ptr, int>  p がある (列の根, 列内の位置)．
      rotate_to(Ptr x) → Ptr  x が先頭になるよう巡回列を回転した根．
      add_arc(int u, int v) → Ptr  有向辺 u→v を表す節点を作って登録し，そのポインタを返す．
      link(int u, int v) → void  別の木にある u,v を辺で結ぶ．
      cut(int u, int v) → void  既存の辺 (u,v) を切る．
      subtree(int v, int p, ll delta = 0) → ll  p を親とした v の部分木に delta を加えた後の和．
      add_vertex(int v, ll delta) → void  頂点 v だけに delta を加える．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


// 頂点は自己ループ 1 個，無向辺は 2 向きの出現で表す．
// 値を持つのは自己ループだけなので，部分列の和が部分木の頂点和となる．
struct EulerTourTree {
    struct Node {
        Node *l = nullptr, *r = nullptr, *parent = nullptr;
        unsigned priority;
        int size = 1, count;
        bool vertex;
        ll val, sum, lazy = 0;
        Node(unsigned priority, bool vertex, ll value)
            : priority(priority), count(vertex), vertex(vertex), val(value), sum(value) {}
    };
    using Ptr = Node *;
    mt19937 rng{unsigned(chrono::steady_clock::now().time_since_epoch().count())};
    deque<Node> pool;
    vector<Ptr> vertex;
    map<pair<int, int>, Ptr> edge;
    explicit EulerTourTree(const vector<ll> &a) {
        for (ll x : a) {
            pool.emplace_back(rng(), true, x);
            vertex.push_back(&pool.back());
        }
    }
    static int size(Ptr p) { return p ? p->size : 0; }
    static ll sum(Ptr p) { return p ? p->sum : 0; }
    static void apply(Ptr p, ll d) {
        if (!p) return;
        p->lazy += d;
        p->sum += p->count * d;
        if (p->vertex) p->val += d;
    }
    static void push(Ptr p) {
        if (p->lazy) {
            apply(p->l, p->lazy);
            apply(p->r, p->lazy);
            p->lazy = 0;
        }
    }
    static void pull(Ptr p) {
        p->size = 1 + size(p->l) + size(p->r);
        p->sum = p->val + sum(p->l) + sum(p->r);
        p->count = p->vertex;
        for (auto child : {p->l, p->r})
            if (child) {
                child->parent = p;
                p->count += child->count;
            }
    }
    static Ptr join(Ptr a, Ptr b) {
        if (!a || !b) {
            Ptr p = a ? a : b;
            if (p) p->parent = nullptr;
            return p;
        }
        Ptr p;
        if (a->priority > b->priority) {
            push(a);
            a->r = join(a->r, b);
            p = a;
        } else {
            push(b);
            b->l = join(a, b->l);
            p = b;
        }
        pull(p);
        p->parent = nullptr;
        return p;
    }
    static pair<Ptr, Ptr> split(Ptr p, int k) {
        if (!p) return {nullptr, nullptr};
        p->parent = nullptr;
        push(p);
        if (k <= size(p->l)) {
            auto [a, b] = split(p->l, k);
            p->l = b;
            pull(p);
            return {a, p};
        }
        auto [a, b] = split(p->r, k - size(p->l) - 1);
        p->r = a;
        pull(p);
        return {p, b};
    }
    static pair<Ptr, int> locate(Ptr p) {
        int rank = size(p->l);
        while (p->parent) {
            if (p == p->parent->r) rank += 1 + size(p->parent->l);
            p = p->parent;
        }
        return {p, rank};
    }
    static Ptr rotate_to(Ptr x) {
        auto [p, i] = locate(x);
        auto [a, b] = split(p, i);
        return join(b, a);
    }
    Ptr add_arc(int u, int v) {
        pool.emplace_back(rng(), false, 0);
        return edge[{u, v}] = &pool.back();
    }
    void link(int u, int v) {
        Ptr a = rotate_to(vertex[u]), b = rotate_to(vertex[v]);
        Ptr x = add_arc(u, v), y = add_arc(v, u);
        join(join(a, x), join(b, y));
    }
    void cut(int u, int v) {
        Ptr x = edge.at({u, v}), y = edge.at({v, u});
        auto [first, rest] = split(rotate_to(x), 1);
        auto [a, tail] = split(rest, locate(y).second);
        split(tail, 1);
        edge.erase({u, v});
        edge.erase({v, u});
    }
    // p→v の直後から v→p の直前までを取り出す．
    ll subtree(int v, int p, ll delta = 0) {
        Ptr root = rotate_to(edge.at({p, v}));
        int end = locate(edge.at({v, p})).second;
        auto [start, rest] = split(root, 1);
        auto [mid, tail] = split(rest, end - 1);
        apply(mid, delta);
        ll ans = sum(mid);
        join(start, join(mid, tail));
        return ans;
    }
    void add_vertex(int v, ll delta) {
        auto [a, b] = split(rotate_to(vertex[v]), 1);
        apply(a, delta);
        join(a, b);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    EulerTourTree tree(a);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        tree.link(u, v);
    }
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int u, v, w, x;
            cin >> u >> v >> w >> x;
            tree.cut(u, v);
            tree.link(w, x);
        } else if (t == 1) {
            int v, p;
            ll x;
            cin >> v >> p >> x;
            tree.subtree(v, p, x);
        } else {
            int v, p;
            cin >> v >> p;
            cout << tree.subtree(v, p) << '\n';
        }
    }
}
