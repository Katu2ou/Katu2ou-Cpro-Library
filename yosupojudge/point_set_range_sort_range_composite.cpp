/*
  <Point Set Range Sort Range Composite>
    一次関数をキーとともに管理し，点更新と区間ソート，区間内での関数の合成を扱う．

    [利用方法]
    SortableSegmentTree の集約値は合成順に依存するので，昇順と降順の両方を管理する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/atcoder/ac-library/tree/864245a00b00dd008d1abfdc239618fdb7d139da (CC0-1.0)
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/datastructure/segment_tree/sortable_segment_tree/point_set_range_sort_range_composite.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/point_set_range_sort_range_composite

    [関数の引数と返り値]
      main() → int  点更新と区間ソートを反映し，質問区間の写像の合成値を出力する．正常終了時は 0．
      make(mint a, mint b) → S  一次関数 ax+b を順逆両方向に登録した状態．
      op(S x, S y) → S  第 1 引数を先に，第 2 引数を後に適用する合成写像．
      e() → S  恒等写像 x↦x．
      toggle(S x) → S  順方向と逆方向の合成を交換した状態．

    suisen::ptr32
      ptr32()  既定の初期状態を作る．
      ptr32(int ptr)  参照先をプール内の添字で表す．
      ptr32(nullptr_t)  参照先をプール内の添字で表す．
      is_not_null() → bool  有効な節点を指すか．
      is_null() → bool  空のポインタか．
      alloc(Args &&...args) → ptr32  指定引数で作った節点への参照．
      dealloc(ptr32 p) → void  p の領域を再利用可能にする．
      dealloc_all(bool shrink) → void  全領域を解放し shrink に応じて容量も縮める．
      reserve(size_t capacity) → void  指定要素数分の領域を予約する．
      operator*() → object_type&  参照先へのアクセス．
      operator->() → object_type*  参照先へのアクセス．
      operator bool() → bool  有効な参照かどうか．
      operator int() → int  指定した型に変換した値．
      operator== / operator!= / operator< / operator<= / operator> / operator>=(const ptr32& l, const ptr32& r) → bool
        左右の値を比較した真偽値．

    suisen::SortableSegmentTree
      random_priority() → priority_type  平衡化に使う乱数の優先度．
      SortableSegmentTree(outer_node_pointer root)  初期データまたは既存の根から列を構築する．
      SortableSegmentTree()  既定の初期状態を作る．
      SortableSegmentTree(const vector<pair<key_type, value_type>>& dat)  初期データまたは既存の根から列を構築する．
      ~SortableSegmentTree()  保持している領域を解放する．
      size() → size_type  要素数．
      operator[](size_type k) → auto  指定位置の値を読み書きする代理オブジェクト．
      get(size_type k) → value_type  0 始まりの位置 k の値．
      set_value(size_type k, const value_type& val) → value_type  k 番目を val に変えて元の値を返す．
      set_key_value(size_type i, const key_type& key, const value_type& val) → pair<key_type, value_type>
        i 番目を変更して変更前の (キー, 値) を返す．
      insert(size_type i, const key_type& key, const value_type& val) → void  指定位置の直前に要素を挿入する．
      push_front(const key_type& key, const value_type& val) → void  先頭に要素を加える．
      push_back(const key_type& key, const value_type& val) → void  末尾に要素を加える．
      erase(size_type i) → pair<key_type, value_type>  i 番目を削除し (キー, 値) を返す．
      pop_front() → pair<key_type, value_type>  先頭を削除するが，現実装には return 文がないため使用を避ける．
      pop_back() → pair<key_type, value_type>  末尾を削除するが，現実装には return 文がないため使用を避ける．
      split(size_type i) → SortableSegmentTree  先頭の指定個数を自身に残し，後半を別の木として返す．
      concat(SortableSegmentTree tr) → void  tr を末尾に連結する．
      prod(size_type l, size_type r) → value_type  [l,r) の要素を先頭から結合した積．
      sort(size_type l, size_type r, SortingPolicy policy = SortingPolicy::ascending) → void
        [l,r) を policy で指定されたキー順に並べ替える．
      sort_asc(size_type l, size_type r) → void  [l,r) をキー昇順に並べ替える．
      sort_dsc(size_type l, size_type r) → void  [l,r) をキー降順に並べ替える．
      max_right(size_type l, const Predicate& f) → pair<size_type, value_type>
        判定 f を満たす (最大右端 r, [l,r) の積)．
      min_left(size_type r, const Predicate& f) → pair<size_type, value_type>
        判定 f を満たす (最小左端 l, [l,r) の積)．
      foreach(const Func& f, bool reversed = false) → void  reversed に応じた順で各要素に f を適用する．
      dump_keys() → vector<key_type>  現在のキー列．
      dump_values() → vector<value_type>  現在の値の列．
      dump_entries() → vector<pair<key_type, value_type>>  現在の (キー, 値) の列．

    suisen::SortableSegmentTree::InnerNode
      InnerNode(const key_type& key, const value_type& val)  キー key と値 val を持つ内側の木の節点を作る．
      size(inner_node_pointer t) → size_type&  部分木 t の要素数への参照．
      safe_size(inner_node_pointer t) → size_type  部分木 t の要素数．空なら 0．
      const_key(inner_node_pointer t) → const key_type&  節点 t のキーへの参照．
      key(inner_node_pointer t) → key_type&  節点 t のキーへの参照．
      min_key(inner_node_pointer t) → key_type&  部分木 t の最小キーへの参照．
      max_key(inner_node_pointer t) → key_type&  部分木 t の最大キーへの参照．
      const_value(inner_node_pointer t) → const value_type&  節点 t の値への参照．
      value(inner_node_pointer t) → value_type&  節点 t の値への参照．
      set(inner_node_pointer t, const key_type& new_key, const value_type& new_val) → pair<key_type, value_type>
        キーと値を変更して変更前の組を返す．
      sum(inner_node_pointer t) → value_type&  部分木の集約値への参照．
      safe_sum(inner_node_pointer t) → value_type  部分木の集約値．空なら単位元．
      priority(inner_node_pointer t) → priority_type&  t の優先度への参照．
      child0(inner_node_pointer t) → inner_node_pointer&  左の子への参照．
      child1(inner_node_pointer t) → inner_node_pointer&  右の子への参照．
      set_child0(inner_node_pointer t, inner_node_pointer ct) → inner_node_pointer  左の子を差し替えて元の子を返す．
      set_child1(inner_node_pointer t, inner_node_pointer ct) → inner_node_pointer  右の子を差し替えて元の子を返す．
      update(inner_node_pointer t) → inner_node_pointer  t のサイズと関連情報を再計算して t を返す．
      alloc_node(const key_type& key, const value_type& val) → inner_node_pointer
        指定されたデータで初期化した新しい節点．
      dealloc_node(inner_node_pointer t) → void  節点 t を解放する．
      dealloc_all(inner_node_pointer t) → void  t 以下をまとめて解放する．
      get_at(inner_node_pointer t, size_type k) → value_type  t の先頭から k 番目の値．
      set_at(inner_node_pointer t, size_type k, const value_type& val) → value_type
        k 番目を val に置き換えて元の値を返す．
      prod_at_range(inner_node_pointer t, size_type l, size_type r) → value_type  t の区間 [l,r) の積．
      split_at(inner_node_pointer t, size_type k) → pair<inner_node_pointer, inner_node_pointer>
        t を先頭 k 個と残りに分けた 2 根．
      split_key(inner_node_pointer t, key_type k) → pair<inner_node_pointer, inner_node_pointer>
        キーが k 未満と k 以上になるように分けた 2 根．
      concat(inner_node_pointer tl, inner_node_pointer tr) → inner_node_pointer  引数の順に列をつないだ根．
      merge(inner_node_pointer t1, inner_node_pointer t2) → inner_node_pointer  2 木をキー順に併合した根．
      max_right(inner_node_pointer t, const Predicate& f, const value_type& init_sum = e()) → pair<size_type, value_type>
        判定 f を満たす限界の位置と区間積の組．
      min_left(inner_node_pointer t, const Predicate& f, const value_type& init_sum = e()) → pair<size_type, value_type>
        判定 f を満たす限界の位置と区間積の組．
      foreach(inner_node_pointer t, bool rev, const Func& f) → void  rev で走査方向を指定し各要素に f を適用する．

    suisen::SortableSegmentTree::OuterNode
      OuterNode(inner_node_pointer inner_node, bool rev = false)  内側の木 inner_node を向き rev で保持する．
      size(outer_node_pointer t) → size_type&  部分木 t の要素数への参照．
      safe_size(outer_node_pointer t) → size_type  部分木 t の要素数．空なら 0．
      inner_size(outer_node_pointer t) → size_type  t が持つ内側の木のサイズ．
      sum(outer_node_pointer t) → value_type&  部分木の集約値への参照．
      safe_sum(outer_node_pointer t) → value_type  部分木の集約値．空なら単位元．
      inner_sum(outer_node_pointer t) → value_type  内側の木の集約値．
      reversed(outer_node_pointer t) → bool&  t の反転フラグへの参照．
      priority(outer_node_pointer t) → priority_type&  t の優先度への参照．
      child0(outer_node_pointer t) → outer_node_pointer&  左の子への参照．
      child1(outer_node_pointer t) → outer_node_pointer&  右の子への参照．
      set_child0(outer_node_pointer t, outer_node_pointer ct) → outer_node_pointer  左の子を差し替えて元の子を返す．
      set_child1(outer_node_pointer t, outer_node_pointer ct) → outer_node_pointer  右の子を差し替えて元の子を返す．
      inner(outer_node_pointer t) → inner_node_pointer&  内側の木の根への参照．
      update(outer_node_pointer t) → outer_node_pointer  t のサイズと関連情報を再計算して t を返す．
      alloc_node(inner_node_pointer inner_node, bool rev = false) → outer_node_pointer
        指定されたデータで初期化した新しい節点．
      dealloc_node(outer_node_pointer t) → void  節点 t を解放する．
      dealloc_all(outer_node_pointer t) → void  t 以下をまとめて解放する．
      build(const vector<pair<key_type, value_type>>& dat) → outer_node_pointer  初期列から構築した木の根．
      get_at(outer_node_pointer t, size_type k) → value_type  t の先頭から k 番目の値．
      set_at(outer_node_pointer t, size_type k, const value_type& val) → value_type
        k 番目を val に置き換えて元の値を返す．
      prod(outer_node_pointer t, size_type l, size_type r) → value_type  t の区間 [l,r) の積．
      split_at(outer_node_pointer t, size_type k) → pair<outer_node_pointer, outer_node_pointer>
        t を先頭 k 個と残りに分けた 2 根．
      split_at_range(outer_node_pointer t, size_type l, size_type r) → tuple<outer_node_pointer, outer_node_pointer, outer_node_pointer>
        [l,r) の前・内部・後の 3 根．
      concat(outer_node_pointer tl, outer_node_pointer tr) → outer_node_pointer  引数の順に列をつないだ根．
      concat(outer_node_pointer tl, outer_node_pointer tm, outer_node_pointer tr) → outer_node_pointer
        引数の順に列をつないだ根．
      merge_all(outer_node_pointer t) → inner_node_pointer  全ブロックをキー順にまとめた内側の木の根．
      max_right_prefix(outer_node_pointer t, const Predicate& f) → pair<size_type, value_type>
        判定 f を満たす最長接頭辞の長さと積．
      max_right(outer_node_pointer t, size_type l, const Predicate& f) → tuple<outer_node_pointer, size_type, value_type>
        (処理後の根, 判定 f を満たす限界の位置, 区間積)．
      min_left_suffix(outer_node_pointer t, const Predicate& f) → pair<size_type, value_type>
        判定 f を満たす最長接尾辞の境界と積．
      min_left(outer_node_pointer t, size_type r, const Predicate& f) → tuple<outer_node_pointer, size_type, value_type>
        (処理後の根, 判定 f を満たす限界の位置, 区間積)．
      foreach(outer_node_pointer t, bool rev, const Func& f) → void  rev で走査方向を指定し各要素に f を適用する．

    suisen::SortableSegmentTree::proxy
      operator value_type() → value_type  指定した型に変換した値．
      operator=(const value_type& val) → value_type  左辺を更新して更新結果を返す．

    atcoder::internal
      safe_mod(long long x, long long m) → long long  x mod m を [0,m) に正規化した値．
      pow_mod_constexpr(long long x, long long n, int m) → long long  x^n mod m．
      is_prime_constexpr(int n) → bool  n が素数か．
      inv_gcd(long long a, long long b) → pair<long long, long long>
        g=gcd(a,b) と ax≡g (mod b) を満たす 0≤x<b/g の組 (g,x)．
      primitive_root_constexpr(int m) → int  素数 m を法とする原始根．
      floor_sum_unsigned(unsigned long long n, unsigned long long m, unsigned long long a, unsigned long long b) → unsigned long long
        0≤i<n について ⌊(ai+b)/m⌋ を符号なしで合計した値．

    atcoder::internal::barrett
      barrett(unsigned int m)  法 m と高速除算の補助定数を保存する．
      umod() → unsigned int  現在の法．
      mul(unsigned int a, unsigned int b) → unsigned int  ab を法で割った余り．

    atcoder::static_modint
      mod() → int  現在の法．
      raw(int v) → mint  既に [0,法) にある v から剰余を取らずに作る値．
      static_modint()  既定の初期状態を作る．
      static_modint(T v)  指定した整数から剰余類を作る．
      val() → int  通常の整数表示に戻した非負の剰余．
      pow(long long n) → mint  自身を指定された非負整数乗にした剰余．
      inv() → mint  法と互いに素な値の乗法逆元．
      umod() → unsigned int  現在の法．
      operator++() → mint&  1 つ進める．前置なので更新後を返す．
      operator--() → mint&  1 つ戻す．前置なので更新後を返す．
      operator++(int) → mint  1 つ進める．後置なので更新前を返す．
      operator--(int) → mint  1 つ戻す．後置なので更新前を返す．
      operator+= / operator-= / operator*= / operator/=(const mint& rhs) → mint&  左辺を更新してその参照を返す．
      operator+() → mint  自身と同じ値．
      operator-() → mint  符号を反転した値．
      operator+ / operator- / operator* / operator/(const mint& lhs, const mint& rhs) → mint  法の下での演算結果．
      operator== / operator!=(const mint& lhs, const mint& rhs) → bool  左右の値を比較した真偽値．

    atcoder::dynamic_modint
      mod() → int  現在の法．
      set_mod(int m) → void  法を設定する．変更前の値は再利用しない．
      raw(int v) → mint  既に [0,法) にある v から剰余を取らずに作る値．
      dynamic_modint()  既定の初期状態を作る．
      dynamic_modint(T v)  指定した整数から剰余類を作る．
      val() → int  通常の整数表示に戻した非負の剰余．
      pow(long long n) → mint  自身を指定された非負整数乗にした剰余．
      inv() → mint  法と互いに素な値の乗法逆元．
      umod() → unsigned int  現在の法．
      operator++() → mint&  1 つ進める．前置なので更新後を返す．
      operator--() → mint&  1 つ戻す．前置なので更新後を返す．
      operator++(int) → mint  1 つ進める．後置なので更新前を返す．
      operator--(int) → mint  1 つ戻す．後置なので更新前を返す．
      operator+= / operator-= / operator*= / operator/=(const mint& rhs) → mint&  左辺を更新してその参照を返す．
      operator+() → mint  自身と同じ値．
      operator-() → mint  符号を反転した値．
      operator+ / operator- / operator* / operator/(const mint& lhs, const mint& rhs) → mint  法の下での演算結果．
      operator== / operator!=(const mint& lhs, const mint& rhs) → bool  左右の値を比較した真偽値．
*/

