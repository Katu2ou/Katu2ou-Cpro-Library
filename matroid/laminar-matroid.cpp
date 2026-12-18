/*
  <Laminar Matroid / 入れ子集合の容量制約>
    LaminarMatroid m(parent,cap,group); 節点は 0～k-1，根の親は -1．複数の根も可．
    要素 e は group[e] とその全祖先の容量を各 1 消費する．内部節点への所属も可．
    size() は要素数 n．set(I) は各部分木の採用数と最も近い満杯の祖先を求める．
    circuit(e) はその祖先の部分木にある全採用要素と e．満杯の祖先がなければ空．
    構築・set は O(n+k)，問い合わせ O(1+|回路|)，空間 O(n+k)．
    例  LaminarMatroid m({-1,0,0},{2,1,2},{1,1,2}); 根全体で 2 個，節点 1 で 1 個．
*/
#ifndef KATU2OU_LAMINAR_MATROID
#define KATU2OU_LAMINAR_MATROID
#include "matroid-common.cpp"

class LaminarMatroid {
    using Ids=std::vector<int>;
    Ids par, cap, group, order, end, start, tight, chosen;
    std::vector<Ids> members;
public:
    LaminarMatroid(Ids parent,Ids capacity,Ids group_of)
        : par(std::move(parent)),cap(std::move(capacity)),group(std::move(group_of)),
          end(par.size()),start(par.size()+1),tight(par.size()),members(par.size()) {
        int k=int(par.size());
        assert(int(cap.size())==k);
        std::vector<Ids> children(k);
        Ids st;
        for (int u=0;u<k;++u) {
            assert(cap[u]>=0 && par[u]>=-1 && par[u]<k);
            if (par[u]<0) st.push_back(u);
            else children[par[u]].push_back(u);
        }
        while (!st.empty()) {
            int u=st.back(); st.pop_back();
            if (u<0) { end[~u]=int(order.size()); continue; }
            order.push_back(u);
            st.push_back(~u);
            for (int v : children[u]) st.push_back(v);
        }
        assert(int(order.size())==k);
        for (int i=0;i<size();++i) {
            assert(0<=group[i] && group[i]<k);
            members[group[i]].push_back(i);
        }
    }
    int size() const { return int(group.size()); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        chosen.clear();
        for (int j=0;j<int(order.size());++j) {
            start[j]=int(chosen.size());
            for (int e : members[order[j]]) if (I[e]) chosen.push_back(e);
        }
        start.back()=int(chosen.size());
        for (int j=0;j<int(order.size());++j) {
            int u=order[j];
            int qty=start[end[u]]-start[j];
            assert(qty<=cap[u]);
            tight[u]=qty==cap[u] ? j : (par[u]<0 ? -1 : tight[par[u]]);
        }
    }
    Ids circuit(int e) const {
        int j=tight[group[e]];
        if (j<0) return {};
        Ids c(chosen.begin()+start[j],chosen.begin()+start[end[order[j]]]);
        c.push_back(e);
        return c;
    }
};
#endif
