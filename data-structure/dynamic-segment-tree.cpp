/*
<Dynamic Segment Tree / 動的セグメント木>
    - 座標を事前登録せず，巨大な整数区間で一点更新と区間積を行う．
      例えば座標が ±10^12 に及ぶ場合も，更新で通った節点だけを作る．
    - DynamicSegmentTree<S,op,e> の S は値の型．I は内部で使う long long の別名．
      S op(S a,S b) は左の区間の積 a と右の区間の積 b をこの順に結合する．結合則が必要．
      S e() は両側単位元．未更新の全座標の初期値と空区間の積も e()．

[できること]
        ※ 以下では管理する半開区間を [lo,hi)，幅を U = hi-lo とする．op と e は O(1) と仮定する．
        - DynamicSegmentTree(I l, I r)
            lo=l，hi=r とする空の木を構築する．l <= r が必要．負の座標も使える．
            計算量 O(1)．

        - void set(I x, S v)
            位置 x の値を v に上書きする．lo <= x < hi が必要．
            計算量は償却 O(log(U+1))．

        - void multiply(I x, S v)
            位置 x の値 a を op(a,v) に変更する．lo <= x < hi が必要．
            区間和なら一点加算，文字列連結なら末尾への追加となる．計算量は償却 O(log(U+1))．

        - S get(I x) const
            位置 x の現在値を返す．lo <= x < hi が必要．未更新なら e()．
            計算量 O(log(U+1))．

        - S prod(I l, I r) const
            lo <= l <= r <= hi とする．[l,r) の値を座標の小さい順に結合した結果を返す．
            l == r なら e()．計算量 O(1+log(U+1))．

        - S all_prod() const
            管理区間全体の積を返す．計算量 O(1)．

    [構造]
        - 各節点で区間の積と左右の子の添字を持つ．存在しない子の積は e() とする．
            読み出しでは節点を作らない．e() を代入しても作成済みの節点は残る．
        - k 個の相異なる座標を更新したときの空間計算量は O(1+k log(U+1))．
            中点の計算に __int128 を使う．値の演算結果が S に収まるよう型を選ぶこと．

    [使用例]  C++17，using namespace std; を想定
        long long add(long long a,long long b) { return a+b; }
        long long zero() { return 0; }

        int main() {
            DynamicSegmentTree<long long,add,zero> st(-1000000000000LL,1000000000000LL);
            st.set(-7,5);
            st.multiply(-7,3);
            st.set(100,4);
            assert(st.get(-7) == 8 && st.get(0) == 0);
            assert(st.prod(-7,100) == 8);  // 右端の 100 は含まない
            assert(st.all_prod() == 12);
        }

    [検証]  tests/abc-library/data.cpp
*/
#ifndef KATU2OU_DATA_STRUCTURE_DYNAMIC_SEGMENT_TREE_CPP
#define KATU2OU_DATA_STRUCTURE_DYNAMIC_SEGMENT_TREE_CPP

#include <cassert>
#include <vector>

template<class S, auto op, auto e>
class DynamicSegmentTree {
    using I=long long;
    struct Node { S value=e(); int left=-1,right=-1; };
    std::vector<Node> nodes;
    I lo,hi;
    S value(int p) const { return p<0 ? e() : nodes[p].value; }
    static I mid(I l,I r) { return I(l+(__int128(r)-l)/2); }
    int change(int p,I l,I r,I x,const S& v,bool mul) {
        if (p<0) {
            p=int(nodes.size());
            nodes.emplace_back();
        }
        if (l+1==r) nodes[p].value=mul ? op(nodes[p].value,v) : v;
        else {
            I m=mid(l,r);
            // 再帰中に vector が再確保されるため，参照を保持しない．
            if (x<m) nodes[p].left=change(nodes[p].left,l,m,x,v,mul);
            else nodes[p].right=change(nodes[p].right,m,r,x,v,mul);
            nodes[p].value=op(value(nodes[p].left),value(nodes[p].right));
        }
        return p;
    }
    S query(int p,I l,I r,I a,I b) const {
        if (p<0 || r<=a || b<=l) return e();
        if (a<=l && r<=b) return nodes[p].value;
        I m=mid(l,r);
        return op(query(nodes[p].left,l,m,a,b),query(nodes[p].right,m,r,a,b));
    }
public:
    DynamicSegmentTree(I l,I r) : nodes(1), lo(l),hi(r) { assert(l<=r); }
    void set(I x,S v) { assert(lo<=x && x<hi); change(0,lo,hi,x,v,false); }
    void multiply(I x,S v) { assert(lo<=x && x<hi); change(0,lo,hi,x,v,true); }
    S get(I x) const { assert(lo<=x && x<hi); return prod(x,x+1); }
    S prod(I l,I r) const {
        assert(lo<=l && l<=r && r<=hi);
        return l==r ? e() : query(0,lo,hi,l,r);
    }
    S all_prod() const { return nodes[0].value; }
};

#endif