#include <bits/stdc++.h>

#include <iostream>

// suisen/library/datastructure/segment_tree/sortable_segment_tree.hpp
#ifndef SUISEN_SORTABLE_SEGTREE
#define SUISEN_SORTABLE_SEGTREE

// suisen/library/util/pointer_32bit.hpp
#ifndef SUISEN_32BIT_POINTER
#define SUISEN_32BIT_POINTER

#include <vector>

namespace suisen {
    template <typename Object>
    struct ptr32 {
        static constexpr int null = -1;

        using object_type = Object;
        using pool_type = std::vector<object_type>;

        constexpr ptr32() : ptr(null) {}
        explicit constexpr ptr32(int ptr) : ptr(ptr) {}
        constexpr ptr32(std::nullptr_t) : ptr(null) {}

        object_type& operator*() const { return pool[ptr]; }
        object_type* operator->() const { return &pool[ptr]; }

        constexpr operator bool() const { return ptr != null; }
        constexpr operator int() const { return ptr; }

        constexpr bool is_not_null() const { return bool(*this); }
        constexpr bool is_null() const { return not bool(*this); }

        friend constexpr bool operator==(const ptr32& l, const ptr32& r) { return l.ptr == r.ptr; }
        friend constexpr bool operator!=(const ptr32& l, const ptr32& r) { return l.ptr != r.ptr; }
        friend constexpr bool operator<(const ptr32& l, const ptr32& r) { return l.ptr < r.ptr; }
        friend constexpr bool operator<=(const ptr32& l, const ptr32& r) { return l.ptr <= r.ptr; }
        friend constexpr bool operator>(const ptr32& l, const ptr32& r) { return l.ptr > r.ptr; }
        friend constexpr bool operator>=(const ptr32& l, const ptr32& r) { return l.ptr >= r.ptr; }

