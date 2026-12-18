/*
  <線形マトロイド（一般の体）>
    LinearMatroid<T> m(rows); rows[e] が要素 e の d 次元ベクトル．
    T は modint など +,-,*,/ と零判定が正確な体の型．整数除算は使用不可．
    size() は要素数 n．set(I) は独立な r 本を掃き出し，元の行の線形結合も保持する．
    circuit(e) は未選択行を消去し，残差が非零なら空，零なら表現に現れた行と e を返す．
    零ベクトルなら {e}．set は O(n+d+r^2(d+r))，問い合わせ O((r+1)(d+r+1))．
    空間 O(nd+d+r(d+r))．例  LinearMatroid<mint> m({{1,0},{0,1},{1,1}});
*/
#ifndef KATU2OU_LINEAR_MATROID
#define KATU2OU_LINEAR_MATROID
#include "matroid-common.cpp"

template<class T>
class LinearMatroid {
    static_assert(!std::is_integral_v<T>, "use a field type, e.g. modint");
    using Row=std::vector<T>;
    int d;
    std::vector<Row> rows, basis;
    std::vector<int> pivot, ids;

    // 先頭 d 成分を消す．後半の成分には同じ行基本変形を適用する．
    int reduce(Row& v) const {
        for (int j=0;j<d;++j) if (!(v[j]==T(0))) {
            if (pivot[j]<0) return j;
            const Row& b=basis[pivot[j]];
            T t=v[j];
            for (int k=j;k<int(v.size());++k) v[k]=v[k]-t*b[k];
        }
        return d;
    }
public:
    explicit LinearMatroid(std::vector<Row> a)
        : d(a.empty()?0:int(a[0].size())), rows(std::move(a)) {
        assert(std::all_of(rows.begin(),rows.end(),[&](const Row& v){return int(v.size())==d;}));
    }
    int size() const { return int(rows.size()); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        ids.clear(); basis.clear(); pivot.assign(d,-1);
        for (int e=0;e<size();++e) if (I[e]) ids.push_back(e);
        for (int i=0;i<int(ids.size());++i) {
            Row v=rows[ids[i]];
            v.resize(d+ids.size(),T(0));
            v[d+i]=T(1);
            int j=reduce(v);
            assert(j<d);
            T scale=T(1)/v[j];
            for (int k=j;k<int(v.size());++k) v[k]=v[k]*scale;
            pivot[j]=i;
            basis.push_back(std::move(v));
        }
    }
    std::vector<int> circuit(int e) const {
        Row v=rows[e];
        v.resize(d+ids.size(),T(0));
        if (reduce(v)!=d) return {};
        std::vector<int> c{e};
        for (int i=0;i<int(ids.size());++i) if (!(v[d+i]==T(0))) c.push_back(ids[i]);
        return c;
    }
};
#endif
