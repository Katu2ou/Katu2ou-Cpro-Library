/*
  <区間 chmin・chmax・加算・代入と区間二乗和>
    RangeChminChmaxSquareSum st(a);           // 整数の vector a から構築．C++17，GCC / Clang
    RangeChminChmaxSquareSum st(n, initial);  // 長さ n の一様な列．initial 省略時は 0
    st.chmin(l,r,x);                          // a[i] ← min(a[i], x)
    st.chmax(l,r,x);                          // a[i] ← max(a[i], x)
    st.add(l,r,x);                            // a[i] += x
    st.assign(l,r,x);                         // a[i] = x
    st.set(i,x);                              // 位置 i を x に変更
    st.sum_sq(l,r);                           // __int128．Σ a[i]^2
    st.sum(l,r);                              // __int128．Σ a[i]
    st.get(i);                                // long long．a[i] の現在値
    st.size();                                // int．要素数
    0 始まり，半開区間 [l,r)．空区間の和と二乗和は 0．更新の返り値は void．
    要素・更新引数は long long．全時点で絶対値 10^13 以下を想定する．

    [仕組み]
    最大値 M だけを x に下げられるとき，二乗和に (x^2−M^2)×最大値の個数を加える．
    最小値も対称．第 2 極値は極値と異なる値を使い，等しくなる場合は子へ降りる．
    一律 d の加算では，加算前の和を使い 2d×和 + d^2×区間長 を二乗和に加える．
    [計算量] 構築・空間 O(n)，取得 O(log(n+2))，更新は償却 O(log^2(n+2))．
    [検証] tests/segment-tree-beats-test.cpp，tests/range_chmin_chmax_add_range_sum.cpp
*/
#ifndef KATU2OU_SEGMENT_TREE_BEATS_SQUARE_SUM_CPP
#define KATU2OU_SEGMENT_TREE_BEATS_SQUARE_SUM_CPP

#include <algorithm>
#include <cassert>
#include <limits>
#include <vector>

class RangeChminChmaxSquareSum {
    using Value = long long;
    using Sum = __int128;
    static constexpr Value bound = std::numeric_limits<Value>::max();
    struct Node {
        Sum sum = 0, sq = 0;
        Value mn = 0, mn2 = bound, mx = 0, mx2 = -bound, delta = 0;
        int nmin = 0, nmax = 0;
    };
    enum class Kind { Chmin, Chmax, Add, Assign };
    int n_;
    std::vector<Node> tree;