        template <typename ...Args>
        static ptr32 alloc(Args &&...args) {
            if (del.size()) {
                ptr32 ptr(del.back());
                del.pop_back();
                *ptr = object_type(std::forward<Args>(args)...);
                return ptr;
            } else {
                ptr32 ptr(pool.size());
                pool.emplace_back(std::forward<Args>(args)...);
                return ptr;
            }
        }
        static void dealloc(ptr32 p) {
            del.push_back(p);
        }
        static void dealloc_all(bool shrink) {
            pool.clear(), del.clear();
            if (shrink) pool.shrink_to_fit(), del.shrink_to_fit();
        }
        static void reserve(std::size_t capacity) {
            pool.reserve(capacity);
        }
    private:
        static inline pool_type pool{};
        static inline std::vector<ptr32> del{};

        int ptr;
    };
} // namespace suisen

#endif // SUISEN_32BIT_POINTER

#include <algorithm>
#include <cassert>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

namespace suisen {
    template <typename T, T(*op)(T, T), T(*e)(), T(*toggle)(T), typename Key = int>
    struct SortableSegmentTree {
    private:
        static constexpr bool use_32bit_pointer = true;

        struct InnerNode;
        struct OuterNode;
        using inner_node = InnerNode;
        using outer_node = OuterNode;
        using inner_node_pointer = std::conditional_t<use_32bit_pointer, ptr32<inner_node>, inner_node*>;
        using outer_node_pointer = std::conditional_t<use_32bit_pointer, ptr32<outer_node>, outer_node*>;
    public:
        using size_type = int;
        using key_type = Key;
        using value_type = T;
    private:
        using random_engine = std::mt19937;

        using priority_type = std::invoke_result_t<random_engine>;

        static priority_type random_priority() {
            static random_engine engine{ std::random_device{}() };
            return engine();
        }

        struct InnerNode {
            priority_type _priority;

            size_type _siz;
            key_type _key;
            key_type _kmin, _kmax;

            value_type _val;
            value_type _sum;

            inner_node_pointer _ch[2]{ nullptr, nullptr };

            InnerNode(const key_type& key, const value_type& val) : _priority(random_priority()), _siz(1), _key(key), _kmin(key), _kmax(key), _val(val), _sum(val) {}

            static size_type& size(inner_node_pointer t) { return t->_siz; }
            static size_type safe_size(inner_node_pointer t) { return t ? size(t) : 0; }

            static const key_type& const_key(inner_node_pointer t) { return t->_key; }
            static key_type& key(inner_node_pointer t) { return t->_key; }
            static key_type& min_key(inner_node_pointer t) { return t->_kmin; }
            static key_type& max_key(inner_node_pointer t) { return t->_kmax; }

            static const value_type& const_value(inner_node_pointer t) { return t->_val; }
            static value_type& value(inner_node_pointer t) { return t->_val; }
            static std::pair<key_type, value_type> set(inner_node_pointer t, const key_type& new_key, const value_type& new_val) {
                return { std::exchange(key(t), new_key), std::exchange(value(t), new_val) };
            }

            static value_type& sum(inner_node_pointer t) { return t->_sum; }
            static value_type safe_sum(inner_node_pointer t) { return t ? sum(t) : e(); }

            static priority_type& priority(inner_node_pointer t) { return t->_priority; }

            static inner_node_pointer& child0(inner_node_pointer t) { return t->_ch[0]; }
            static inner_node_pointer& child1(inner_node_pointer t) { return t->_ch[1]; }
            static inner_node_pointer set_child0(inner_node_pointer t, inner_node_pointer ct) { return std::exchange(child0(t), ct); }
            static inner_node_pointer set_child1(inner_node_pointer t, inner_node_pointer ct) { return std::exchange(child1(t), ct); }

            static inner_node_pointer update(inner_node_pointer t) {
                size(t) = safe_size(child0(t)) + safe_size(child1(t)) + 1;
                sum(t) = op(op(safe_sum(child0(t)), value(t)), safe_sum(child1(t)));
                min_key(t) = child0(t) ? min_key(child0(t)) : key(t);
                max_key(t) = child1(t) ? max_key(child1(t)) : key(t);
                return t;
            }

            static inner_node_pointer alloc_node(const key_type& key, const value_type& val) {
                if constexpr (use_32bit_pointer) {
                    return inner_node_pointer::alloc(key, val);
                } else {
                    return new inner_node(key, val);
                }
            }
            static void dealloc_node(inner_node_pointer t) {
                if constexpr (use_32bit_pointer) {
                    inner_node_pointer::dealloc(t);
                } else {
                    delete t;
                }
            }
            static void dealloc_all(inner_node_pointer t) {
                if (not t) return;
                dealloc_all(child0(t));
                dealloc_all(child1(t));
                dealloc_node(t);
            }

            static value_type get_at(inner_node_pointer t, size_type k) {
                assert(0 <= k and k < safe_size(t));
                while (true) {
                    if (const size_type lsiz = safe_size(child0(t)); k <= lsiz) {
                        if (k == lsiz) return value(t);
                        t = child0(t);
                    } else {
                        t = child1(t);
                        k -= lsiz + 1;
                    }
                }
            }
            static value_type set_at(inner_node_pointer t, size_type k, const value_type& val) {
                assert(0 <= k and k < safe_size(t));
                static std::vector<inner_node_pointer> stack{};
                while (true) {
                    stack.push_back(t);
                    if (const size_type lsiz = safe_size(child0(t)); k <= lsiz) {
                        if (k == lsiz) {
                            value_type old_val = value(t);
                            value(t) = val;
                            while (stack.size()) update(stack.back()), stack.pop_back();
                            return old_val;
                        }
                        t = child0(t);
                    } else {
                        t = child1(t);
                        k -= lsiz + 1;
                    }
                }
            }
            static value_type prod_at_range(inner_node_pointer t, size_type l, size_type r) {
                if (not t) return e();
                if (l <= 0 and r >= size(t)) return sum(t);
                size_type lsiz = safe_size(child0(t));
                if (r <= lsiz) return prod_at_range(child0(t), l, r);
                if (l > lsiz) return prod_at_range(child1(t), l - (lsiz + 1), r - (lsiz + 1));
                value_type sum_l = prod_at_range(child0(t), l, r);
                value_type sum_r = prod_at_range(child1(t), l - (lsiz + 1), r - (lsiz + 1));
                return op(op(sum_l, value(t)), sum_r);
            }

