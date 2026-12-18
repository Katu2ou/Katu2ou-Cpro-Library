/*
  <区間加算・代入・chmax と現在および過去の区間最大値>
    RangeHistoricalMax st(a);           // 整数の vector a から構築．C++17
    RangeHistoricalMax st(n, initial);  // 長さ n の一様な列．initial 省略時は 0
    st.add(l,r,d);                      // a[i] += d
    st.assign(l,r,x);                   // a[i] = x．過去の記録は残す
    st.chmax(l,r,x);                    // a[i] ← max(a[i], x)
    st.set(i,x);                        // 位置 i を x に変更．過去の記録は残す
    st.get(i);                          // a[i] の現在値
    st.max(l,r);                        // 現在の区間最大値
    st.history_max(l,r);                // 初期状態から現在までに [l,r) 内で現れた最大値
    st.history_max(i,i+1);              // 位置 i の過去最大値
    st.size();                          // int．要素数
    0 始まり，半開区間 [l,r)．更新は void，値は long long．空区間の最大値は LLONG_MIN．
    初期値・代入値・chmax の引数の絶対値と，加算量の絶対値の総和はそれぞれ 10^18 以下を想定．

    [仕組み]
    この操作集合は通常の遅延セグ木で扱える．単調な関数 h(v) = max(v + d, b) を
    2 個持ち，更新後の値 now と，更新の途中で到達した最大値 peak を表す．
    g の後に f を適用したときの peak は max(g.peak(v), f.peak(g.now(v)))．
    例えば +10, -10 と更新すると現在値は元に戻るが，子には途中の +10 も伝わる．
    [計算量] 構築・空間 O(n)，更新・取得は各 O(log(n+2))．
    [検証] tests/segment-tree-beats-test.cpp
*/
#ifndef KATU2OU_SEGMENT_TREE_BEATS_HISTORICAL_MAX_CPP
#define KATU2OU_SEGMENT_TREE_BEATS_HISTORICAL_MAX_CPP

#include <algorithm>
#include <cassert>
#include <limits>
#include <vector>

class RangeHistoricalMax {
    using Value = long long;
    static constexpr Value neg = std::numeric_limits<Value>::lowest();
    struct Transform {
        Value d = 0, b = neg;
        bool identity() const { return d == 0 && b == neg; }
    };
    struct Tag {
        Transform now, peak;
    };
    struct Node {
        Value mx = neg, ever = neg;
        Tag lazy;
    };
    int n_;
    std::vector<Node> tree;

    static Value plus(Value x, Value y) {
        return x == neg || y == neg ? neg : x+y;
    }
    static Value eval(Transform f, Value x) {
        return std::max(plus(x,f.d),f.b);
    }
    // compose(f,g) は先に g，次に f を適用する．
    static Transform compose(Transform f, Transform g) {
        return {plus(g.d,f.d),eval(f,g.b)};
    }
    static Tag compose(Tag f, Tag g) {
        Transform h = compose(f.peak,g.now);
        return {compose(f.now,g.now), {std::max(g.peak.d,h.d), std::max(g.peak.b,h.b)}};
    }
    void pull(int k) {
        const Node &a = tree[2*k], &b = tree[2*k+1];
        tree[k] = {std::max(a.mx,b.mx),std::max(a.ever,b.ever),{}};
    }
    template<class T>
    void build(int k, int l, int r, const std::vector<T>& a) {
        if (r-l == 1) {
            Value x = a[l];
            tree[k] = {x,x,{}};
            return;
        }
        int m = (l+r)/2;
        build(2*k,l,m,a);
        build(2*k+1,m,r,a);
        pull(k);
    }
    void apply(int k, Tag f) {
        Node &s = tree[k];
        s.ever = std::max(s.ever,eval(f.peak,s.mx));
        s.mx = eval(f.now,s.mx);
        s.lazy = compose(f,s.lazy);
    }
    void push(int k) {
        Tag f = tree[k].lazy;
        if (f.now.identity() && f.peak.identity()) return;
        apply(2*k,f);
        apply(2*k+1,f);
        tree[k].lazy = {};
    }
    void update(int k, int l, int r, int a, int b, Tag f) {
        if (b <= l || r <= a) return;
        if (a <= l && r <= b) return apply(k,f);
        int m = (l+r)/2;
        push(k);
        update(2*k,l,m,a,b,f);
        update(2*k+1,m,r,a,b,f);
        pull(k);
    }
    void change(int l, int r, Tag f) {
        assert(0 <= l && l <= r && r <= n_);
        if (l < r) update(1,0,n_,l,r,f);
    }
    Value query(int k, int l, int r, int a, int b, Value Node::*field) {
        if (b <= l || r <= a) return neg;
        if (a <= l && r <= b) return tree[k].*field;
        int m = (l+r)/2;
        push(k);
        return std::max(query(2*k,l,m,a,b,field),query(2*k+1,m,r,a,b,field));
    }

public:
    template<class T>
    explicit RangeHistoricalMax(const std::vector<T>& a) : n_(int(a.size())), tree(4*a.size()) {
        if (n_) build(1,0,n_,a);
    }
    explicit RangeHistoricalMax(int n, Value initial = 0)
        : RangeHistoricalMax(std::vector<Value>(n,initial)) {}
    int size() const { return n_; }
    void add(int l, int r, Value d) { change(l,r,{{d,neg},{std::max(0LL,d),neg}}); }
    void assign(int l, int r, Value x) { change(l,r,{{neg,x},{0,x}}); }
    void chmax(int l, int r, Value x) { change(l,r,{{0,x},{0,x}}); }
    void set(int i, Value x) { assign(i,i+1,x); }
    Value get(int i) { return max(i,i+1); }
    Value max(int l, int r) {
        assert(0 <= l && l <= r && r <= n_);
        return l == r ? neg : query(1,0,n_,l,r,&Node::mx);
    }
    Value history_max(int l, int r) {
        assert(0 <= l && l <= r && r <= n_);
        return l == r ? neg : query(1,0,n_,l,r,&Node::ever);
    }
};
#endif
