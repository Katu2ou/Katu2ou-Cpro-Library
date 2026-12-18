/*
  <Dynamic Tree Vertex Add Path Sum>
    Link-Cut Tree で辺の切断・追加を行いながら，頂点の値を加算して経路和を求める．

    [利用方法]
    LinkCutTreePathFoldable の集約演算を加算，反転作用を恒等写像に設定する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/tree/link_cut_tree_path_foldable/dynamic_tree_vertex_add_path_sum.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum

    [関数の引数と返り値]
      main() → int  辺の変更と頂点加算を処理し，質問された経路の和を出力する．正常終了時は 0．
      op(long long x, long long y) → long long  x と y の和．
      e() → long long  加算の単位元 0．
      toggle(long long x) → long long  順序を反転しても変化しない和 x．

    suisen::ObjectPool
      ObjectPool()  既定の初期状態を作る．
      ObjectPool(int siz)  siz 個の要素を管理する領域を確保する．
      capacity() → int  確保済みの容量．
      size() → int  要素数．
      alloc() → value_pointer_type  未使用領域を 1 個割り当て，そのポインタを返す．
      free(value_pointer_type t) → void  t をプールに返す．
      clear() → void  全要素を取り除く．
      ensure() → void  次の割り当てに必要な領域を確保する．

    suisen::internal::link_cut_tree::SplayTreeNodeBase
      SplayTreeNodeBase(const value_type& val = value_type{})  引数を節点の初期データにし，子のない状態から始める．
      is_root(node_pointer_type node) → bool  節点が補助木の根か．
      parent(node_pointer_type node) → node_pointer_type&  親を指すポインタへの参照．
      child(node_pointer_type node, int ch_idx) → node_pointer_type&  ch_idx 側の子への参照．
      size(node_pointer_type node) → int  指定節点以下の節点数．
      value(node_pointer_type node) → const value_type&  節点値への参照．
      set_value(node_pointer_type node, const value_type& new_val) → void  値を new_val に変更する．
      update(node_pointer_type node) → void  左右の子と節点値から集約情報を更新する．
      reverse_all(node_pointer_type node) → void  部分木の反転と順逆の集約値交換を行う．
      push(node_pointer_type node) → void  反転を子に伝える．
      rot(node_pointer_type node, int ch_idx) → void  ch_idx に応じて節点を回転する．
      splay(node_pointer_type node) → void  指定節点を補助木の根へ移動する．

    suisen::internal::link_cut_tree::LinkCutTreeBase
      LinkCutTreeBase()  この操作は禁止．
      init_pool(int capacity) → void  capacity 個分の節点領域を用意する．
      make_node(Args&&...args) → node_pointer_type  引数で初期化した新しい節点．
      make_nodes(const vector<value_type>& vals) → vector<node_pointer_type>  初期値列 vals から作った節点の列．
      expose(node_pointer_type node) → node_pointer_type  根から指定節点までを優先パスにし，最後に処理した節点を返す．
      link(node_pointer_type ch, node_pointer_type par) → void  第 1 引数の木を第 2 引数の節点の下につなぐ．
      cut(node_pointer_type ch) → void  指定した辺を切る．1 引数ならその節点と親を切り離す．
      cut(node_pointer_type u, node_pointer_type v) → void  指定した辺を切る．1 引数ならその節点と親を切り離す．
      evert(node_pointer_type u) → void  指定節点を木の根にする．
      is_connected(node_pointer_type u, node_pointer_type v) → bool  2 頂点が同じ木に属するか．
      lca(node_pointer_type u, node_pointer_type v) → node_pointer_type  2 頂点の最近共通祖先．
      get(node_pointer_type u) → value_type  頂点 u が持つ値．
      set(node_pointer_type u, const value_type& val) → void  頂点 u の値を val に変更する．
      update_value(node_pointer_type u, Fun&& f) → void  u の値を関数 f で更新する．
      path_from_root(node_pointer_type u) → vector<node_pointer_type>  根から u の経路の節点列．
      dfs(auto dfs, node_pointer_type cur)（path_from_root 内） → void  cur 以下を中間順でたどりパスを記録する．
      path(node_pointer_type u, node_pointer_type v) → optional<vector<node_pointer_type>>
        u から v の経路の節点列．非連結なら nullopt．

    suisen::internal::link_cut_tree::PathFoldableSplayTreeNode
      PathFoldableSplayTreeNode(const value_type& val = e())  引数を節点の初期データにし，子のない状態から始める．
      sum(node_pointer_type node) → value_type  節点以下の列全体の積．
      update(node_pointer_type node) → void  左右の子と節点値から集約情報を更新する．
      reverse_all(node_pointer_type node) → void  部分木の反転と順逆の集約値交換を行う．

    suisen::internal::link_cut_tree::LinkCutTreePathFoldable
      prod_from_root(node_pointer_type u) → value_type  根から u への経路積．
      prod(node_pointer_type u, node_pointer_type v) → value_type  u から v へ進む順で求めた経路積．
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/tree/link_cut_tree_path_foldable.hpp
#ifndef SUISEN_LINK_CUT_TREE
#define SUISEN_LINK_CUT_TREE

// suisen/library/tree/link_cut_tree_base.hpp
#ifndef SUISEN_LINK_CUT_TREE_BASE
#define SUISEN_LINK_CUT_TREE_BASE

#include <cassert>
#include <optional>
#include <utility>
#include <vector>

// suisen/library/util/object_pool.hpp
#ifndef SUISEN_OBJECT_POOL
#define SUISEN_OBJECT_POOL

#include <deque>
#include <vector>

namespace suisen {
    template <typename T, bool auto_extend = false>
    struct ObjectPool {
        using value_type = T;
        using value_pointer_type = T*;

        template <typename U>
        using container_type = std::conditional_t<auto_extend, std::deque<U>, std::vector<U>>;

        container_type<value_type> pool;
        container_type<value_pointer_type> stock;
        decltype(stock.begin()) it;

        ObjectPool() : ObjectPool(0) {}
        ObjectPool(int siz) : pool(siz), stock(siz) {
            clear();
        }

        int capacity() const { return pool.size(); }
        int size() const { return it - stock.begin(); }

        value_pointer_type alloc() {
            if constexpr (auto_extend) ensure();
            return *it++;
        }

        void free(value_pointer_type t) {
            *--it = t;
        }

        void clear() {
            int siz = pool.size();
            it = stock.begin();
            for (int i = 0; i < siz; i++) stock[i] = &pool[i];
        }

        void ensure() {
            if (it != stock.end()) return;
            int siz = stock.size();
            for (int i = siz; i <= siz * 2; ++i) {
                stock.push_back(&pool.emplace_back());
            }
            it = stock.begin() + siz;
        }
    };
} // namespace suisen

#endif // SUISEN_OBJECT_POOL

namespace suisen::internal::link_cut_tree {
    template <typename T, typename Derived>
    struct SplayTreeNodeBase {
        friend Derived;
        template <typename, typename>
        friend struct LinkCutTreeBase;

        using value_type = T;
        using node_type = Derived;
        using node_pointer_type = node_type*;

        explicit SplayTreeNodeBase(const value_type& val = value_type{}) : _val(val) {}

    protected:
        node_pointer_type _p = nullptr;
        node_pointer_type _ch[2]{ nullptr, nullptr };

        int _siz = 1;
        value_type _val;

        bool _rev = false;

        static bool is_root(node_pointer_type node) {
            return not node->_p or (node->_p->_ch[0] != node and node->_p->_ch[1] != node);
        }
        static node_pointer_type& parent(node_pointer_type node) {
            return node->_p;
        }
        static node_pointer_type& child(node_pointer_type node, int ch_idx) {
            return node->_ch[ch_idx];
        }
        static int size(node_pointer_type node) {
            return node ? node->_siz : 0;
        }
        static const value_type& value(node_pointer_type node) {
            return node->_val;
        }
        static void set_value(node_pointer_type node, const value_type &new_val) {
            node->_val = new_val;
        }
        static void update(node_pointer_type node) {
            node->_siz = 1 + node_type::size(node->_ch[0]) + node_type::size(node->_ch[1]);
        }

        static void reverse_all(node_pointer_type node) {
            if (not node) return;
            node->_rev ^= true;
            std::swap(node->_ch[0], node->_ch[1]);
        }

        static void push(node_pointer_type node) {
            if (std::exchange(node->_rev, false)) {
                node_type::reverse_all(node->_ch[0]);
                node_type::reverse_all(node->_ch[1]);
            }
        }

        static void rot(node_pointer_type node, int ch_idx) {
            assert(node->_ch[ch_idx]);

            node_pointer_type rt = node->_ch[ch_idx];
            if (not node_type::is_root(node)) node->_p->_ch[node->_p->_ch[1] == node] = rt;

            if ((node->_ch[ch_idx] = rt->_ch[ch_idx ^ 1])) node->_ch[ch_idx]->_p = node;

            rt->_ch[ch_idx ^ 1] = node;
            rt->_p = std::exchange(node->_p, rt);

            node_type::update(node), node_type::update(rt);
        }

        static void splay(node_pointer_type node) {
            node_type::push(node);
            while (not node_type::is_root(node)) {
                node_pointer_type p = node->_p;
                if (node_type::is_root(p)) {
                    node_type::push(p), node_type::push(node);
                    node_type::rot(p, p->_ch[1] == node);
                } else {
                    node_pointer_type pp = p->_p;
                    node_type::push(pp), node_type::push(p), node_type::push(node);
                    const int idx_pp = pp->_ch[1] == p, idx_p = p->_ch[1] == node;
                    if (idx_p == idx_pp) {
                        node_type::rot(pp, idx_pp), node_type::rot(p, idx_p);
                    } else {
                        node_type::rot(p, idx_p), node_type::rot(pp, idx_pp);
                    }
                }
            }
        }
    };

    template <typename NodeType, typename Derived>
    struct LinkCutTreeBase {
        using derived_tree_type = Derived;

        using node_type = typename NodeType::node_type;
        using node_pointer_type = typename NodeType::node_pointer_type;
        using value_type = typename NodeType::value_type;

        LinkCutTreeBase() = delete;

        static void init_pool(int capacity) {
            _pool = ObjectPool<node_type>(capacity);
        }

        template <typename ...Args>
        static node_pointer_type make_node(Args&&...args) {
            return &(*_pool.alloc() = node_type(std::forward<Args>(args)...));
        }
        static std::vector<node_pointer_type> make_nodes(const std::vector<value_type>& vals) {
            std::vector<node_pointer_type> nodes;
            nodes.reserve(vals.size());
            for (const auto& val : vals) nodes.push_back(make_node(val));
            return nodes;
        }

        static node_pointer_type expose(node_pointer_type node) {
            assert(node);
            node_pointer_type rch = nullptr;
            for (node_pointer_type cur = node; cur; cur = node_type::parent(cur)) {
                node_type::splay(cur);
                node_type::child(cur, 1) = std::exchange(rch, cur);
                node_type::update(cur);
            }
            node_type::splay(node);
            return rch;
        }

        static void link(node_pointer_type ch, node_pointer_type par) {
            derived_tree_type::evert(ch), derived_tree_type::expose(par);
            // check un-connectivity
            if (ch == par or node_type::parent(ch)) assert(false);
            node_type::child(par, 1) = ch;
            node_type::parent(ch) = par;
            node_type::update(par);
        }

        static void cut(node_pointer_type ch) {
            derived_tree_type::expose(ch);
            node_pointer_type par = node_type::child(ch, 0);
            assert(par);
            node_type::parent(par) = node_type::child(ch, 0) = nullptr;
            node_type::update(ch);
        }
        static void cut(node_pointer_type u, node_pointer_type v) {
            derived_tree_type::evert(u);
            derived_tree_type::expose(v);
            // check connectivity
            if (node_type::child(v, 0) != u) assert(false);
            node_type::parent(u) = node_type::child(v, 0) = nullptr;
            node_type::update(v);
        }

        static void evert(node_pointer_type u) {
            derived_tree_type::expose(u);
            node_type::reverse_all(u);
            node_type::push(u);
        }

        static bool is_connected(node_pointer_type u, node_pointer_type v) {
            derived_tree_type::expose(u), derived_tree_type::expose(v);
            return u == v or node_type::parent(u);
        }

        static node_pointer_type lca(node_pointer_type u, node_pointer_type v) {
            derived_tree_type::expose(u);
            node_pointer_type a = derived_tree_type::expose(v);
            return u == v or node_type::parent(u) ? a : nullptr;
        }

        static value_type get(node_pointer_type u) {
            // expose(u);
            return node_type::value(u);
        }
        static void set(node_pointer_type u, const value_type& val) {
            derived_tree_type::update_value(u, [&val](const value_type&) { return val; });
        }
        template <typename Fun>
        static void update_value(node_pointer_type u, Fun&& f) {
            derived_tree_type::expose(u);
            node_type::set_value(u, f(node_type::value(u)));
            node_type::update(u);
        }

        static std::vector<node_pointer_type> path_from_root(node_pointer_type u) {
            std::vector<node_pointer_type> res;
            derived_tree_type::expose(u);
            auto dfs = [&](auto dfs, node_pointer_type cur) -> void {
                node_type::push(cur);
                if (node_type::child(cur, 0)) dfs(dfs, node_type::child(cur, 0));
                res.push_back(cur);
                if (node_type::child(cur, 1)) dfs(dfs, node_type::child(cur, 1));
            };
            dfs(dfs, u);
            return res;
        }
        static std::optional<std::vector<node_pointer_type>> path(node_pointer_type u, node_pointer_type v) {
            derived_tree_type::evert(u);
            derived_tree_type::expose(v);
            if (u == v or node_type::parent(u)) return derived_tree_type::path_from_root(v);
            return std::nullopt;
        }

    private:
        static inline ObjectPool<node_type> _pool{};
    };
} // namespace suisen

#endif // SUISEN_LINK_CUT_TREE_BASE

namespace suisen {
    namespace internal::link_cut_tree {
        template <typename T, T(*op)(T, T), T(*e)(), T(*toggle)(T)>
        struct PathFoldableSplayTreeNode : public SplayTreeNodeBase<T, PathFoldableSplayTreeNode<T, op, e, toggle>> {
            using base_node_type = SplayTreeNodeBase<T, PathFoldableSplayTreeNode<T, op, e, toggle>>;

            template <typename, typename>
            friend struct SplayTreeNodeBase;
            template <typename, typename>
            friend struct LinkCutTreeBase;
            template <typename T2, T2(*)(T2, T2), T2(*)(), T2(*)(T2)>
            friend struct LinkCutTreePathFoldable;

            using value_type = typename base_node_type::value_type;
            using node_type = typename base_node_type::node_type;
            using node_pointer_type = typename base_node_type::node_pointer_type;

            explicit PathFoldableSplayTreeNode(const value_type& val = e()) : base_node_type(val), _sum(val) {}

        protected:
            value_type _sum;

            static value_type sum(node_pointer_type node) {
                return node ? node->_sum : e();
            }
            static void update(node_pointer_type node) {
                base_node_type::update(node);
                node->_sum = op(op(node_type::sum(node_type::child(node, 0)), node_type::value(node)), node_type::sum(node_type::child(node, 1)));
            }

            static void reverse_all(node_pointer_type node) {
                if (not node) return;
                base_node_type::reverse_all(node);
                node->_sum = toggle(node->_sum);
            }
        };

        template <typename T, T(*op)(T, T), T(*e)(), T(*toggle)(T)>
        struct LinkCutTreePathFoldable : public LinkCutTreeBase<PathFoldableSplayTreeNode<T, op, e, toggle>, LinkCutTreePathFoldable<T, op, e, toggle>> {
            using base_type = LinkCutTreeBase<PathFoldableSplayTreeNode<T, op, e, toggle>, LinkCutTreePathFoldable<T, op, e, toggle>>;
            using node_type = PathFoldableSplayTreeNode<T, op, e, toggle>;
            using node_pointer_type = typename node_type::node_pointer_type;
            using value_type = typename node_type::value_type;

            static value_type prod_from_root(node_pointer_type u) {
                base_type::expose(u);
                return node_type::sum(u);
            }
            static value_type prod(node_pointer_type u, node_pointer_type v) {
                base_type::evert(u);
                base_type::expose(v);
                // check connectivity
                if (not (u == v or node_type::parent(u))) assert(false);
                return node_type::sum(v);
            }
        };
    } // namespace internal::link_cut_tree

    using internal::link_cut_tree::LinkCutTreePathFoldable;
} // namespace suisen

#endif // SUISEN_LINK_CUT_TREE

long long op(long long x, long long y) {
    return x + y;
}
long long e() {
    return 0;
}
long long toggle(long long x) {
    return x;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;

    std::vector<long long> a(n);
    for (auto& e : a) std::cin >> e;

    using DynamicTree = suisen::LinkCutTreePathFoldable<long long, op, e, toggle>;

    DynamicTree::init_pool(n);

    auto nodes = DynamicTree::make_nodes(a);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        DynamicTree::link(nodes[u], nodes[v]);
    }

    while (q --> 0) {
        int query_type;
        std::cin >> query_type;
        if (query_type == 0) {
            int u, v, w, x;
            std::cin >> u >> v >> w >> x;
            DynamicTree::cut(nodes[u], nodes[v]);
            DynamicTree::link(nodes[w], nodes[x]);
        } else if (query_type == 1) {
            int p, x;
            std::cin >> p >> x;
            DynamicTree::update_value(nodes[p], [x](long long v) { return v + x; });
        } else {
            int u, v;
            std::cin >> u >> v;
            std::cout << DynamicTree::prod(nodes[u], nodes[v]) << '\n';
        }
    }

    return 0;
}
