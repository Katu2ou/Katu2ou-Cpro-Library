/*
  <独立集合への分割 / Matroid Partition>
    auto z=matroid_partition(m,k); 同一の m を k 個使い，割り当てられる要素数を最大化．
    auto z=matroid_partition(vector<M>{a,b,...}); 異なる制約にも対応（型が異なる場合は
    vector<AnyMatroid>）．z.part[e] は所属番号または -1，z.size は採用数，z.full は全採用可否．
    minimum_matroid_partition(m) は全要素を覆う最少分割を optional で返す．
    ループを含む場合は nullopt．空なら 0 組．z.groups は使う組数．
    arboricity(V,edges) は無向グラフの辺を分ける最小森林数．自己ループがあれば -1．
    固定 k では MatroidUnion の add を n 回行う．最少分割は k を倍増後に二分探索する．
    PartitionMatroid（グループごとの容量制約）とは用途が違う．
*/
#ifndef KATU2OU_MATROID_PARTITION
#define KATU2OU_MATROID_PARTITION
#include "matroid-union.cpp"
#include "graph-matroid.cpp"

struct MatroidPartitionResult {
    int groups, size;
    bool full;
    std::vector<int> part;
};

namespace matroid_detail {
template<class M>
MatroidPartitionResult partition_by_union(MatroidUnion<M> m,int k) {
    int count=0;
    for (int e=0;e<m.size();++e) count+=m.add(e);
    return {k,count,count==m.size(),m.assignment()};
}
}
template<class M>
MatroidPartitionResult matroid_partition(const M& m,int k) {
    return matroid_detail::partition_by_union(MatroidUnion<M>(m,k),k);
}
template<class M>
MatroidPartitionResult matroid_partition(std::vector<M> list) {
    int k=int(list.size());
    return matroid_detail::partition_by_union(MatroidUnion<M>(std::move(list)),k);
}
template<class M>
std::optional<MatroidPartitionResult> minimum_matroid_partition(M m) {
    int n=m.size();
    if (!n) return MatroidPartitionResult{0,0,true,{}};
    m.set(std::vector<bool>(n));
    for (int i=0;i<n;++i) if (!m.circuit(i).empty()) return std::nullopt;
    int lo=0,hi=1;
    auto best=matroid_partition(m,hi);
    while (!best.full) {
        lo=hi; hi=std::min(n,2*hi);
        best=matroid_partition(m,hi);
    }
    while (hi-lo>1) {
        int k=lo+(hi-lo)/2;
        auto z=matroid_partition(m,k);
        if (z.full) { hi=k; best=std::move(z); }
        else lo=k;
    }
    return best;
}
inline int arboricity(int V,const std::vector<std::pair<int,int>>& edges) {
    auto z=minimum_matroid_partition(GraphMatroid(V,edges));
    return z ? z->groups : -1;
}
#endif
