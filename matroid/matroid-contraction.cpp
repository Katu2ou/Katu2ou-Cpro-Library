/*
  <縮約 / Contraction>
    ContractedMatroid m(base,{1,4}); 指定した要素集合 F を縮約し台集合から取り除く．
    size() は n-|F|．残った要素は元の番号の昇順に 0 から振り直す．
    original_id(i) は元の番号，local_id(e) は新番号（F の要素なら -1）．
    F が独立なら，I が縮約後に独立 ⇔ I∪F が元で独立．F が従属でも F の基を使える．
    全ての必須要素の採用が必要なら事前に独立性を確認するか交差の required を使う．
    set(I) は F の基も加えて設定．circuit(e) は基の要素を除いた回路を新番号で返す．
    構築 O(n+|F|C+(rank(F)+1)S)，set O(n+S)，circuit O(C)．S,C は元の操作時間．
*/
#ifndef KATU2OU_MATROID_CONTRACTION
#define KATU2OU_MATROID_CONTRACTION
#include "matroid-common.cpp"

template<class M>
class ContractedMatroid {
    M base;
    std::vector<bool> fixed;
    std::vector<int> old, local;
public:
    ContractedMatroid(M m,const std::vector<int>& F) : base(std::move(m)),local(base.size(),-1) {
        auto mask=matroid_detail::mask_of(base.size(),F);
        fixed=matroid_detail::basis(base,mask);
        for (int i=0;i<base.size();++i) if (!mask[i]) {
            local[i]=int(old.size());
            old.push_back(i);
        }
    }
    int size() const { return int(old.size()); }
    int original_id(int i) const { return old[i]; }
    int local_id(int e) const { return local[e]; }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        auto a=fixed;
        for (int i=0;i<size();++i) a[old[i]]=I[i];
        base.set(a);
    }
    std::vector<int> circuit(int e) {
        std::vector<int> result;
        for (int x : base.circuit(old[e])) if (local[x]>=0) result.push_back(local[x]);
        return result;
    }
};
#endif
