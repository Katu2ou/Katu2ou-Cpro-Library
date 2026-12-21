/*
<モノイド版 floor_sum / 格子経路に沿った積>
    - i=0,...,n-1 に対し y_i=floor((a*i+b)/m) とする．高さ 0 から出発し，順に
      「高さ y_i まで上に進む」「右に 1 歩進む」を繰り返す．この全移動を順序通りに合成する．
    - 通常の floor_sum に加え，行列積や文字列連結のように順序が重要な演算も扱える．

[できること]
        - S floor_sum_monoid(uint64_t n, uint64_t m, uint64_t a, uint64_t b,
                               S right, S up, Op op, S e)
            n は右移動の回数，m は分母，a は傾きの分子，b は切片の分子．m>0 で全て非負．
            right は右に 1 歩，up は上に 1 歩進むときの値．e は単位元の値そのものを渡す．
            op(x,y) は移動列 x の直後に移動列 y をつないだ結果を返す二項演算．
            結合則と op(e,x)=op(x,e)=x が必要．交換則は不要．

            戻り値は y_{-1}=0 として，up^(y_i-y_{i-1}) と right の積を i の昇順に結合した値．
            n=0 なら e．最後の右移動より後の上移動は含めない．
            L=max(n,m,a,b,2) として，演算回数 O(log² L) 以下，追加空間は S の要素 O(log L) 個．
            内部の座標計算には unsigned __int128 を使う．op の計算結果が S に収まるようにする．

    [構造]
        - 傾き・切片の整数部分に対応する上移動を，二分累乗でまとめて合成する．
            残りの経路は各上移動より前の右移動回数を数え，軸を交換して互除法で再帰する．
        - 例えば n=4,m=3,a=2,b=1 なら高さは 0,1,1,2 で，移動列は RURRUR になる．
            下の例では区間の右移動数 r，上移動数 u，各右移動時の高さの和 sum を持つ．
            2 区間を連結すると後半の全ての高さに前半の u が加わるため，和に x.u*y.r を足す．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            struct S { long long r,u,sum; };
            auto op = [](S x,S y) {
                return S{x.r+y.r, x.u+y.u, x.sum+y.sum+x.u*y.r};
            };
            S right{1,0,0}, up{0,1,0}, e{0,0,0};
            S z = floor_sum_monoid(4,3,2,1,right,up,op,e);
            assert(z.r == 4 && z.u == 2);
            assert(z.sum == 4);  // 0+1+1+2
        }

    [検証]  tests/abc-library/math.cpp
*/
#ifndef KATU2OU_MATH_FLOOR_SUM_MONOID_CPP
#define KATU2OU_MATH_FLOOR_SUM_MONOID_CPP

#include <cassert>
#include <cstdint>

template<class S,class Op>
S floor_sum_monoid(std::uint64_t n,std::uint64_t m,std::uint64_t a,std::uint64_t b,
                   S right,S up,Op op,S e) {
    using U=std::uint64_t;
    using Wide=unsigned __int128;
    assert(m>0);
    auto power=[&](S x,U k) {
        S ans=e;
        while (k) {
            if (k&1) ans=op(ans,x);
            k>>=1;
            if (k) x=op(x,x);
        }
        return ans;
    };
    // steps 回の右移動．各移動の直前に floor((slope*i+offset)/mod) まで上がる (i=1..steps)．
    auto walk=[&](auto&& self,U steps,U mod,U slope,U offset,S r,S u)->S {
        S first=power(u,offset/mod);
        if (!steps) return first;
        offset%=mod;
        r=op(power(u,slope/mod),r);
        slope%=mod;
        Wide end=Wide(slope)*steps+offset;
        U h=U(end/mod);
        if (!h) return op(first,power(r,steps));
        // j 番目の上移動の前に終わった右移動は floor((mod*j-offset-1)/slope) 回．
        U before=U((Wide(mod)*h-offset-1)/slope);
        U start=mod-offset-1;
        S prefix=op(power(r,start/slope),u);
        S middle=self(self,h-1,slope,mod,start%slope,u,r);
        return op(op(first,prefix),op(middle,power(r,steps-before)));
    };
    if (!n) return e;
    return op(op(power(up,b/m),right),walk(walk,n-1,m,a,b%m,right,up));
}

#endif
