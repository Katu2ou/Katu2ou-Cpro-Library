/*
  <区間整数除算・区間代入・区間和>
    RangeDivSum st(a);             // 整数の vector a から構築．C++17，GCC / Clang
    RangeDivSum st(n, initial);    // 長さ n の一様な列．initial 省略時は 0
    st.divide(l,r,x);              // a[i] ← floor(a[i]/x)．x は正の整数
    st.assign(l,r,x);              // a[l,r) の各値を x に置き換える
    st.set(i,x);                   // a[i] = x
    st.get(i);                     // long long．a[i] の現在値
    st.sum(l,r);                   // __int128．区間和（空なら 0）
    st.size();                     // int．要素数
    0 始まり，半開区間 [l,r)．値は 0 以上 LLONG_MAX 以下．更新関数の返り値は void．

    [仕組み]
    区間最小値と最大値の商が等しければ，その区間の全要素を同じ商に代入する．
    mn == mx は全要素が等しいことを表し，子へ伝える代入値も兼ねる．
    除数の積を遅延保持しないため，大きな除数が連続しても積の桁あふれは起きない．

    [計算量]
    構築・空間 O(n)．点操作，区間代入，区間和は O(log(n+2))．
    全 q 操作で O((n+q) log(n+2) log(V+2))．V は初期値と代入値の最大．
    同値の連続区間に分ける．新しい切れ目は 1 操作で両端の高々 2 箇所．
    代入で作る一様な区間も 1 操作で高々 1 個である．
    整数除算で値が変わるたび半分以下になる．一様な区間は O(log(n+2)) で更新できる．
    [検証] tests/segment-tree-beats-test.cpp，tests/abc256-ex.cpp
*/
#ifndef KATU2OU_SEGMENT_TREE_BEATS_DIV_CPP
#define KATU2OU_SEGMENT_TREE_BEATS_DIV_CPP

#include <algorithm>
#include <cassert>
#include <vector>

class RangeDivSum {
    using Value = long long;
    using Sum = __int128;
    struct Node {
        Sum sum = 0;
        Value mn = 0, mx = 0;
    };
    int n_;
    std::vector<Node> tree;

    void pull(int k) {
        const Node &a = tree[2*k], &b = tree[2*k+1];
        tree[k] = {a.sum + b.sum, std::min(a.mn,b.mn), std::max(a.mx,b.mx)};
    }
    void fill_node(int k, int len, Value x) {
        tree[k] = {Sum(x)*len, x, x};
    }
    void push(int k, int left_len, int right_len) {
        Node &s = tree[k];
        if (s.mn == s.mx) {
            fill_node(2*k, left_len, s.mn);
            fill_node(2*k+1, right_len, s.mn);
        }
    }
    template<class T>
    void build(int k, int l, int r, const std::vector<T>& a) {
        if (r-l == 1) {
            assert(a[l] >= 0);
            fill_node(k, 1, a[l]);
            return;
        }
        int m = (l+r)/2;
        build(2*k, l, m, a);
        build(2*k+1, m, r, a);
        pull(k);
    }
    // 区間全体を一度に更新できたときだけ true．失敗時は節点を変更しない．
    bool try_update(int k, int len, Value x) {
        const Node &s = tree[k];
        Value q = s.mn / x;
        if (q != s.mx / x) return false;
        fill_node(k, len, q);
        return true;
    }
    void update(int k, int l, int r, int a, int b, Value x, bool overwrite) {
        if (b <= l || r <= a) return;
        if (!overwrite && tree[k].mx == 0) return;
        if (a <= l && r <= b) {
            if (overwrite) {
                fill_node(k, r-l, x);
                return;
            }
            if (try_update(k, r-l, x)) return;
        }
        int m = (l+r)/2;
        push(k, m-l, r-m);
        update(2*k, l, m, a, b, x, overwrite);
        update(2*k+1, m, r, a, b, x, overwrite);
        pull(k);
    }
    Sum query(int k, int l, int r, int a, int b) {
        if (b <= l || r <= a) return 0;
        if (a <= l && r <= b) return tree[k].sum;
        int m = (l+r)/2;
        push(k, m-l, r-m);
        return query(2*k, l, m, a, b) + query(2*k+1, m, r, a, b);
    }

public:
    template<class T>
    explicit RangeDivSum(const std::vector<T>& a) : n_(int(a.size())), tree(4*a.size()) {
        if (n_) build(1, 0, n_, a);
    }
    explicit RangeDivSum(int n, Value initial = 0) : RangeDivSum(std::vector<Value>(n, initial)) {}
    int size() const { return n_; }
    void assign(int l, int r, Value x) {
        assert(0 <= l && l <= r && r <= n_ && x >= 0);
        if (l < r) update(1, 0, n_, l, r, x, true);
    }
    void set(int i, Value x) { assign(i, i+1, x); }
    Value get(int i) { return Value(sum(i, i+1)); }
    Sum sum(int l, int r) {
        assert(0 <= l && l <= r && r <= n_);
        return l == r ? 0 : query(1, 0, n_, l, r);
    }
    void divide(int l, int r, Value x) {
        assert(0 <= l && l <= r && r <= n_ && x > 0);
        if (l < r && x != 1) update(1, 0, n_, l, r, x, false);
    }
};
#endif