            static std::pair<inner_node_pointer, inner_node_pointer> split_at(inner_node_pointer t, size_type k) {
                if (k == 0) return { nullptr, t };
                if (k == safe_size(t)) return { t, nullptr };

                static std::vector<inner_node_pointer> lp{}, rp{};

                while (true) {
                    if (const size_type lsiz = safe_size(child0(t)); k <= lsiz) {
                        if (rp.size()) set_child0(rp.back(), t);
                        rp.push_back(t);
                        if (k == lsiz) {
                            if (lp.size()) set_child1(lp.back(), child0(t));

                            inner_node_pointer lt = set_child0(t, nullptr), rt = nullptr;

                            while (lp.size()) update(lt = lp.back()), lp.pop_back();
                            while (rp.size()) update(rt = rp.back()), rp.pop_back();

                            return { lt, rt };
                        }
                        t = child0(t);
                    } else {
                        if (lp.size()) set_child1(lp.back(), t);
                        lp.push_back(t);
                        t = child1(t);
                        k -= lsiz + 1;
                    }
                }
            }
            static std::pair<inner_node_pointer, inner_node_pointer> split_key(inner_node_pointer t, key_type k) {
                if (not t) return { nullptr, nullptr };
                if (k <= min_key(t)) return { nullptr, t };
                if (k > max_key(t)) return { t, nullptr };

                static std::vector<inner_node_pointer> lp{}, rp{};

                while (t) {
                    if (k <= key(t)) {
                        if (rp.size()) set_child0(rp.back(), t);
                        rp.push_back(t);
                        inner_node_pointer nt = child0(t);
                        if (not nt or max_key(nt) < k) break;
                        t = nt;
                    } else {
                        if (lp.size()) set_child1(lp.back(), t);
                        lp.push_back(t);
                        t = child1(t);
                    }
                }

                inner_node_pointer lt = nullptr, rt = nullptr;
                if (t) {
                    if (lp.size()) set_child1(lp.back(), child0(t));
                    lt = set_child0(t, nullptr);
                } else {
                    if (lp.size()) set_child1(lp.back(), nullptr);
                }

                while (lp.size()) update(lt = lp.back()), lp.pop_back();
                while (rp.size()) update(rt = rp.back()), rp.pop_back();

                return { lt, rt };
            }

            static inner_node_pointer concat(inner_node_pointer tl, inner_node_pointer tr) {
                if (not tl) return tr;
                if (not tr) return tl;
                assert(max_key(tl) < min_key(tr));
                if (priority(tl) < priority(tr)) {
                    set_child0(tr, concat(tl, child0(tr)));
                    return update(tr);
                } else {
                    set_child1(tl, concat(child1(tl), tr));
                    return update(tl);
                }
            }
            static inner_node_pointer merge(inner_node_pointer t1, inner_node_pointer t2) {
                if (not t1) return t2;
                if (not t2) return t1;
                if (key(t1) > key(t2)) std::swap(t1, t2);
                if (max_key(t1) <= min_key(t2)) return concat(t1, t2);
                if (key(t1) <= min_key(t2)) {
                    inner_node_pointer tr = set_child1(t1, nullptr);
                    return concat(update(t1), merge(t2, tr));
                } else if (max_key(t1) <= key(t2)) {
                    inner_node_pointer tl = set_child0(t2, nullptr);
                    return concat(merge(t1, tl), update(t2));
                } else {
                    auto [t2_l, t2_r] = split_key(t2, key(t1));
                    assert(t2_l and t2_r);
                    inner_node_pointer tr = set_child1(t1, nullptr);
                    inner_node_pointer tl = update(t1);
                    return concat(merge(tl, t2_l), merge(tr, t2_r));
                }
            }

            template <typename Predicate, std::enable_if_t<std::is_invocable_r_v<bool, Predicate, value_type>, std::nullptr_t> = nullptr>
            static std::pair<size_type, value_type> max_right(inner_node_pointer t, const Predicate& f, const value_type& init_sum = e()) {
                size_type r = 0;
                value_type s = init_sum;
                while (t) {
                    if (value_type nxt_s = op(s, safe_sum(child0(t))); f(nxt_s)) {
                        s = std::move(nxt_s);
                        r += safe_size(child0(t));
                        if (nxt_s = op(s, value(t)); f(nxt_s)) {
                            s = std::move(nxt_s);
                            r += 1;
                            t = child1(t);
                        } else break;
                    } else {
                        t = child0(t);
                    }
                }
                return { r, s };
            }
            template <typename Predicate, std::enable_if_t<std::is_invocable_r_v<bool, Predicate, value_type>, std::nullptr_t> = nullptr>
            static std::pair<size_type, value_type> min_left(inner_node_pointer t, const Predicate& f, const value_type& init_sum = e()) {
                size_type l = safe_size(t);
                value_type s = init_sum;
                while (t) {
                    if (value_type nxt_s = op(safe_sum(child1(t)), s); f(nxt_s)) {
                        s = std::move(nxt_s);
                        l -= safe_size(child1(t));
                        if (nxt_s = op(value(t), s); f(nxt_s)) {
                            s = std::move(nxt_s);
                            l -= 1;
                            t = child0(t);
                        } else break;
                    } else {
                        t = child1(t);
                    }
                }
                return { l, s };
            }

            template <typename Func, std::enable_if_t<std::is_invocable_r_v<void, Func, key_type, value_type>, std::nullptr_t> = nullptr>
            static void foreach(inner_node_pointer t, bool rev, const Func& f) {
                if (not t) return;
                if (rev) {
                    foreach(child1(t), rev, f), f(const_key(t), const_value(t)), foreach(child0(t), rev, f);
                } else {
                    foreach(child0(t), rev, f), f(const_key(t), const_value(t)), foreach(child1(t), rev, f);
                }
            }
        };

        struct OuterNode {
            priority_type _priority;

            size_type _siz;
            value_type _sum;

            bool _rev;
            inner_node_pointer _inner_node;

            outer_node_pointer _ch[2]{ nullptr, nullptr };

            OuterNode(inner_node_pointer inner_node, bool rev = false) : _priority(random_priority()), _siz(inner_node::size(inner_node)), _sum(inner_node::sum(inner_node)), _rev(rev), _inner_node(inner_node) {
                if (rev) _sum = toggle(std::move(_sum));
            }

            static size_type& size(outer_node_pointer t) { return t->_siz; }
            static size_type safe_size(outer_node_pointer t) { return t ? size(t) : 0; }
            static size_type inner_size(outer_node_pointer t) { return inner_node::size(inner(t)); }

            static value_type& sum(outer_node_pointer t) { return t->_sum; }
            static value_type safe_sum(outer_node_pointer t) { return t ? sum(t) : e(); };
            static value_type inner_sum(outer_node_pointer t) {
                value_type res = inner_node::sum(inner(t));
                return reversed(t) ? toggle(std::move(res)) : res;
            }

            static bool& reversed(outer_node_pointer t) { return t->_rev; }

            static priority_type& priority(outer_node_pointer t) { return t->_priority; }

            static outer_node_pointer& child0(outer_node_pointer t) { return t->_ch[0]; }
            static outer_node_pointer& child1(outer_node_pointer t) { return t->_ch[1]; }
            static outer_node_pointer set_child0(outer_node_pointer t, outer_node_pointer ct) { return std::exchange(child0(t), ct); }
            static outer_node_pointer set_child1(outer_node_pointer t, outer_node_pointer ct) { return std::exchange(child1(t), ct); }

            static inner_node_pointer& inner(outer_node_pointer t) { return t->_inner_node; }

            static outer_node_pointer update(outer_node_pointer t) { // t : not nullptr
                size(t) = safe_size(child0(t)) + safe_size(child1(t)) + inner_size(t);
                sum(t) = op(op(safe_sum(child0(t)), inner_sum(t)), safe_sum(child1(t)));
                return t;
            }

            static outer_node_pointer alloc_node(inner_node_pointer inner_node, bool rev = false) {
                if (not inner_node) return nullptr;
                if constexpr (use_32bit_pointer) {
                    return outer_node_pointer::alloc(inner_node, rev);
                } else {
                    return new outer_node(inner_node, rev);
                }
            }
            static void dealloc_node(outer_node_pointer t) {
                if (not t) return;
                inner_node::dealloc_all(inner(t));
                if constexpr (use_32bit_pointer) {
                    outer_node_pointer::dealloc(t);
                } else {
                    delete t;
                }
            }
            static void dealloc_all(outer_node_pointer t) {
                if (not t) return;
                dealloc_all(child0(t));
                dealloc_all(child1(t));
                dealloc_node(t);
            }

