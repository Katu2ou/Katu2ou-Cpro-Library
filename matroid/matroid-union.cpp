/*
  <マトロイド和 / Matroid Union>
    MatroidUnion m(base,k); 同じマトロイド k 個の和．k=0 なら空集合だけが独立．
    MatroidUnion m(vector<M>{a,b,...}); 全て同じ台集合の非空列．異種なら M=AnyMatroid．
    size() は元の要素数 n．I を k 個の独立集合に分けられるとき独立．
    set(I) は前回の割り当てを可能な限り残し，新しい要素を順に追加する．
    circuit(e) は追加可能なら空，それ以外なら交換探索で到達した集合（e を含む）．
    add(e) は未採用の e を追加できれば状態を更新して true，できなければ false．
    assignment() は各要素の所属番号 0～k-1，未採用は -1．
    各成分の set を S，circuit を C，採用数を r とする．空間は各成分に加え O(n(k+1))．
    1 探索は O(n+(r+1)k(C+1))．成功時は変更した高々 k 成分の再構築が加わる．
    set の探索数は新規採用数．例  MatroidUnion m(GraphMatroid(V,edges),2);
*/
#ifndef KATU2OU_MATROID_UNION
#define KATU2OU_MATROID_UNION
#include "matroid-common.cpp"

template<class M>
class MatroidUnion {
    using Ids=std::vector<int>;
    using Mask=std::vector<bool>;
    std::vector<M> parts;
    std::vector<Mask> groups;
    Ids owner;
    void init(int n) {
        groups.assign(parts.size(),Mask(n));
        owner.assign(n,-1);
        for (int i=0;i<int(parts.size());++i) {
            assert(parts[i].size()==n);
            parts[i].set(groups[i]);
        }
    }
    void refresh(const Mask& touched) {
        for (int j=0;j<int(parts.size());++j) if (touched[j]) parts[j].set(groups[j]);
    }
    // 最短の交換列を終端からたどる．失敗時の到達集合は基本回路そのもの．
    Ids search(int e,bool commit) {
        assert(owner[e]<0);
        Ids prev(size(),-1), q{e};
        prev[e]=e;
        for (int h=0;h<int(q.size());++h) {
            int x=q[h];
            for (int j=0;j<int(parts.size());++j) if (owner[x]!=j) {
                auto c=parts[j].circuit(x);
                if (c.empty()) {
                    if (!commit) return {};
                    Mask touched(parts.size());
                    int dest=j;
                    for (int v=x;;v=prev[v]) {
                        int old=owner[v];
                        if (old>=0) groups[old][v]=false;
                        groups[dest][v]=true;
                        owner[v]=dest;
                        touched[dest]=true;
                        if (v==e) break;
                        dest=old;
                    }
                    refresh(touched);
                    return {};
                }
                for (int y : c) if (prev[y]<0) {
                    prev[y]=x;
                    q.push_back(y);
                }
            }
        }
        return q;
    }
public:
    MatroidUnion(const M& m,int k) {
        assert(k>=0);
        parts.assign(k,m);
        init(m.size());
    }
    explicit MatroidUnion(std::vector<M> ms) : parts(std::move(ms)) {
        assert(!parts.empty());
        init(parts.front().size());
    }
    int size() const { return int(owner.size()); }
    const Ids& assignment() const { return owner; }
    bool add(int e) { return search(e,true).empty(); }
    Ids circuit(int e) { return search(e,false); }
    void set(const Mask& I) {
        assert(int(I.size())==size());
        Mask touched(parts.size());
        for (int e=0;e<size();++e) if (!I[e] && owner[e]>=0) {
            int j=owner[e];
            groups[j][e]=false;
            owner[e]=-1;
            touched[j]=true;
        }
        refresh(touched);
        for (int e=0;e<size();++e) if (I[e] && owner[e]<0) {
            bool ok=add(e);
            assert(ok);
            (void)ok;
        }
    }
};
#endif