    static Sum square(Value x) { return Sum(x)*x; }
    void fill_node(int k, int len, Value x) {
        tree[k] = {Sum(x)*len, square(x)*len, x, bound, x, -bound, 0, len, len};
    }
    void pull(int k) {
        const Node &a = tree[2*k], &b = tree[2*k+1];
        Node &s = tree[k];
        s.sum = a.sum + b.sum;
        s.sq = a.sq + b.sq;
        s.mn = std::min(a.mn,b.mn);
        s.mx = std::max(a.mx,b.mx);
        s.mn2 = std::min(a.mn == s.mn ? a.mn2 : a.mn, b.mn == s.mn ? b.mn2 : b.mn);
        s.mx2 = std::max(a.mx == s.mx ? a.mx2 : a.mx, b.mx == s.mx ? b.mx2 : b.mx);
        s.nmin = (a.mn == s.mn ? a.nmin : 0) + (b.mn == s.mn ? b.nmin : 0);
        s.nmax = (a.mx == s.mx ? a.nmax : 0) + (b.mx == s.mx ? b.nmax : 0);
        s.delta = 0;
    }
    template<class T>
    void build(int k, int l, int r, const std::vector<T>& a) {
        if (r-l == 1) {
            fill_node(k,1,a[l]);
            return;
        }
        int m = (l+r)/2;
        build(2*k, l, m, a);
        build(2*k+1, m, r, a);
        pull(k);
    }
    void shift_node(int k, int len, Value d) {
        Node &s = tree[k];
        s.sq += 2*s.sum*d + square(d)*len;
        s.sum += Sum(d)*len;
        s.mn += d;
        s.mx += d;
        if (s.mn2 != bound) s.mn2 += d;
        if (s.mx2 != -bound) s.mx2 += d;
        if (s.mn != s.mx) s.delta += d;
    }
    void lower_max(int k, Value x) {
        Node &s = tree[k];
        assert(s.mx2 < x && x < s.mx);
        s.sum += Sum(x-s.mx)*s.nmax;
        s.sq += (square(x)-square(s.mx))*s.nmax;
        if (s.mn == s.mx) s.mn = x;
        if (s.mn2 == s.mx) s.mn2 = x;
        s.mx = x;
    }
    void raise_min(int k, Value x) {
        Node &s = tree[k];
        assert(s.mn < x && x < s.mn2);
        s.sum += Sum(x-s.mn)*s.nmin;
        s.sq += (square(x)-square(s.mn))*s.nmin;
        if (s.mx == s.mn) s.mx = x;
        if (s.mx2 == s.mn) s.mx2 = x;
        s.mn = x;
    }
    void push_child(int child, int len, const Node& parent) {
        if (parent.mn == parent.mx) {
            fill_node(child,len,parent.mn);
            return;
        }
        if (parent.delta) shift_node(child,len,parent.delta);
        if (tree[child].mx > parent.mx) lower_max(child,parent.mx);
        if (tree[child].mn < parent.mn) raise_min(child,parent.mn);
    }
    void push(int k, int left_len, int right_len) {
        push_child(2*k,left_len,tree[k]);
        push_child(2*k+1,right_len,tree[k]);
        tree[k].delta = 0;
    }
    void update(int k, int l, int r, int a, int b, Kind kind, Value x) {
        if (b <= l || r <= a) return;
        const Node &s = tree[k];
        if (kind == Kind::Chmin && s.mx <= x) return;
        if (kind == Kind::Chmax && s.mn >= x) return;
        if (a <= l && r <= b) {
            if (kind == Kind::Add) return shift_node(k,r-l,x);
            if (kind == Kind::Assign || (kind == Kind::Chmin && x <= s.mn)
                                     || (kind == Kind::Chmax && x >= s.mx))
                return fill_node(k,r-l,x);
            if (kind == Kind::Chmin && s.mx2 < x) return lower_max(k,x);
            if (kind == Kind::Chmax && x < s.mn2) return raise_min(k,x);
        }
        int m = (l+r)/2;
        push(k,m-l,r-m);
        update(2*k,l,m,a,b,kind,x);
        update(2*k+1,m,r,a,b,kind,x);
        pull(k);
    }
    void change(int l, int r, Kind kind, Value x) {
        assert(0 <= l && l <= r && r <= n_);
        if (l < r) update(1,0,n_,l,r,kind,x);
    }
    Sum query(int k, int l, int r, int a, int b, Sum Node::*field) {
        if (b <= l || r <= a) return 0;
        if (a <= l && r <= b) return tree[k].*field;
        int m = (l+r)/2;
        push(k,m-l,r-m);
        return query(2*k,l,m,a,b,field) + query(2*k+1,m,r,a,b,field);
    }

public:
    template<class T>
    explicit RangeChminChmaxSquareSum(const std::vector<T>& a) : n_(int(a.size())), tree(4*a.size()) {
        if (n_) build(1,0,n_,a);
    }
    explicit RangeChminChmaxSquareSum(int n, Value initial = 0)
        : RangeChminChmaxSquareSum(std::vector<Value>(n,initial)) {}
    int size() const { return n_; }
    void chmin(int l, int r, Value x) { change(l,r,Kind::Chmin,x); }
    void chmax(int l, int r, Value x) { change(l,r,Kind::Chmax,x); }
    void add(int l, int r, Value x) { change(l,r,Kind::Add,x); }
    void assign(int l, int r, Value x) { change(l,r,Kind::Assign,x); }
    void set(int i, Value x) { assign(i,i+1,x); }
    Value get(int i) { return Value(sum(i,i+1)); }
    Sum sum(int l, int r) {
        assert(0 <= l && l <= r && r <= n_);
        return l == r ? 0 : query(1,0,n_,l,r,&Node::sum);
    }
    Sum sum_sq(int l, int r) {
        assert(0 <= l && l <= r && r <= n_);
        return l == r ? 0 : query(1,0,n_,l,r,&Node::sq);
    }
};
#endif