            static outer_node_pointer build(const std::vector<std::pair<key_type, value_type>>& dat) {
                const size_t n = dat.size();

                if (n == 0) return nullptr;

                std::vector<priority_type> priorities(n);
                std::generate(priorities.begin(), priorities.end(), random_priority);
                std::make_heap(priorities.begin(), priorities.end());

                std::vector<outer_node_pointer> nodes(n);

                size_t fpow2 = 1;
                while ((fpow2 << 1) <= n) fpow2 <<= 1; // 2^floor(log_2(n))

                if constexpr (use_32bit_pointer) {
                    inner_node_pointer::reserve(n);
                    outer_node_pointer::reserve(n);
                }

                for (size_t bbst_index = 1, skipped = 0; bbst_index < 2 * fpow2; ++bbst_index) {
                    size_t heap_index = (fpow2 | ((bbst_index - 1) >> 1)) >> __builtin_ctz(bbst_index);
                    if (heap_index <= n) {
                        size_t index = bbst_index - skipped;
                        inner_node_pointer inner = inner_node::alloc_node(dat[index - 1].first, dat[index - 1].second);
                        nodes[heap_index - 1] = outer_node::alloc_node(inner);
                        inner_node::priority(inner) = priorities[heap_index - 1];
                    } else {
                        ++skipped;
                    }
                }
                for (size_t i = fpow2 - 1; i >= 1; --i) {
                    size_t li = 2 * i, ri = 2 * i + 1;
                    if (li <= n) set_child0(nodes[i - 1], nodes[li - 1]);
                    if (ri <= n) set_child1(nodes[i - 1], nodes[ri - 1]);
                    update(nodes[i - 1]);
                }
                return nodes[0];
            }

            static value_type get_at(outer_node_pointer t, size_type k) {
                assert(0 <= k and k < safe_size(t));
                while (true) {
                    if (const size_type lsiz = safe_size(child0(t)), msiz = inner_node::safe_size(inner(t)); k < lsiz + msiz) {
                        if (k >= lsiz) {
                            size_type k_inner = k - lsiz;
                            return inner_node::get_at(inner(t), reversed(t) ? inner_node::safe_size(inner(t)) - k_inner - 1 : k_inner);
                        }
                        t = child0(t);
                    } else {
                        t = child1(t);
                        k -= lsiz + msiz;
                    }
                }
            }
            static value_type set_at(outer_node_pointer t, size_type k, const value_type& val) {
                assert(0 <= k and k < safe_size(t));
                static std::vector<outer_node_pointer> stack{};
                while (true) {
                    stack.push_back(t);
                    if (const size_type lsiz = safe_size(child0(t)), msiz = inner_node::safe_size(inner(t)); k < lsiz + msiz) {
                        if (k >= lsiz) {
                            size_type k_inner = k - lsiz;
                            value_type old_val = inner_node::set_at(inner(t), reversed(t) ? inner_node::safe_size(inner(t)) - k_inner - 1 : k_inner, val);
                            while (stack.size()) update(stack.back()), stack.pop_back();
                            return old_val;
                        }
                        t = child0(t);
                    } else {
                        t = child1(t);
                        k -= lsiz + msiz;
                    }
                }
            }
            static value_type prod(outer_node_pointer t, size_type l, size_type r) {
                if (not t) return e();
                if (l <= 0 and r >= size(t)) return sum(t);
                size_type lsiz = safe_size(child0(t));
                if (r <= lsiz) return prod(child0(t), l, r);
                size_type msiz = inner_size(t);
                if (l >= lsiz + msiz) return prod(child1(t), l - (lsiz + msiz), r - (lsiz + msiz));
                value_type sum_l = prod(child0(t), l, r);
                value_type sum_r = prod(child1(t), l - (lsiz + msiz), r - (lsiz + msiz));
                if (reversed(t)) {
                    value_type sum_m = inner_node::prod_at_range(inner(t), msiz - (r - lsiz), msiz - (l - lsiz));
                    return op(op(sum_l, toggle(sum_m)), sum_r);
                } else {
                    value_type sum_m = inner_node::prod_at_range(inner(t), l - lsiz, r - lsiz);
                    return op(op(sum_l, sum_m), sum_r);
                }
            }

            static std::pair<outer_node_pointer, outer_node_pointer> split_at(outer_node_pointer t, size_type k) {
                if (k == 0) return { nullptr, t };
                if (k == safe_size(t)) return { t, nullptr };

                static std::vector<outer_node_pointer> lp{}, rp{};

                while (true) {
                    if (const size_type lsiz = safe_size(child0(t)), msiz = inner_node::safe_size(inner(t)); k < lsiz + msiz) {
                        if (k >= lsiz) {
                            outer_node_pointer tl, tr;
                            if (reversed(t)) {
                                size_type k_inner = inner_node::safe_size(inner(t)) - (k - lsiz);
                                auto [inner_tr, inner_tl] = inner_node::split_at(inner(t), k_inner);
                                tl = outer_node::alloc_node(inner_tl, true);
                                tr = outer_node::alloc_node(inner_tr, true);
                            } else {
                                size_type k_inner = k - lsiz;
                                auto [inner_tl, inner_tr] = inner_node::split_at(inner(t), k_inner);
                                tl = outer_node::alloc_node(inner_tl, false);
                                tr = outer_node::alloc_node(inner_tr, false);
                            }

                            tl = concat(std::exchange(child0(t), nullptr), tl);
                            tr = concat(tr, std::exchange(child1(t), nullptr));

                            inner(t) = nullptr;
                            dealloc_node(t);

                            if (rp.size()) set_child0(rp.back(), tr);
                            if (lp.size()) set_child1(lp.back(), tl);

                            outer_node_pointer lt = tl, rt = tr;

                            while (lp.size()) update(lt = lp.back()), lp.pop_back();
                            while (rp.size()) update(rt = rp.back()), rp.pop_back();

                            return { lt, rt };
                        }
                        if (rp.size()) set_child0(rp.back(), t);
                        rp.push_back(t);
                        t = child0(t);
                    } else {
                        if (lp.size()) set_child1(lp.back(), t);
                        lp.push_back(t);
                        t = child1(t);
                        k -= lsiz + msiz;
                    }
                }
            }
            static std::tuple<outer_node_pointer, outer_node_pointer, outer_node_pointer> split_at_range(outer_node_pointer t, size_type l, size_type r) {
                auto [tlm, tr] = split_at(t, r);
                auto [tl, tm] = split_at(tlm, l);
                return { tl, tm, tr };
            }

            static outer_node_pointer concat(outer_node_pointer tl, outer_node_pointer tr) {
                if (not tl) return tr;
                if (not tr) return tl;
                if (priority(tl) < priority(tr)) {
                    set_child0(tr, concat(tl, child0(tr)));
                    return update(tr);
                } else {
                    set_child1(tl, concat(child1(tl), tr));
                    return update(tl);
                }
            }
            static outer_node_pointer concat(outer_node_pointer tl, outer_node_pointer tm, outer_node_pointer tr) {
                return concat(concat(tl, tm), tr);
            }

            static inner_node_pointer merge_all(outer_node_pointer t) {
                if (not t) return nullptr;
                inner_node_pointer res = inner_node::merge(inner_node::merge(merge_all(child0(t)), inner(t)), merge_all(child1(t)));
                inner(t) = nullptr;
                dealloc_node(t);
                return res;
            }

            template <typename Predicate, std::enable_if_t<std::is_invocable_r_v<bool, Predicate, value_type>, std::nullptr_t> = nullptr>
            static std::pair<size_type, value_type> max_right_prefix(outer_node_pointer t, const Predicate& f) {
                size_type r = 0;
                value_type s = e();
                while (t) {
                    if (value_type nxt_s = op(s, safe_sum(child0(t))); f(nxt_s)) {
                        s = std::move(nxt_s);
                        r += safe_size(child0(t));
                        if (nxt_s = op(s, inner_sum(t)); f(nxt_s)) {
                            s = std::move(nxt_s);
                            r += inner_size(t);
                            t = child1(t);
                        } else {
                            size_type r_inner;
                            std::tie(r_inner, s) = inner_node::max_right(inner(t), f, s);
                            r += r_inner;
                            break;
                        }
                    } else {
                        t = child0(t);
                    }
                }
                return { r, s };
            }
            template <typename Predicate, std::enable_if_t<std::is_invocable_r_v<bool, Predicate, value_type>, std::nullptr_t> = nullptr>
            static std::tuple<outer_node_pointer, size_type, value_type> max_right(outer_node_pointer t, size_type l, const Predicate& f) {
                auto [tl, tr] = split_at(t, l);
                auto [r, s] = max_right_prefix(tr, f);
                return { concat(tl, tr), l + r, s };
            }

