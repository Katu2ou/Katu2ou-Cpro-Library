/*
  <Persistent Unionfind>
    永続配列に親と集合サイズを保持し，過去の版を壊さずに集合を併合する．

    [利用方法]
    PersistentUnionFind で参照する版を指定し，2 頂点の連結性を判定する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/datastructure/union_find/persistent_union_find/persistent_unionfind.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/persistent_unionfind

    [関数の引数と返り値]
      main() → int  指定した版で 2 要素が同じ集合かの判定を出力する．正常終了時は 0．

    suisen::ObjectPool
      ObjectPool()  既定の初期状態を作る．
      ObjectPool(int siz)  siz 個の要素を管理する領域を確保する．
      capacity() → int  確保済みの容量．
      size() → int  要素数．
      alloc() → value_pointer_type  未使用領域を 1 個割り当て，そのポインタを返す．
      free(value_pointer_type t) → void  t をプールに返す．
      clear() → void  全要素を取り除く．
      ensure() → void  次の割り当てに必要な領域を確保する．

    suisen::PersistentArray::Node
      Node(const value_type& val = value_type{})  引数を節点の初期データにし，子のない状態から始める．
      clone(node_pointer_type node) → node_pointer_type  根を複製し子を共有する新しい版．
      new_node(const value_type& val) → node_pointer_type  初期値 val の新しい節点．
      get(node_pointer_type node, int id) → value_type&  添字 id の値への参照．
      set(node_pointer_type node, int id, const value_type& val) → node_pointer_type
        id の値だけを変更した新しい版．元の版は保持する．
      mut_set(node_pointer_type node, int id, const value_type& val) → value_type
        添字 id を直接上書きして変更前の値を返す．共有先にも影響する．
      build(const vector<value_type>& init) → node_pointer_type  初期列 init から構築した根．
      dfs(auto dfs, node_pointer_type cur, int id, int p)（build 内） → void
        節点 cur から配列の添字に対応させて値を書き出す．
      dump(node_pointer_type node) → vector<value_type>  現在の版を添字順に展開した配列．
      dfs(auto dfs, node_pointer_type cur, int id, int p)（dump 内） → void
        節点 cur から配列の添字に対応させて値を書き出す．

    suisen::PersistentArray
      init_pool(int capacity) → void  capacity 個分の節点領域を用意する．
      PersistentArray()  既定の初期状態を作る．
      PersistentArray(int n, const value_type& val = value_type{})
        初期値列または指定した長さと値・根から配列の版を作る．
      PersistentArray(const vector<value_type>& init)  初期値列または指定した長さと値・根から配列の版を作る．
      size() → int  要素数．
      get(int id) → const value_type&  添字 id の値への参照．
      set(int id, const value_type& new_val) → PersistentArray  id の値だけを変更した新しい版．元の版は保持する．
      mut_set(int id, const value_type& new_val) → value_type
        添字 id を直接上書きして変更前の値を返す．共有先にも影響する．
      clone() → PersistentArray  根を複製し子を共有する新しい版．
      dump() → vector<value_type>  現在の版を添字順に展開した配列．
      PersistentArray(int n, node_pointer_type root)  初期値列または指定した長さと値・根から配列の版を作る．

    suisen::PersistentUnionFind
      PersistentUnionFind()  既定の初期状態を作る．
      PersistentUnionFind(int n)  要素数または既存の永続配列から版を作る．
      init_pool(int capacity) → void  capacity 個分の節点領域を用意する．
      root(int x) → int  指定要素が属する集合の代表．
      operator[](int x) → int  x の属する集合の代表．
      merge(int x, int y) → pair<PersistentUnionFind, bool>
        元の版を保持したまま得られる (併合後の版, 新たに結合したか)．
      same(int x, int y) → bool  2 要素が同じ集合か．
      size(int x) → int  指定要素を含む集合の大きさ．
      groups() → vector<vector<int>>  集合ごとにまとめた要素列．
      dump() → vector<int>  親と根のサイズを記録した内部配列．
      PersistentUnionFind(array_type dat)  要素数または既存の永続配列から版を作る．
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/datastructure/union_find/persistent_union_find.hpp
#ifndef SUISEN_PERSISTENT_UNION_FIND
#define SUISEN_PERSISTENT_UNION_FIND

#include <algorithm>
#include <utility>

// suisen/library/datastructure/persistent_array.hpp
#ifndef SUISEN_PERSISTENT_ARRAY
#define SUISEN_PERSISTENT_ARRAY

#include <utility>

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

namespace suisen {
    template <typename T, int lg_ary = 4>
    struct PersistentArray {
        struct Node;
        using node_type = Node;
        using node_pointer_type = node_type*;
        using value_type = T;
        using pool_type = ObjectPool<node_type>;
        struct Node {
            static inline pool_type pool{};
            static constexpr int mask = (1 << lg_ary) - 1;

            node_pointer_type _ch[1 << lg_ary]{};
            value_type _val;
            Node(const value_type& val = value_type{}) : _val(val) {}

            static node_pointer_type clone(node_pointer_type node) {
                return &(*pool.alloc() = *node);
            }
            static node_pointer_type new_node(const value_type& val) {
                return &(*pool.alloc() = node_type(val));
            }
            static value_type& get(node_pointer_type node, int id) {
                for (; id; --id >>= lg_ary) node = node->_ch[id & mask];
                return node->_val;
            }
            static node_pointer_type set(node_pointer_type node, int id, const value_type& val) {
                node_pointer_type res = clone(node), cur = res;
                for (; id; --id >>= lg_ary) cur = cur->_ch[id & mask] = clone(cur->_ch[id & mask]);
                cur->_val = val;
                return res;
            }
            static value_type mut_set(node_pointer_type node, int id, const value_type& val) {
                return std::exchange(get(node, id), val);
            }
            static node_pointer_type build(const std::vector<value_type>& init) {
                const int n = init.size();
                if (n == 0) return nullptr;
                auto dfs = [&](auto dfs, node_pointer_type cur, int id, int p) -> void {
                    int np = p << lg_ary, nid = id + p;
                    for (int d = 1; d < 1 << lg_ary; ++d, nid += p) {
                        if (nid < n) dfs(dfs, cur->_ch[d] = new_node(init[nid]), nid, np);
                        else return;
                    }
                    if (nid < n) dfs(dfs, cur->_ch[0] = new_node(init[nid]), nid, np);
                };
                node_pointer_type root = new_node(init[0]);
                dfs(dfs, root, 0, 1);
                return root;
            }
            static std::vector<value_type> dump(node_pointer_type node) {
                if (not node) return {};
                std::vector<value_type> res;
                auto dfs = [&](auto dfs, node_pointer_type cur, int id, int p) -> void {
                    if (int(res.size()) <= id) res.resize(id + 1);
                    res[id] = node->_val;
                    int np = p << lg_ary, nid = id + p;
                    for (int d = 1; d < 1 << lg_ary; ++d, nid += p) {
                        if (cur->_ch[d]) dfs(dfs, cur->_ch[d], nid, np);
                        else return;
                    }
                    if (cur->_ch[0]) dfs(dfs, cur->_ch[0], nid, np);
                };
                dfs(dfs, node, 0, 1);
                return res;
            }
        };

        static void init_pool(int capacity) {
            node_type::pool = pool_type(capacity);
        }

        PersistentArray() = default;
        explicit PersistentArray(int n, const value_type& val = value_type{}) : PersistentArray(std::vector<value_type>(n, val)) {}
        PersistentArray(const std::vector<value_type>& init) : _n(init.size()), _root(node_type::build(init)) {}

        int size() const {
            return _n;
        }
        const value_type& get(int id) {
            return node_type::get(_root, id);
        }
        PersistentArray set(int id, const value_type& new_val) {
            return PersistentArray{ _n, node_type::set(_root, id, new_val) };
        }
        value_type mut_set(int id, const value_type& new_val) {
            return node_type::mut_set(_root, id, new_val);
        }
        PersistentArray clone() {
            if (not _root) return PersistentArray { _n, _root };
            return PersistentArray{ _n, node_type::clone(_root) };
        }
        std::vector<value_type> dump() {
            return node_type::dump(_root);
        }
    private:
        int _n;
        node_pointer_type _root;
        explicit PersistentArray(int n, node_pointer_type root) : _n(n), _root(root) {}
    };
} // namespace suisen

#endif // SUISEN_PERSISTENT_ARRAY

namespace suisen {
    struct PersistentUnionFind {
        using array_type = PersistentArray<int, 4>;

        PersistentUnionFind() = default;
        explicit PersistentUnionFind(int n) : _n(n), _dat(_n, -1) {}

        static void init_pool(int capacity) {
            array_type::init_pool(capacity);
        }

        // Get the root of `x`. equivalent to `operator[](x)`
        int root(int x) {
            static std::vector<int> buf;
            while (true) {
                if (int r = _dat.get(x); r >= 0) buf.push_back(std::exchange(x, r));
                else break;
            }
            while (buf.size()) _dat.mut_set(buf.back(), x), buf.pop_back();
            return x;
        }
        // Get the root of `x`. euivalent to `root(x)`
        int operator[](int x) {
            return root(x);
        }
        // Merge two vertices `x` and `y`.
        std::pair<PersistentUnionFind, bool> merge(int x, int y) {
            x = root(x), y = root(y);
            if (x == y) return { *this, false };
            int vx = _dat.get(x), vy = _dat.get(y);
            if (vx > vy) std::swap(x, y), std::swap(vx, vy);
            array_type new_dat = _dat;
            new_dat = new_dat.set(x, vx + vy);
            new_dat = new_dat.set(y, x);
            return { PersistentUnionFind(new_dat), true };
        }
        // Check if `x` and `y` belongs to the same connected component.
        bool same(int x, int y) {
            return root(x) == root(y);
        }
        // Get the size of connected componet to which `x` belongs.
        int size(int x) {
            return -_dat.get(root(x));
        }
        // Get all of connected components.
        std::vector<std::vector<int>> groups() {
            std::vector<std::vector<int>> res(_n);
            for (int i = 0; i < _n; ++i) res[root(i)].push_back(i);
            res.erase(std::remove_if(res.begin(), res.end(), [](const auto& g) { return g.empty(); }), res.end());
            return res;
        }
        std::vector<int> dump() {
            return _dat.dump();
        }
    protected:
        int _n;
        array_type _dat;

        explicit PersistentUnionFind(array_type dat) : _n(dat.size()), _dat(dat) {}
    };
} // namespace suisen

#endif // SUISEN_PERSISTENT_UNION_FIND

using suisen::PersistentUnionFind;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;

    PersistentUnionFind::init_pool(1400000);

    std::vector<PersistentUnionFind> ufs;
    ufs.push_back(PersistentUnionFind(n));

    for (int time = 1; time <= q; ++time) {
        int query_type, k, u, v;
        std::cin >> query_type >> k >> u >> v;
        ++k;
        if (query_type == 0) {
            ufs.push_back(ufs[k].merge(u, v).first);
        } else {
            ufs.push_back(ufs[time - 1]);
            std::cout << ufs[k].same(u, v) << '\n';
        }
    }

    return 0;
}
