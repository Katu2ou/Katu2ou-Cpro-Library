/*
<XOR Basis / XOR 基底>
    - 挿入した整数から好きな個数を選んで XOR したときに作れる値を管理する．
      空集合の XOR は 0．同じ値を複数の選び方で作れても 1 種類として扱う．
    - XorBasis<U> の U は 2〜64 ビットの符号なし整数型．既定は unsigned long long．
      以下，U のビット幅を B，基底の次元を d とすると，作れる値は 2^d 種類．

[できること]
        - XorBasis()
            次元 0 の基底を作る．最初から 0 だけは作れる．
            構築と空間の計算量は O(B)．

        - bool insert(U x)
            現在の基底で x を作れない場合は x を加えて次元を 1 増やし，true を返す．
            既に作れる場合は状態を変えず false を返す．特に insert(0) は常に false．
            計算量 O(B)．

        - bool contains(U x) const
            挿入した値の部分集合 XOR として x を作れるなら true．x 自体の挿入履歴は問わない．
            計算量 O(B)．

        - int rank() const
            独立な基底ベクトルの本数 d を返す．計算量 O(1)．

        - U min_xor(U x = 0) const
            作れる全ての y に対する x xor y の最小値を返す．引数を省略すると 0．
            計算量 O(B)．

        - U max_xor(U x = 0) const
            作れる全ての y に対する x xor y の最大値を返す．引数を省略すると作れる最大の y．
            両関数とも返すのは XOR した後の値．選んだ y はその返り値と x を XOR すると得られる．
            計算量 O(B)．

        - optional<U> kth_smallest(unsigned long long k) const
            作れる相異なる値を昇順に並べたときの 0 始まり k 番目を返す．
            k >= 2^d なら nullopt．d = 64 の場合も 2^64 を計算せず全順位を処理できる．
            計算量 O(B)．

        - void merge(const XorBasis& other)
            other の基底ベクトルも全て使用できるようにする．other は変更しない．
            両方の値を組み合わせた XOR も作れるようになる．計算量 O(B²)．

    [構造]
        - row[i] には最上位の 1 が i ビット目にある基底を置く．該当する行がなければ 0．
            各行の先頭の 1 と同じ位置を他の行では 0 に揃える．これにより，小さいピボットから順に
            k の下位ビットを割り当てて選んだ行の XOR が，昇順 k 番目の値になる．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            XorBasis<unsigned> b;
            b.insert(3);
            b.insert(5);                   // 作れる値は 0,3,5,6
            assert(!b.insert(6) && b.rank() == 2);
            assert(b.contains(6) && !b.contains(7));
            assert(b.min_xor(7) == 1 && b.max_xor(1) == 7);
            assert(b.kth_smallest(2) == 5 && !b.kth_smallest(4));
            XorBasis<unsigned> c;
            c.insert(1);
            b.merge(c);
            assert(b.rank() == 3 && b.kth_smallest(7) == 7);
        }

    [検証]  tests/abc-library/data.cpp
*/
#ifndef KATU2OU_DATA_STRUCTURE_XOR_BASIS_CPP
#define KATU2OU_DATA_STRUCTURE_XOR_BASIS_CPP

#include <algorithm>
#include <array>
#include <limits>
#include <optional>
#include <type_traits>

template<class U=unsigned long long>
class XorBasis {
    static constexpr int B=std::numeric_limits<U>::digits;
    static_assert(std::is_integral_v<U> && std::is_unsigned_v<U> && B>1 && B<=64);
    std::array<U,B> row{};
    int dim=0;
public:
    int rank() const { return dim; }
    U min_xor(U x=0) const {
        for (int i=B-1;i>=0;--i) x=std::min(x,U(x^row[i]));
        return x;
    }
    U max_xor(U x=0) const {
        for (int i=B-1;i>=0;--i) x=std::max(x,U(x^row[i]));
        return x;
    }
    bool contains(U x) const { return min_xor(x)==0; }
    bool insert(U x) {
        x=min_xor(x);
        if (!x) return false;
        int i=B-1;
        while (!((x>>i)&1)) --i;
        row[i]=x;
        for (int j=i+1;j<B;++j) if ((row[j]>>i)&1) row[j]^=x;
        ++dim;
        return true;
    }
    std::optional<U> kth_smallest(unsigned long long k) const {
        U x=0;
        for (U r:row) if (r) {
            if (k&1) x^=r;
            k>>=1;
        }
        if (k) return std::nullopt;
        return x;
    }
    void merge(const XorBasis& other) {
        for (U x:other.row) if (x) insert(x);
    }
};

#endif
