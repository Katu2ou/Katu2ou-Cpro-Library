/*
  <区間 bitwise AND・OR・区間最大値>
    RangeBitwiseMax st(a);           // 非負整数の vector a から構築．C++17
    RangeBitwiseMax st(n, initial);  // 長さ n の一様な列．initial 省略時は 0
    st.bit_and(l,r,x);               // a[i] &= x
    st.bit_or(l,r,x);                // a[i] |= x
    st.assign(l,r,x);                // a[i] = x
    st.set(i,x);                     // 位置 i を x に変更
    st.max(l,r);                     // 区間最大値．空なら 0
    st.get(i);                       // a[i] の現在値
    st.size();                       // int．要素数
    0 始まり，半開区間 [l,r)．値とマスクは std::uint64_t．更新の返り値は void．

    [仕組み]
    遅延作用を (v & keep) | ones で表す．AND と OR の集約値が異なるビットは
    0 と 1 が混在する．そこを書き換えなければ各要素の大小関係が保存される．
    定数への代入も即時に処理できる．それ以外は子へ降りる．

    [計算量]
    構築・空間 O(n)，取得 O(log(n+2))．ビット幅 B=64 として q 操作の合計は
    O(B(n + q log(n+2)))．全節点にある混在ビットの総数を考えると，完全に
    覆った節点で再帰するたび 1 以上減り，増えるのは更新区間の境界上だけ．
    [検証] tests/segment-tree-beats-test.cpp
*/
#ifndef KATU2OU_SEGMENT_TREE_BEATS_BITWISE_CPP
#define KATU2OU_SEGMENT_TREE_BEATS_BITWISE_CPP

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

class RangeBitwiseMax {
    using U = std::uint64_t;
    static constexpr U full = ~U(0);
    struct Tag {
        U keep = full, ones = 0;
        U operator()(U x) const { return (x & keep) | ones; }
    };
    struct Node {
        U band = 0, bor = 0, mx = 0;
        Tag lazy;
    };
    int n_;
    std::vector<Node> tree;

    void pull(int k) {
        const Node &a = tree[2*k], &b = tree[2*k+1];
        tree[k] = {a.band & b.band, a.bor | b.bor, std::max(a.mx,b.mx), {}};
    }
    template<class T>
    void build(int k, int l, int r, const std::vector<T>& a) {
        if (r-l == 1) {
            assert(a[l] >= 0);
            U x = a[l];
            tree[k] = {x,x,x,{}};
            return;
        }
        int m = (l+r)/2;
        build(2*k, l, m, a);
        build(2*k+1, m, r, a);
        pull(k);
    }
    void apply(int k, Tag f) {
        Node &s = tree[k];
        s.mx = f(s.mx);
        s.band = f(s.band);
        s.bor = f(s.bor);
        s.lazy = {s.lazy.keep & f.keep, f(s.lazy.ones)};
    }
    void push(int k) {
        Tag f = tree[k].lazy;
        if (f.keep == full) return;
        apply(2*k, f);
        apply(2*k+1, f);
        tree[k].lazy = {};
    }
    void update(int k, int l, int r, int a, int b, Tag f) {
        if (b <= l || r <= a) return;
        U mixed = tree[k].band ^ tree[k].bor;
        if (a <= l && r <= b && (f.keep == 0 || !(mixed & ~f.keep))) {
            apply(k,f);
            return;
        }
        push(k);
        int m = (l+r)/2;
        update(2*k, l, m, a, b, f);
        update(2*k+1, m, r, a, b, f);
        pull(k);
    }
    void change(int l, int r, Tag f) {
        assert(0 <= l && l <= r && r <= n_);
        if (l < r) update(1, 0, n_, l, r, f);
    }
    U query(int k, int l, int r, int a, int b) {
        if (b <= l || r <= a) return 0;
        if (a <= l && r <= b) return tree[k].mx;
        push(k);
        int m = (l+r)/2;
        return std::max(query(2*k,l,m,a,b),query(2*k+1,m,r,a,b));
    }

public:
    template<class T>
    explicit RangeBitwiseMax(const std::vector<T>& a) : n_(int(a.size())), tree(4*a.size()) {
        if (n_) build(1, 0, n_, a);
    }
    explicit RangeBitwiseMax(int n, U initial = 0) : RangeBitwiseMax(std::vector<U>(n,initial)) {}
    int size() const { return n_; }
    void bit_and(int l, int r, U x) { change(l,r,{x,0}); }
    void bit_or(int l, int r, U x) { change(l,r,{~x,x}); }
    void assign(int l, int r, U x) { change(l,r,{0,x}); }
    void set(int i, U x) { assign(i,i+1,x); }
    U get(int i) { return max(i,i+1); }
    U max(int l, int r) {
        assert(0 <= l && l <= r && r <= n_);
        return l == r ? 0 : query(1,0,n_,l,r);
    }
};
#endif