            template <typename Predicate, std::enable_if_t<std::is_invocable_r_v<bool, Predicate, value_type>, std::nullptr_t> = nullptr>
            static std::pair<size_type, value_type> min_left_suffix(outer_node_pointer t, const Predicate& f) {
                size_type l = safe_size(t);
                value_type s = e();
                while (t) {
                    if (value_type nxt_s = op(safe_sum(child1(t)), s); f(nxt_s)) {
                        s = std::move(nxt_s);
                        l -= safe_size(child1(t));
                        if (nxt_s = op(inner_sum(t), s); f(nxt_s)) {
                            s = std::move(nxt_s);
                            l -= inner_size(t);
                            t = child0(t);
                        } else {
                            size_type l_inner;
                            std::tie(l_inner, s) = inner_node::min_left(inner(t), f, s);
                            l -= inner_size(t) - l_inner;
                            break;
                        }
                    } else {
                        t = child1(t);
                    }
                }
                return { l, s };
            }
            template <typename Predicate, std::enable_if_t<std::is_invocable_r_v<bool, Predicate, value_type>, std::nullptr_t> = nullptr>
            static std::tuple<outer_node_pointer, size_type, value_type> min_left(outer_node_pointer t, size_type r, const Predicate& f) {
                auto [tl, tr] = split_at(t, r);
                auto [l, s] = min_left_suffix(tl, f);
                return { concat(tl, tr), l, s };
            }

            template <typename Func, std::enable_if_t<std::is_invocable_r_v<void, Func, key_type, value_type>, std::nullptr_t> = nullptr>
            static void foreach(outer_node_pointer t, bool rev, const Func& f) {
                if (not t) return;
                if (rev) {
                    foreach(child1(t), rev, f);
                    inner_node::foreach(inner(t), not reversed(t), f);
                    foreach(child0(t), rev, f);
                } else {
                    foreach(child0(t), rev, f);
                    inner_node::foreach(inner(t), reversed(t), f);
                    foreach(child1(t), rev, f);
                }
            }
        };

        outer_node_pointer _root;
        SortableSegmentTree(outer_node_pointer root) : _root(root) {}
    public:
        SortableSegmentTree() : SortableSegmentTree(nullptr) {}
        SortableSegmentTree(const std::vector<std::pair<key_type, value_type>>& dat) : SortableSegmentTree(outer_node::build(dat)) {}

        ~SortableSegmentTree() {
            outer_node::dealloc_all(_root);
        }

        size_type size() {
            return outer_node::safe_size(_root);
        }

        auto operator[](size_type k) {
            struct proxy {
                outer_node_pointer root;
                size_type k;
                operator value_type()&& { return outer_node::get_at(root, k); }
                value_type operator=(const value_type& val)&& { return outer_node::set_at(root, k, val), val; }
            };
            return proxy{ _root, k };
        }
        value_type get(size_type k) {
            assert(0 <= k and k < size());
            return outer_node::get_at(_root, k);
        }
        // returns old value
        value_type set_value(size_type k, const value_type& val) {
            assert(0 <= k and k < size());
            return outer_node::set_at(_root, k, val);
        }
        // returns old {key, value}
        std::pair<key_type, value_type> set_key_value(size_type i, const key_type& key, const value_type& val) {
            assert(0 <= i and i < size());
            auto [tl, tm, tr] = outer_node::split_at_range(_root, i, i + 1);
            inner_node_pointer tm_inner = outer_node::inner(tm);
            std::pair<key_type, value_type> res = inner_node::set(tm_inner, key, val);
            inner_node::update(tm_inner);
            _root = outer_node::concat(tl, outer_node::update(tm), tr);
            return res;
        }

        void insert(size_type i, const key_type& key, const value_type& val) {
            assert(0 <= i and i <= size());
            auto [tl, tr] = outer_node::split_at(_root, i);
            auto tm = outer_node::alloc_node(inner_node::alloc_node(key, val));
            _root = outer_node::concat(tl, tm, tr);
        }
        void push_front(const key_type& key, const value_type& val) { insert(0, key, val); }
        void push_back(const key_type& key, const value_type& val) { insert(size(), key, val); }

        std::pair<key_type, value_type> erase(size_type i) {
            assert(0 <= i and i < size());
            auto [tl, tm, tr] = outer_node::split_at_range(_root, i, i + 1);
            _root = outer_node::concat(tl, tr);
            inner_node_pointer tm_inner = outer_node::inner(tm);
            std::pair<key_type, value_type> res { std::move(inner_node::key(tm_inner)), std::move(inner_node::value(tm_inner)) };
            outer_node::dealloc_node(tm);
            return res;
        }
        std::pair<key_type, value_type> pop_front() { erase(0); }
        std::pair<key_type, value_type> pop_back() { erase(size() - 1); }

        SortableSegmentTree split(size_type i) {
            assert(0 <= i and i <= size());
            auto [root_l, root_r] = outer_node::split_at(_root, i);
            _root = root_l;
            return SortableSegmentTree{ root_r };
        }
        void concat(SortableSegmentTree tr) {
            _root = outer_node::concat(_root, tr->_root);
        }

        value_type prod(size_type l, size_type r) {
            assert(0 <= l and l <= r and r <= size());
            if (l == r) return e();
            if (r - l == 1) return (*this)[l];
            return outer_node::prod(_root, l, r);
        }

        enum struct SortingPolicy { ascending, descending };
        void sort(size_type l, size_type r, SortingPolicy policy = SortingPolicy::ascending) {
            assert(0 <= l and l <= r and r <= size());
            if (l == r) return;
            auto [tl, tm, tr] = outer_node::split_at_range(_root, l, r);
            _root = outer_node::concat(tl, outer_node::alloc_node(outer_node::merge_all(tm), policy == SortingPolicy::descending), tr);
        }
        void sort_asc(size_type l, size_type r) { sort(l, r, SortingPolicy::ascending); }
        void sort_dsc(size_type l, size_type r) { sort(l, r, SortingPolicy::descending); }

        // returns { r := max{ r' | f(prod(l, r')) = true }, prod(l, r) }
        template <typename Predicate, std::enable_if_t<std::is_invocable_r_v<bool, Predicate, value_type>, std::nullptr_t> = nullptr>
        std::pair<size_type, value_type> max_right(size_type l, const Predicate& f) {
            assert(0 <= l and l <= size());
            assert(f(e()));
            auto [new_root, r, s] = outer_node::max_right(_root, l, f);
            _root = new_root;
            return { r, s };
        }
        // returns { l := min{ l' | f(prod(l', r)) = true }, prod(l, r) }
        template <typename Predicate, std::enable_if_t<std::is_invocable_r_v<bool, Predicate, value_type>, std::nullptr_t> = nullptr>
        std::pair<size_type, value_type> min_left(size_type r, const Predicate& f) {
            assert(0 <= r and r <= size());
            assert(f(e()));
            auto [new_root, l, s] = outer_node::min_left(_root, r, f);
            _root = new_root;
            return { l, s };
        }

        template <typename Func, std::enable_if_t<std::is_invocable_r_v<void, Func, key_type, value_type>, std::nullptr_t> = nullptr>
        void foreach(const Func& f, bool reversed = false) {
            outer_node::foreach(_root, reversed, f);
        }
        std::vector<key_type> dump_keys() {
            std::vector<key_type> res(size());
            auto it = res.begin();
            foreach([&it](const key_type& key, const value_type&) { *it++ = key; });
            return res;
        }
        std::vector<value_type> dump_values() {
            std::vector<value_type> res(size());
            auto it = res.begin();
            foreach([&it](const key_type&, const value_type& val) { *it++ = val; });
            return res;
        }
        std::vector<std::pair<key_type, value_type>> dump_entries() {
            std::vector<std::pair<key_type, value_type>> res(size());
            auto it = res.begin();
            foreach([&it](const key_type& key, const value_type& val) { *it++ = std::pair{ key, val }; });
            return res;
        }
    };
} // namespace suisen

