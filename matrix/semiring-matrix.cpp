/*
<Semiring Matrix / 汎用半環行列>
    - 足し算と掛け算を自分で定義して，行列積・列ベクトルへの作用・行列累乗を計算する．
      例えば加法を min，乗法を + とすれば，ちょうど k 辺を使う最短路を行列の k 乗で求められる．
    - SemiringMatrix<S,add,mul,zero,one> として使う．以下ではこの型を Mat と記す．
      S は行列の 1 要素の型．行・列の添字は 0 始まり．各演算と値のコピーは O(1) と仮定する．

[できること]
        - SemiringMatrix(int rows, int cols)，SemiringMatrix(int n)
            非負の行数・列数を渡し，全要素が zero() の行列を作る．引数 1 個なら n×n の正方行列．
            高さ h，幅 w として時間・空間 O((h+1)(w+1))．

        - int rows() const，int cols() const
            行数と列数をそれぞれ返す．計算量 O(1)．

        - vector<S>& operator[](int i)，const vector<S>& operator[](int i) const
            0 <= i < rows() として第 i 行への参照を返す．a[i][j] で 1 要素を読み書きできる．
            行の長さは変更しないこと．計算量 O(1)．

        - static Mat identity(int n)
            対角成分が one()，他の成分が zero() の n×n 単位行列を返す．計算量 O(n²+1)．

        - Mat operator+(const Mat& b) const
            同じ形の b に対して各成分を add で結合した行列を返す．計算量 O(h(w+1)+1)．

        - Mat operator*(const Mat& b) const
            左が h×w，右が w×d のとき h×d の積を返す．
            (i,j) 成分は mul(a[i][k],b[k][j]) を k=0,...,w-1 について add で集約した値．
            正の各次元で計算量 O(hwd)．

        - vector<S> operator*(const vector<S>& x) const
            長さ w の x を列ベクトルとみなし，a*x を長さ h で返す．計算量 O(h(w+1)+1)．

        - Mat pow(unsigned long long k) const
            n×n の正方行列でのみ利用できる．非負整数 k に対する k 乗を返す．0 乗は単位行列．
            二分累乗を使う．計算量 O((n³+1) log(k+2)) 時間，O(n²+1) 空間．

    [構造]  呼び出し側で定義する演算
        - S add(S x,S y)，S zero()
            結合則・交換則を満たす加法とその単位元．min-plus の場合は min と +∞．
        - S mul(S x,S y)，S one()
            結合則を満たす乗法とその単位元．min-plus の場合は + と 0．
            乗法は加法に対して分配的で，zero() を左右どちらから掛けても zero() になること．
            ∞ を数値で代用するときは有限値との衝突・加算時のオーバーフローに注意する．

    [使用例]  C++17，using namespace std; を想定
        int zero() { return 1000000000; }
        int one() { return 0; }
        int add(int x,int y) { return min(x,y); }
        int mul(int x,int y) { return x == zero() || y == zero() ? zero() : x+y; }

        int main() {
            using Mat = SemiringMatrix<int,add,mul,zero,one>;
            Mat a(3);
            a[0][1] = 4;
            a[1][2] = 7;
            a[0][2] = 2;
            auto b = a.pow(2);
            assert(b[0][2] == 11);  // ちょうど 2 辺なので 0 → 1 → 2
            assert(b[2][0] == zero());
        }

    [検証]  tests/abc-library/algebra.cpp
*/
#ifndef KATU2OU_MATRIX_SEMIRING_MATRIX_CPP
#define KATU2OU_MATRIX_SEMIRING_MATRIX_CPP

#include <cassert>
#include <vector>

template<class S,auto add,auto mul,auto zero,auto one>
class SemiringMatrix {
    int h,w;
    std::vector<std::vector<S>> a;
public:
    SemiringMatrix(int rows,int cols) : h(rows),w(cols),a(h,std::vector<S>(w,zero())) {}
    explicit SemiringMatrix(int n) : SemiringMatrix(n,n) {}
    int rows() const { return h; }
    int cols() const { return w; }
    auto& operator[](int i) { return a[i]; }
    const auto& operator[](int i) const { return a[i]; }
    static SemiringMatrix identity(int n) {
        SemiringMatrix b(n);
        for (int i=0;i<n;++i) b[i][i]=one();
        return b;
    }
    SemiringMatrix operator+(const SemiringMatrix& b) const {
        assert(h==b.h && w==b.w);
        SemiringMatrix c(h,w);
        for (int i=0;i<h;++i) for (int j=0;j<w;++j) c[i][j]=add(a[i][j],b[i][j]);
        return c;
    }
    SemiringMatrix operator*(const SemiringMatrix& b) const {
        assert(w==b.h);
        SemiringMatrix c(h,b.w);
        for (int i=0;i<h;++i) for (int k=0;k<w;++k)
            for (int j=0;j<b.w;++j) c[i][j]=add(c[i][j],mul(a[i][k],b[k][j]));
        return c;
    }
    std::vector<S> operator*(const std::vector<S>& x) const {
        assert(int(x.size())==w);
        std::vector<S> y(h,zero());
        for (int i=0;i<h;++i) for (int j=0;j<w;++j) y[i]=add(y[i],mul(a[i][j],x[j]));
        return y;
    }
    SemiringMatrix pow(unsigned long long k) const {
        assert(h==w);
        auto b=*this,ans=identity(h);
        while (k) {
            if (k&1) ans=ans*b;
            k>>=1;
            if (k) b=b*b;
        }
        return ans;
    }
};

#endif
