/*
  <分割マトロイド>
    PartitionMatroid m(n,k,r,part); 要素 i はグループ part[i]（0～k-1）に属する．
    r[p] はグループ p の採用上限．0 も可．size() は n を返す．
    set(I) は独立集合 I の採用要素をグループ別に並べる．O(n+k)．
    circuit(e) は追加可能なら空，満杯なら同じグループの採用要素と e を返す．
    e は未採用とする．返す集合を C として O(1+|C|)．空間 O(n+k)．
    例  PartitionMatroid m(3,2,{1,1},{0,0,1}); m.set({true,false,false});
        m.circuit(1) は {0,1}，m.circuit(2) は空．
*/
#ifndef KATU2OU_PARTITION_MATROID
#define KATU2OU_PARTITION_MATROID
#include "matroid-common.cpp"

class PartitionMatroid {
    std::vector<std::vector<int>> chosen;
public:
    int n, k;
    std::vector<int> r, part, cnt;
    std::vector<bool> currentI;
    PartitionMatroid(int size_, int groups, std::vector<int> capacity, std::vector<int> group)
        : chosen(groups), n(size_), k(groups), r(std::move(capacity)), part(std::move(group)), cnt(k) {
        assert(int(r.size())==k && int(part.size())==n);
        assert(std::all_of(r.begin(),r.end(),[](int x){ return x>=0; }));
        assert(std::all_of(part.begin(),part.end(),[&](int x){ return 0<=x && x<k; }));
    }
    int size() const { return n; }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==n);
        currentI=I;
        for (auto& b : chosen) b.clear();
        for (int e=0;e<n;++e) if (I[e]) chosen[part[e]].push_back(e);
        for (int i=0;i<k;++i) {
            cnt[i]=int(chosen[i].size());
            assert(cnt[i]<=r[i]);
        }
    }
    std::vector<int> circuit(int e) const {
        int p=part[e];
        if (cnt[p]<r[p]) return {};
        std::vector<int> result;
        result.reserve(cnt[p]+1);
        result.insert(result.end(),chosen[p].begin(),chosen[p].end());
        result.push_back(e);
        return result;
    }
};
#endif
