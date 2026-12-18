/*
  <GF(2) 線形マトロイド / XOR 基底>
    BinaryLinearMatroid m(vector<unsigned long long>{3,5,6}); 1 整数を 1 行とする．
    BinaryLinearMatroid m(rows); vector<bitset<D>> なら任意のビット幅に対応．
    BinaryLinearMatroid m(d,blocks); 各行を下位から 64 bit ずつ uint64_t に格納．
    size() は行数 n．set(I) は XOR 独立な r 行から基底を作る．
    circuit(e) は未選択行が独立なら空，従属なら XOR が 0 になる行番号（e を含む）．
    例  上記 m で m.set({true,true,false}); m.circuit(2) は {0,1,2}．
    B=ceil(d/64)+ceil(r/64) として set は O(n+d+r^2 B)，
    問い合わせ O(1+(r+1)B)，空間 O(n(1+ceil(d/64))+d+rB)．
*/
#ifndef KATU2OU_BINARY_LINEAR_MATROID
#define KATU2OU_BINARY_LINEAR_MATROID
#include "matroid-common.cpp"
#include <bitset>

class BinaryLinearMatroid {
    using U=std::uint64_t;
    using Row=std::vector<U>;
    int d, words;
    std::vector<Row> rows, basis;
    std::vector<int> pivot, ids;
    int reduce(Row& v) const {
        for (int j=0;j<words;++j) while (v[j]) {
            int p=64*j+__builtin_ctzll(v[j]);
            if (pivot[p]<0) return p;
            const Row& b=basis[pivot[p]];
            for (int t=j;t<int(v.size());++t) v[t]^=b[t];
        }
        return d;
    }
public:
    template<class T,std::enable_if_t<std::is_integral_v<T>,int> = 0>
    explicit BinaryLinearMatroid(const std::vector<T>& a) : d(64),words(1) {
        for (T x : a) rows.push_back({U(x)});
    }
    template<std::size_t D>
    explicit BinaryLinearMatroid(const std::vector<std::bitset<D>>& a)
        : d(int(D)),words((d+63)/64),rows(a.size(),Row(words)) {
        for (int e=0;e<size();++e) for (int j=0;j<d;++j)
            if (a[e][j]) rows[e][j/64]|=U(1)<<(j%64);
    }
    BinaryLinearMatroid(int dim, std::vector<Row> a)
        : d(dim),words((dim+63)/64),rows(std::move(a)) {
        assert(d>=0);
        for (auto& v : rows) {
            assert(int(v.size())==words);
            if (d%64) v.back()&=(U(1)<<(d%64))-1;
        }
    }
    int size() const { return int(rows.size()); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        ids.clear(); basis.clear(); pivot.assign(d,-1);
        for (int e=0;e<size();++e) if (I[e]) ids.push_back(e);
        for (int i=0;i<int(ids.size());++i) {
            Row v=rows[ids[i]];
            v.resize(words+(ids.size()+63)/64);
            v[words+i/64]=U(1)<<(i%64);
            int j=reduce(v);
            assert(j<d);
            pivot[j]=i;
            basis.push_back(std::move(v));
        }
    }
    std::vector<int> circuit(int e) const {
        Row v=rows[e];
        v.resize(words+(ids.size()+63)/64);
        if (reduce(v)!=d) return {};
        std::vector<int> c{e};
        for (int j=words;j<int(v.size());++j)
            for (U x=v[j];x;x&=x-1) c.push_back(ids[64*(j-words)+__builtin_ctzll(x)]);
        return c;
    }
};
using GF2LinearMatroid=BinaryLinearMatroid;
#endif