#endif // SUISEN_SORTABLE_SEGTREE

// acl/atcoder/modint

// acl/atcoder/modint.hpp
#ifndef ATCODER_MODINT_HPP
#define ATCODER_MODINT_HPP 1

#include <cassert>
#include <numeric>
#include <type_traits>

#ifdef _MSC_VER
#include <intrin.h>
#endif

// acl/atcoder/internal_math

// acl/atcoder/internal_math.hpp
#ifndef ATCODER_INTERNAL_MATH_HPP
#define ATCODER_INTERNAL_MATH_HPP 1

#include <utility>

#ifdef _MSC_VER
#include <intrin.h>
#endif

namespace atcoder {

namespace internal {

// @param m `1 <= m`
// @return x mod m
constexpr long long safe_mod(long long x, long long m) {
    x %= m;
    if (x < 0) x += m;
    return x;
}

// Fast modular multiplication by barrett reduction
// Reference: https://en.wikipedia.org/wiki/Barrett_reduction
// NOTE: reconsider after Ice Lake
struct barrett {
    unsigned int _m;
    unsigned long long im;

    // @param m `1 <= m`
    explicit barrett(unsigned int m) : _m(m), im((unsigned long long)(-1) / m + 1) {}

    // @return m
    unsigned int umod() const { return _m; }

    // @param a `0 <= a < m`
    // @param b `0 <= b < m`
    // @return `a * b % m`
    unsigned int mul(unsigned int a, unsigned int b) const {
        // [1] m = 1
        // a = b = im = 0, so okay

        // [2] m >= 2
        // im = ceil(2^64 / m)
        // -> im * m = 2^64 + r (0 <= r < m)
        // let z = a*b = c*m + d (0 <= c, d < m)
        // a*b * im = (c*m + d) * im = c*(im*m) + d*im = c*2^64 + c*r + d*im
        // c*r + d*im < m * m + m * im < m * m + 2^64 + m <= 2^64 + m * (m + 1) < 2^64 * 2
        // ((ab * im) >> 64) == c or c + 1
        unsigned long long z = a;
        z *= b;
#ifdef _MSC_VER
        unsigned long long x;
        _umul128(z, im, &x);
#else
        unsigned long long x =
            (unsigned long long)(((unsigned __int128)(z)*im) >> 64);
#endif
        unsigned long long y = x * _m;
        return (unsigned int)(z - y + (z < y ? _m : 0));
    }
};

// @param n `0 <= n`
// @param m `1 <= m`
// @return `(x ** n) % m`
constexpr long long pow_mod_constexpr(long long x, long long n, int m) {
    if (m == 1) return 0;
    unsigned int _m = (unsigned int)(m);
    unsigned long long r = 1;
    unsigned long long y = safe_mod(x, m);
    while (n) {
        if (n & 1) r = (r * y) % _m;
        y = (y * y) % _m;
        n >>= 1;
    }
    return r;
}

// Reference:
// M. Forisek and J. Jancina,
// Fast Primality Testing for Integers That Fit into a Machine Word
// @param n `0 <= n`
constexpr bool is_prime_constexpr(int n) {
    if (n <= 1) return false;
    if (n == 2 || n == 7 || n == 61) return true;
    if (n % 2 == 0) return false;
    long long d = n - 1;
    while (d % 2 == 0) d /= 2;
    constexpr long long bases[3] = {2, 7, 61};
    for (long long a : bases) {
        long long t = d;
        long long y = pow_mod_constexpr(a, t, n);
        while (t != n - 1 && y != 1 && y != n - 1) {
            y = y * y % n;
            t <<= 1;
        }
        if (y != n - 1 && t % 2 == 0) {
            return false;
        }
    }
    return true;
}
template <int n> constexpr bool is_prime = is_prime_constexpr(n);

// @param b `1 <= b`
// @return pair(g, x) s.t. g = gcd(a, b), xa = g (mod b), 0 <= x < b/g
constexpr std::pair<long long, long long> inv_gcd(long long a, long long b) {
    a = safe_mod(a, b);
    if (a == 0) return {b, 0};

    // Contracts:
    // [1] s - m0 * a = 0 (mod b)
    // [2] t - m1 * a = 0 (mod b)
    // [3] s * |m1| + t * |m0| <= b
    long long s = b, t = a;
    long long m0 = 0, m1 = 1;

    while (t) {
        long long u = s / t;
        s -= t * u;
        m0 -= m1 * u;  // |m1 * u| <= |m1| * s <= b

        // [3]:
        // (s - t * u) * |m1| + t * |m0 - m1 * u|
        // <= s * |m1| - t * u * |m1| + t * (|m0| + |m1| * u)
        // = s * |m1| + t * |m0| <= b

        auto tmp = s;
        s = t;
        t = tmp;
        tmp = m0;
        m0 = m1;
        m1 = tmp;
    }
    // by [3]: |m0| <= b/g
    // by g != b: |m0| < b/g
    if (m0 < 0) m0 += b / s;
    return {s, m0};
}

// Compile time primitive root
// @param m must be prime
// @return primitive root (and minimum in now)
constexpr int primitive_root_constexpr(int m) {
    if (m == 2) return 1;
    if (m == 167772161) return 3;
    if (m == 469762049) return 3;
    if (m == 754974721) return 11;
    if (m == 998244353) return 3;
    int divs[20] = {};
    divs[0] = 2;
    int cnt = 1;
    int x = (m - 1) / 2;
    while (x % 2 == 0) x /= 2;
    for (int i = 3; (long long)(i)*i <= x; i += 2) {
        if (x % i == 0) {
            divs[cnt++] = i;
            while (x % i == 0) {
                x /= i;
            }
        }
    }
    if (x > 1) {
        divs[cnt++] = x;
    }
    for (int g = 2;; g++) {
        bool ok = true;
        for (int i = 0; i < cnt; i++) {
            if (pow_mod_constexpr(g, (m - 1) / divs[i], m) == 1) {
                ok = false;
                break;
            }
        }
        if (ok) return g;
    }
}
template <int m> constexpr int primitive_root = primitive_root_constexpr(m);

// @param n `n < 2^32`
// @param m `1 <= m < 2^32`
// @return sum_{i=0}^{n-1} floor((ai + b) / m) (mod 2^64)
unsigned long long floor_sum_unsigned(unsigned long long n,
                                      unsigned long long m,
                                      unsigned long long a,
                                      unsigned long long b) {
    unsigned long long ans = 0;
    while (true) {
        if (a >= m) {
            ans += n * (n - 1) / 2 * (a / m);
            a %= m;
        }
        if (b >= m) {
            ans += n * (b / m);
            b %= m;
        }

        unsigned long long y_max = a * n + b;
        if (y_max < m) break;
        // y_max < m * (n + 1)
        // floor(y_max / m) <= n
        n = (unsigned long long)(y_max / m);
        b = (unsigned long long)(y_max % m);
        std::swap(m, a);
    }
    return ans;
}

}  // namespace internal

}  // namespace atcoder

#endif  // ATCODER_INTERNAL_MATH_HPP

// acl/atcoder/internal_type_traits

// acl/atcoder/internal_type_traits.hpp
#ifndef ATCODER_INTERNAL_TYPE_TRAITS_HPP
#define ATCODER_INTERNAL_TYPE_TRAITS_HPP 1

#include <cassert>
#include <numeric>
#include <type_traits>

namespace atcoder {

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

}  // namespace atcoder

#endif  // ATCODER_INTERNAL_TYPE_TRAITS_HPP

namespace atcoder {

namespace internal {

struct modint_base {};
struct static_modint_base : modint_base {};

template <class T> using is_modint = std::is_base_of<modint_base, T>;
template <class T> using is_modint_t = std::enable_if_t<is_modint<T>::value>;

}  // namespace internal

template <int m, std::enable_if_t<(1 <= m)>* = nullptr>
struct static_modint : internal::static_modint_base {
    using mint = static_modint;

  public:
    static constexpr int mod() { return m; }
    static mint raw(int v) {
        mint x;
        x._v = v;
        return x;
    }

