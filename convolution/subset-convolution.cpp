/*
<Subset Convolution / 部分集合畳み込み>
    - 集合 S を互いに素な 2 集合 A,B に分割し，a[A]*b[B] の和を全ての S について求める．
      空集合も分割に使える．A と B は順序を区別する．

[できること]
        - vector<T> subset_convolution(const vector<T>& a, const vector<T>& b)
            a,b は同じ長さ 2^n の配列．長さ 0 は不可．n=0 のときは長さ 1 の配列を渡す．
            集合 S は 0,...,n-1 のうち S に含まれる要素のビットだけを立てた整数で表す．
            例として n=3 で {0,2} の係数は a[5]，空集合の係数は a[0] に置く．
            T は T{} が加法の零元で，加算・減算・乗算のできる環の要素型．入力は変更しない．

            返り値 c は長さ 2^n で，c[S] = Σ_{A⊆S} a[A] * b[S xor A]．
            A⊆S のとき S xor A は S から A を取り除いた集合．共通要素を持つ組の積は含まれない．
            計算量は T の演算を O(1) として時間 O((n+1)² 2^n)，追加空間 O((n+1) 2^n)．

    [構造]
        - 集合の大きさごとに分けて部分集合ゼータ変換を行う．
            集合 S の表の j 列目には，要素数 j の部分集合 A⊆S に対する a[A] の総和を持つ．
        - 同じ S に対応する 2 つの表を多項式として掛け，部分集合 Möbius 反転を行う．
            和集合が S の項のうち次数 |S| を取ると，重複のない組だけが残る．
        - 主な作業領域は T を (n+1)*2^n 個ずつ持つ表 2 枚．n=20，sizeof(T)=4 なら表だけで 168 MiB．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            // 添字の順は 空集合, {0}, {1}, {0,1}．
            vector<long long> a{1,2,3,4}, b{5,6,7,8};
            auto c = subset_convolution(a,b);
            assert(c[0] == 1*5);
            assert(c[3] == 1*8 + 2*7 + 3*6 + 4*5);
        }

    [検証]  tests/abc-library/algebra.cpp
*/
#ifndef KATU2OU_CONVOLUTION_SUBSET_CONVOLUTION_CPP
#define KATU2OU_CONVOLUTION_SUBSET_CONVOLUTION_CPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

template<class T>
std::vector<T> subset_convolution(const std::vector<T>& a,const std::vector<T>& b) {
    const std::size_t m=a.size();
    assert(m && !(m&(m-1)) && b.size()==m);
    const int n=__builtin_ctzll(m), stride=n+1;
    auto zeta=[&](const std::vector<T>& f) {
        std::vector<T> table(m*stride);
        for (std::size_t s=0;s<m;++s) table[s*stride+__builtin_popcountll(s)]=f[s];
        for (std::size_t bit=1;bit<m;bit*=2)
            for (std::size_t s=0;s<m;++s) if (s&bit) {
                T* dst=table.data()+s*stride;
                const T* src=table.data()+(s^bit)*stride;
                for (int i=0;i<__builtin_popcountll(s);++i) dst[i]+=src[i];
            }
        return table;
    };
    auto x=zeta(a),y=zeta(b);
    for (std::size_t s=0;s<m;++s) {
        T* p=x.data()+s*stride;
        const T* q=y.data()+s*stride;
        int r=__builtin_popcountll(s);
        // 上位集合で参照されるのは r 次以上だけ．降順に上書きする．
        for (int k=std::min(n,2*r);k>=r;--k) {
            T v{};
            for (int j=k-r;j<=r;++j) v+=p[j]*q[k-j];
            p[k]=v;
        }
    }
    for (std::size_t bit=1;bit<m;bit*=2)
        for (std::size_t s=0;s<m;++s) if (s&bit) {
            T* dst=x.data()+s*stride;
            const T* src=x.data()+(s^bit)*stride;
            for (int i=__builtin_popcountll(s);i<=n;++i) dst[i]-=src[i];
        }
    std::vector<T> ans(m);
    for (std::size_t s=0;s<m;++s) ans[s]=x[s*stride+__builtin_popcountll(s)];
    return ans;
}

#endif
