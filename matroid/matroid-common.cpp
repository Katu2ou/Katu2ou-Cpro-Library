/*
  <マトロイドの共通規約と補助関数> C++17，GCC / Clang
    要素番号は 0 始まり．size() は台集合の大きさ n，set(I) は独立な集合を
    長さ n の vector<bool> で指定する．circuit(e) は e ∉ I について呼ぶ．
    追加可能なら空，それ以外なら I+e の唯一の極小従属集合を e も含めて返す．
    ループ（単独で従属する要素）の場合は {e}．順序は問わない．
    matroid_rank(m,mask) は mask の部分集合の最大サイズを返す．
    matroid_independent(m,mask) は mask が独立かを返す．いずれも m をコピーする．
    set の時間を S，circuit の時間を C，ランクを r として O(n(C+1)+(r+1)S)．
    AnyMatroid は異なる型を同じ vector に入れるための値型．コピー時に内部状態も複製する．
    例  vector<AnyMatroid> list{graphic, partition};
*/
#ifndef KATU2OU_MATROID_COMMON
#define KATU2OU_MATROID_COMMON
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <memory>
#include <numeric>
#include <optional>
#include <queue>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using MatroidWeight = __int128;
namespace matroid_detail {
using Mask = std::vector<bool>;
using Ids = std::vector<int>;

// mask 内の極大独立集合を返し，m の状態もその集合にする．
template<class M>
Mask basis(M& m, const Mask& mask) {
    const int n = m.size();
    assert(int(mask.size()) == n);
    Mask b(n);
    m.set(b);
    for (int e=0; e<n; ++e) if (mask[e] && m.circuit(e).empty()) {
        b[e] = true;
        m.set(b);
    }
    return b;
}
inline Mask mask_of(int n, const Ids& elements) {
    Mask mask(n);
    for (int e : elements) {
        assert(0 <= e && e < n);
        mask[e] = true;
    }
    return mask;
}
inline int count(const Mask& a) { return int(std::count(a.begin(),a.end(),true)); }
}

template<class M>
int matroid_rank(M m, const std::vector<bool>& mask) {
    return matroid_detail::count(matroid_detail::basis(m,mask));
}
template<class M>
bool matroid_independent(M m, const std::vector<bool>& mask) {
    return matroid_detail::basis(m,mask) == mask;
}

class AnyMatroid {
    struct Base {
        virtual ~Base() = default;
        virtual std::unique_ptr<Base> clone() const = 0;
        virtual int size() const = 0;
        virtual void set(const std::vector<bool>&) = 0;
        virtual std::vector<int> circuit(int) = 0;
    };
    template<class M>
    struct Model : Base {
        M m;
        explicit Model(M x) : m(std::move(x)) {}
        std::unique_ptr<Base> clone() const override { return std::make_unique<Model>(m); }
        int size() const override { return m.size(); }
        void set(const std::vector<bool>& a) override { m.set(a); }
        std::vector<int> circuit(int e) override { return m.circuit(e); }
    };
    std::unique_ptr<Base> p;
public:
    template<class M, std::enable_if_t<!std::is_same_v<M,AnyMatroid>,int> = 0>
    AnyMatroid(M x) : p(std::make_unique<Model<M>>(std::move(x))) {}
    AnyMatroid(const AnyMatroid& x) : p(x.p->clone()) {}
    AnyMatroid(AnyMatroid&&) noexcept = default;
    AnyMatroid& operator=(AnyMatroid x) { p.swap(x.p); return *this; }
    int size() const { return p->size(); }
    void set(const std::vector<bool>& a) { p->set(a); }
    std::vector<int> circuit(int e) { return p->circuit(e); }
};
#endif