    static_modint() : _v(0) {}
    template <class T, internal::is_signed_int_t<T>* = nullptr>
    static_modint(T v) {
        long long x = (long long)(v % (long long)(umod()));
        if (x < 0) x += umod();
        _v = (unsigned int)(x);
    }
    template <class T, internal::is_unsigned_int_t<T>* = nullptr>
    static_modint(T v) {
        _v = (unsigned int)(v % umod());
    }

    int val() const { return _v; }

    mint& operator++() {
        _v++;
        if (_v == umod()) _v = 0;
        return *this;
    }
    mint& operator--() {
        if (_v == 0) _v = umod();
        _v--;
        return *this;
    }
    mint operator++(int) {
        mint result = *this;
        ++*this;
        return result;
    }
    mint operator--(int) {
        mint result = *this;
        --*this;
        return result;
    }

    mint& operator+=(const mint& rhs) {
        _v += rhs._v;
        if (_v >= umod()) _v -= umod();
        return *this;
    }
    mint& operator-=(const mint& rhs) {
        _v -= rhs._v;
        if (_v >= umod()) _v += umod();
        return *this;
    }
    mint& operator*=(const mint& rhs) {
        unsigned long long z = _v;
        z *= rhs._v;
        _v = (unsigned int)(z % umod());
        return *this;
    }
    mint& operator/=(const mint& rhs) { return *this = *this * rhs.inv(); }

    mint operator+() const { return *this; }
    mint operator-() const { return mint() - *this; }

    mint pow(long long n) const {
        assert(0 <= n);
        mint x = *this, r = 1;
        while (n) {
            if (n & 1) r *= x;
            x *= x;
            n >>= 1;
        }
        return r;
    }
    mint inv() const {
        if (prime) {
            assert(_v);
            return pow(umod() - 2);
        } else {
            auto eg = internal::inv_gcd(_v, m);
            assert(eg.first == 1);
            return eg.second;
        }
    }

    friend mint operator+(const mint& lhs, const mint& rhs) {
        return mint(lhs) += rhs;
    }
    friend mint operator-(const mint& lhs, const mint& rhs) {
        return mint(lhs) -= rhs;
    }
    friend mint operator*(const mint& lhs, const mint& rhs) {
        return mint(lhs) *= rhs;
    }
    friend mint operator/(const mint& lhs, const mint& rhs) {
        return mint(lhs) /= rhs;
    }
    friend bool operator==(const mint& lhs, const mint& rhs) {
        return lhs._v == rhs._v;
    }
    friend bool operator!=(const mint& lhs, const mint& rhs) {
        return lhs._v != rhs._v;
    }

  private:
    unsigned int _v;
    static constexpr unsigned int umod() { return m; }
    static constexpr bool prime = internal::is_prime<m>;
};

template <int id> struct dynamic_modint : internal::modint_base {
    using mint = dynamic_modint;

  public:
    static int mod() { return (int)(bt.umod()); }
    static void set_mod(int m) {
        assert(1 <= m);
        bt = internal::barrett(m);
    }
    static mint raw(int v) {
        mint x;
        x._v = v;
        return x;
    }

    dynamic_modint() : _v(0) {}
    template <class T, internal::is_signed_int_t<T>* = nullptr>
    dynamic_modint(T v) {
        long long x = (long long)(v % (long long)(mod()));
        if (x < 0) x += mod();
        _v = (unsigned int)(x);
    }
    template <class T, internal::is_unsigned_int_t<T>* = nullptr>
    dynamic_modint(T v) {
        _v = (unsigned int)(v % mod());
    }

    int val() const { return _v; }

    mint& operator++() {
        _v++;
        if (_v == umod()) _v = 0;
        return *this;
    }
    mint& operator--() {
        if (_v == 0) _v = umod();
        _v--;
        return *this;
    }
    mint operator++(int) {
        mint result = *this;
        ++*this;
        return result;
    }
    mint operator--(int) {
        mint result = *this;
        --*this;
        return result;
    }

    mint& operator+=(const mint& rhs) {
        _v += rhs._v;
        if (_v >= umod()) _v -= umod();
        return *this;
    }
    mint& operator-=(const mint& rhs) {
        _v += mod() - rhs._v;
        if (_v >= umod()) _v -= umod();
        return *this;
    }
    mint& operator*=(const mint& rhs) {
        _v = bt.mul(_v, rhs._v);
        return *this;
    }
    mint& operator/=(const mint& rhs) { return *this = *this * rhs.inv(); }

    mint operator+() const { return *this; }
    mint operator-() const { return mint() - *this; }

    mint pow(long long n) const {
        assert(0 <= n);
        mint x = *this, r = 1;
        while (n) {
            if (n & 1) r *= x;
            x *= x;
            n >>= 1;
        }
        return r;
    }
    mint inv() const {
        auto eg = internal::inv_gcd(_v, mod());
        assert(eg.first == 1);
        return eg.second;
    }

    friend mint operator+(const mint& lhs, const mint& rhs) {
        return mint(lhs) += rhs;
    }
    friend mint operator-(const mint& lhs, const mint& rhs) {
        return mint(lhs) -= rhs;
    }
    friend mint operator*(const mint& lhs, const mint& rhs) {
        return mint(lhs) *= rhs;
    }
    friend mint operator/(const mint& lhs, const mint& rhs) {
        return mint(lhs) /= rhs;
    }
    friend bool operator==(const mint& lhs, const mint& rhs) {
        return lhs._v == rhs._v;
    }
    friend bool operator!=(const mint& lhs, const mint& rhs) {
        return lhs._v != rhs._v;
    }

  private:
    unsigned int _v;
    static internal::barrett bt;
    static unsigned int umod() { return bt.umod(); }
};
template <int id> internal::barrett dynamic_modint<id>::bt(998244353);

using modint998244353 = static_modint<998244353>;
using modint1000000007 = static_modint<1000000007>;
using modint = dynamic_modint<-1>;

namespace internal {

template <class T>
using is_static_modint = std::is_base_of<internal::static_modint_base, T>;

template <class T>
using is_static_modint_t = std::enable_if_t<is_static_modint<T>::value>;

template <class> struct is_dynamic_modint : public std::false_type {};
template <int id>
struct is_dynamic_modint<dynamic_modint<id>> : public std::true_type {};

template <class T>
using is_dynamic_modint_t = std::enable_if_t<is_dynamic_modint<T>::value>;

}  // namespace internal

}  // namespace atcoder

#endif  // ATCODER_MODINT_HPP

using mint = atcoder::modint998244353;

using S = std::tuple<mint, mint, mint>;
S make(mint a, mint b) {
    return { a, b, b };
}
S op(S x, S y) {
    const auto& [xa, xb, rxb] = x;
    const auto& [ya, yb, ryb] = y;
    return { xa * ya, ya * xb + yb, xa * ryb + rxb };
}
S e() {
    return { 1, 0, 0 };
}
S toggle(S x) {
    const auto& [xa, xb, rxb] = x;
    return { xa, rxb, xb };
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    using SortableSegmentTree = suisen::SortableSegmentTree<S, op, e, toggle>;
    using size_type = SortableSegmentTree::size_type;
    using key_type = SortableSegmentTree::key_type;

    int n, q;
    std::cin >> n >> q;

    std::vector<std::pair<key_type, S>> init(n);
    for (int i = 0; i < n; ++i) {
        key_type p;
        int a, b;
        std::cin >> p >> a >> b;
        init[i] = { p, make(a, b) };
    }

    SortableSegmentTree seg(init);
    while (q --> 0) {
        int query_type;
        std::cin >> query_type;
        if (query_type == 0) {
            size_type i;
            key_type p;
            int a, b;
            std::cin >> i >> p >> a >> b;
            seg.set_key_value(i, p, make(a, b));
        } else if (query_type == 1) {
            size_type l, r;
            int x;
            std::cin >> l >> r >> x;
            auto [a, b, _] = seg.prod(l, r);
            std::cout << (a * x + b).val() << '\n';
        } else if (query_type == 2) {
            size_type l, r;
            std::cin >> l >> r;
            seg.sort_asc(l, r);
        } else {
            size_type l, r;
            std::cin >> l >> r;
            seg.sort_dsc(l, r);
        }
    }
}
