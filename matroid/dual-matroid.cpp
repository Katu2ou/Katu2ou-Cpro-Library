/*
  <双対マトロイド>
    DualMatroid m(base); size() は元と同じ n．I が独立 ⇔ 補集合が元の基を含む．
    set(I) は補集合の基 B を作り，B の各要素と交換できる非基要素を逆引きする．
    circuit(e) は，B から e を除いても補集合内で基を作れれば空，
    それ以外は e と，交換で基に入れられる I の要素を返す．
    元の set を S，circuit を C，ランクを r として set は O((r+1)S+n(C+1))，
    問い合わせ O(1+|回路|)，追加空間 O(n(r+1))．グラフには CographicMatroid もある．
*/
#ifndef KATU2OU_DUAL_MATROID
#define KATU2OU_DUAL_MATROID
#include "matroid-common.cpp"

template<class M>
class DualMatroid {
    M base;
    std::vector<std::vector<int>> cuts;
public:
    explicit DualMatroid(M m) : base(std::move(m)) {}
    int size() const { return base.size(); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==size());
        auto outside=I;
        outside.flip();
        auto b=matroid_detail::basis(base,outside);
        cuts.assign(size(),{});
        for (int i=0;i<size();++i) if (b[i]) cuts[i].push_back(i);
        for (int e=0;e<size();++e) if (!b[e]) {
            auto c=base.circuit(e);
            assert(!c.empty());
            for (int x : c) if (x!=e && !cuts[x].empty()) {
                if (I[e]) cuts[x].push_back(e);
                else cuts[x].clear();
            }
        }
    }
    std::vector<int> circuit(int e) const { return cuts[e]; }
};
#endif
