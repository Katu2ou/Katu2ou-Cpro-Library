/*
  <単一マトロイドの重み付き貪欲法>
    auto z=matroid_greedy(m,w,maximize=true,k=-1);
    w は要素ごとの整数重み（64 bit まで）．maximize=false なら最小化．
    k=-1 では個数自由（有利な重みだけ採用），k>=0 ではちょうど k 個を選ぶ．
    z.feasible が false なら指定個数は不可能．成功時 z.selected は採用マスク，
    z.size は採用数，z.weight は重み和（__int128）．
    構成した基を得るには k にランクを指定するか，matroid_basis(m,w) を使う．
    matroid_basis(m,w,false) なら最小重み基．返り値の型は同じ．
    set が S，circuit が C，採用数 r として O(n log(n+2)+nC+(r+1)S)．
*/
#ifndef KATU2OU_MATROID_GREEDY
#define KATU2OU_MATROID_GREEDY
#include "matroid-common.cpp"

struct MatroidGreedyResult {
    bool feasible=false;
    int size=0;
    MatroidWeight weight=0;
    std::vector<bool> selected;
};
namespace matroid_detail {
template<class M,class T>
MatroidGreedyResult greedy(M& m,const std::vector<T>& w,bool maximize,int k,bool basis_only) {
    static_assert(std::is_integral_v<T> && sizeof(T)<=8);
    const int n=m.size();
    assert(int(w.size())==n && k>=-1);
    MatroidGreedyResult z;
    z.selected.assign(n,false);
    Ids order(n);
    std::iota(order.begin(),order.end(),0);
    auto gain=[&](int i)->MatroidWeight {return maximize ? MatroidWeight(w[i]) : -MatroidWeight(w[i]);};
    std::stable_sort(order.begin(),order.end(),[&](int x,int y){return gain(x)>gain(y);});
    m.set(z.selected);
    for (int e : order) {
        if (z.size==k || (!basis_only && k<0 && gain(e)<=0)) break;
        if (!m.circuit(e).empty()) continue;
        z.selected[e]=true;
        z.weight+=MatroidWeight(w[e]);
        ++z.size;
        m.set(z.selected);
    }
    z.feasible=k<0 || z.size==k;
    return z;
}
}
template<class M,class T>
MatroidGreedyResult matroid_greedy(M m,const std::vector<T>& w,bool maximize=true,int k=-1) {
    return matroid_detail::greedy(m,w,maximize,k,false);
}
template<class M,class T>
MatroidGreedyResult matroid_basis(M m,const std::vector<T>& w,bool maximize=true) {
    return matroid_detail::greedy(m,w,maximize,-1,true);
}
#endif
