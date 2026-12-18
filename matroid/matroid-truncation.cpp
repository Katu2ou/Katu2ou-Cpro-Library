/*
  <切り詰め / Truncation>
    TruncatedMatroid m(base,k); 元の独立性に個数上限 k を追加する．要素番号は不変．
    size() は元の要素数 n．set(I) は O(n+S)，circuit(e) は O(C+1+|返す回路|)．
    元の回路があるときはそれを返す．元では追加可能でも上限に達していれば I+e を返す．
    S,C は元の set，circuit の計算時間．k=0 なら全要素がループ．
*/
#ifndef KATU2OU_MATROID_TRUNCATION
#define KATU2OU_MATROID_TRUNCATION
#include "matroid-common.cpp"

template<class M>
class TruncatedMatroid {
    M base;
    int cap;
    std::vector<int> chosen;
public:
    TruncatedMatroid(M m,int k) : base(std::move(m)),cap(k) { assert(k>=0); }
    int size() const { return base.size(); }
    void set(const std::vector<bool>& I) {
        chosen.clear();
        for (int i=0;i<size();++i) if (I[i]) chosen.push_back(i);
        assert(int(chosen.size())<=cap);
        base.set(I);
    }
    std::vector<int> circuit(int e) {
        auto c=base.circuit(e);
        if (c.empty() && int(chosen.size())==cap) {
            c=chosen;
            c.push_back(e);
        }
        return c;
    }
};
#endif
