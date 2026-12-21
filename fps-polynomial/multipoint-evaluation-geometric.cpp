/*
<等比数列上の多点評価 / Chirp Z-transform>
    - 1 変数多項式 f を，初項 a，公比 r の等比数列 a, ar, ar², ... の各点で評価する．
      係数と評価点は同じ型 T を使う．n を係数数，m を求める値の個数とする．

[できること]
        - vector<T> multipoint_geometric(const vector<T>& f, int m, T a, T r)
            f[j] を x^j の係数とする昇冪順の列を渡す．m >= 0．
            長さ m の列 y を返す．y[i] = Σ_{j=0}^{n-1} f[j]*(a*r^i)^j （0 <= i < m）．
            既定の畳み込みには <atcoder/convolution> の atcoder::convolution を使う．
            例として T=atcoder::modint998244353 なら畳み込み結果の長さ 2n+m-2 を 2^23 以下にする．
            NTT 使用時の計算量 O((n+m) log(n+m+1)) 時間，O(n+m) 空間．

        - vector<T> multipoint_geometric(const vector<T>& f, int m, T a, T r, Convolve conv)
            第 5 引数で任意の畳み込み関数を指定する．他の引数と返り値は上と同じ．
            conv(x,y) は長さ n と n+m-1 の vector<T> を受け取り，通常の多項式積の係数列を返す関数．
            r が 0 以外なら 1/r が計算できる型を使う．畳み込み 1 回に加えて O(n+m) 時間・空間を使う．

    [境界条件]
        - m=0 なら空配列，f が空なら m 個の 0 を返す．
        - a=0 なら全て f(0)．r=0 なら先頭は f(a)，以降は f(0)．これらの場合は畳み込みを行わない．

    [構造]
        - ij = C(i+j,2) - C(i,2) - C(j,2) を使って r^(ij) を 3 つの積に分ける．
            f[j]*a^j*r^(-C(j,2)) を逆順に並べ，r^C(k,2) の列と畳み込む．
            積の n-1+i 番目に r^(-C(i,2)) を掛けると i 番目の評価値が得られる．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            using mint = atcoder::modint998244353;
            vector<mint> f{1,2};  // f(x)=1+2x
            auto y = multipoint_geometric<mint>(f,3,1,2);
            assert(y[0] == 3 && y[1] == 5 && y[2] == 9);
            auto z = multipoint_geometric<mint>(f,3,2,0);
            assert(z[0] == 5 && z[1] == 1 && z[2] == 1);
        }

    [検証]  tests/abc-library/algebra.cpp
*/
#ifndef KATU2OU_FPS_POLYNOMIAL_MULTIPOINT_EVALUATION_GEOMETRIC_CPP
#define KATU2OU_FPS_POLYNOMIAL_MULTIPOINT_EVALUATION_GEOMETRIC_CPP

#include <atcoder/convolution>
#include <cassert>
#include <utility>
#include <vector>

template<class T,class Convolve>
std::vector<T> multipoint_geometric(const std::vector<T>& f,int m,T a,T r,Convolve conv) {
    assert(m>=0);
    int n=int(f.size());
    std::vector<T> ans(m);
    if (!n || !m) return ans;
    if (r==T(0) || a==T(0)) {
        for (int i=n-1;i>=0;--i) ans[0]=ans[0]*a+f[i];
        for (int i=1;i<m;++i) ans[i]=f[0];
        return ans;
    }
    std::vector<T> rev(n),chirp(n+m-1);
    T inv=T(1)/r,step=1,p=1;
    for (auto& x:chirp) { x=p; p*=step; step*=r; }
    step=a;
    p=1;
    for (int j=0;j<n;++j) {
        rev[n-1-j]=f[j]*p;
        p*=step;
        step*=inv;
    }
    auto c=conv(std::move(rev),std::move(chirp));
    step=p=T(1);
    for (int i=0;i<m;++i) {
        ans[i]=c[n-1+i]*p;
        p*=step;
        step*=inv;
    }
    return ans;
}
template<class T>
std::vector<T> multipoint_geometric(const std::vector<T>& f,int m,T a,T r) {
    return multipoint_geometric(f,m,a,r,[](auto x,auto y) {
        return atcoder::convolution(std::move(x),std::move(y));
    });
}

#endif
