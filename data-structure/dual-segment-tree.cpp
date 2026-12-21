/*
<Dual Segment Tree / 双対セグメント木>
    - 区間内の全要素への作用と，一点の取得・上書きを扱う．値同士の積を定義する必要はない．
    - DualSegmentTree<S,F,mapping,composition,id> として使う．S は要素の型，F は作用の型．
      合成順は ACL の lazy_segtree と同じ．区間の添字は 0 始まり，右端を含まない．

[できること]
        - DualSegmentTree(const vector<S>& a)
            配列 a をコピーして長さ n の木を作る．構築・空間計算量 O(n+1)．

        - DualSegmentTree(int len, const S& x)
            長さ len >= 0 の全要素を x で初期化する．構築・空間計算量 O(len+1)．

        - void apply(int l, int r, const F& f)
            0 <= l <= r <= n とする．l <= i < r を満たす全要素を mapping(f,a[i]) に更新する．
            l == r なら何もしない．計算量 O(log(n+1)+1)．

        - S get(int i) const
            0 <= i < n とする．これまでに適用された全ての作用を反映した現在値を返す．
            計算量 O(log(n+1))．

        - void set(int i, S x)
            0 <= i < n とする．それまでの更新を踏まえた位置 i の値を x で上書きする．
            以後の作用は x に対して適用される．計算量 O(log(n+1))．

    [構造]  次の 3 関数を呼び出し側で定義する．計算量は各関数を O(1) とした場合．
        - S mapping(F f,S x)
            1 要素 x に作用 f を適用した値を返す．
        - F composition(F f,F g)
            先に g，次に f を適用する合成作用を返す．
            mapping(composition(f,g),x) == mapping(f,mapping(g,x)) が必要．
        - F id()
            任意の x を変化させない恒等作用を返す．
        - 部分更新時に親の作用を子へ伝えて時間順を保つ．get は葉から根へ順に作用を適用する．

    [使用例]  C++17，using namespace std; を想定
        struct F { long long a,b; };
        long long mapping(F f,long long x) { return f.a*x+f.b; }
        F composition(F f,F g) { return {f.a*g.a,f.a*g.b+f.b}; }
        F id() { return {1,0}; }

        int main() {
            DualSegmentTree<long long,F,mapping,composition,id> st(4,1);
            st.apply(0,3,{0,5});   // 代入後は 5,5,5,1
            st.apply(1,4,{1,2});   // 加算後は 5,7,7,3
            st.set(2,10);
            assert(st.get(0) == 5 && st.get(1) == 7);
            assert(st.get(2) == 10 && st.get(3) == 3);
        }

    [検証]  tests/abc-library/data.cpp
*/
#ifndef KATU2OU_DATA_STRUCTURE_DUAL_SEGMENT_TREE_CPP
#define KATU2OU_DATA_STRUCTURE_DUAL_SEGMENT_TREE_CPP

#include <cassert>
#include <vector>

template<class S,class F,auto mapping,auto composition,auto id>
class DualSegmentTree {
    int n,base=1;
    std::vector<S> data;
    std::vector<F> lazy;
    void push(int p) {
        for (int c:{2*p,2*p+1}) lazy[c]=composition(lazy[p],lazy[c]);
        lazy[p]=id();
    }
    void update(int p,int l,int r,int a,int b,const F& f) {
        if (b<=l || r<=a) return;
        if (a<=l && r<=b) {
            lazy[p]=composition(f,lazy[p]);
            return;
        }
        push(p);
        int m=l+(r-l)/2;
        update(p*2,l,m,a,b,f);
        update(p*2+1,m,r,a,b,f);
    }
public:
    explicit DualSegmentTree(const std::vector<S>& a) : n(int(a.size())),data(a) {
        while (base<n) base*=2;
        lazy.assign(base*2,id());
    }
    DualSegmentTree(int len,const S& x) : DualSegmentTree(std::vector<S>(len,x)) {}
    void apply(int l,int r,const F& f) {
        assert(0<=l && l<=r && r<=n);
        if (l<r) update(1,0,base,l,r,f);
    }
    S get(int i) const {
        assert(0<=i && i<n);
        S x=data[i];
        for (int p=i+base;p;p/=2) x=mapping(lazy[p],x);
        return x;
    }
    void set(int i,S x) {
        assert(0<=i && i<n);
        int p=i+base;
        for (int h=base;h>1;h/=2) push(p/h);
        lazy[p]=id();
        data[i]=x;
    }
};

#endif
