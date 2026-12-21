/*
<Set Power Series / 集合形式的冪級数>
    - 各変数が x_i²=0 を満たす多変数多項式を，集合を添字にした配列で扱う．
      例えば x_0*x_1 の係数は添字 3 に置く．積では同じ要素を二度選んだ項が 0 になる．
    - Series は SetPowerSeries<T> の別名．T は modint などの可換体を想定する．
      ../convolution/subset-convolution.cpp を読み込む．以下 N=2^n，C=(n+1)² N と置く．

[できること]
        - SetPowerSeries(vector<T> a)
            長さ N の配列 a を係数として受け取る．長さは 1 以上の 2 冪．
            添字 S のビット i が 1 なら単項式に x_i が含まれる．定数項は a[0]．
            保存領域 O(N)．配列をコピーして渡すと O(N)，移動して渡すと O(1) 時間．

        - int variables() const
            変数の個数 n を返す．係数配列の長さは coef.size() で得る．計算量 O(1)．

        - T& operator[](size_t s)，const T& operator[](size_t s) const
            0 <= s < N の係数への参照を返す．非 const なら a[s]=v と書き換えられる．計算量 O(1)．

        - Series operator+(const Series& b) const，Series operator-(const Series& b) const
            同じ変数数の b を係数ごとに加算・減算した新しい級数を返す．計算量 O(N)．

        - Series operator*(const Series& b) const
            同じ変数数の b との積を返す．(a*b)[S] = Σ_{U⊆S} a[U] b[S xor U]．
            部分集合畳み込みを 1 回行う．計算量 O(C)．

        - Series inv() const，Series operator/(const Series& b) const
            a.inv() は a との積が {1,0,...,0} になる逆元を返す．a[0] が可逆であること．
            a/b は a*b.inv() を返す．b は同じ変数数で b[0] が可逆であること．それぞれ O(C)．

        - Series exp() const
            定数項 0 の a に対して exp(a) を返す．定数項は 1．
            各集合 S を空でないブロックに分割したときの，ブロックごとの係数の積の総和になる．
            計算量 O(C)．

        - Series log() const
            定数項 1 の a に対して log(a) を返す．定数項は 0．exp の逆操作として使える．計算量 O(C)．

        - Series pow(unsigned long long k) const
            非負整数 k に対する k 乗を返す．k=0 なら零級数を含めて乗法単位元を返す．
            定数項が 0 で k>n なら全係数が 0 になる．計算量 O(C+log(k+1))．

        - Series compose(const vector<T>& f) const
            通常の 1 変数多項式 f の係数を定数項から昇冪順に与え，f[0]+f[1]*a+f[2]*a²+... を返す．
            空配列なら零級数．計算量 O(C+(n+1)*f.size())．

        - Series apply(const vector<T>& d) const
            長さ n+1 の d に d[j]=f の j 階導関数を a[0] で評価した値を入れ，f(a) を返す．
            d[0]=f(a[0])．j! で割る前の導関数値を渡す．計算量 O(C)．

    [構造]
        - vector<T> coef に全係数を格納する．長さは構築時のまま保つ．
        - 変数 x を 1 つ加えると f(A+xB) = f(A) + x B f'(A) となる．
            各階の導関数に対してこの式を適用し，部分集合畳み込みで次の変数を追加する．
            積・逆元・合成などの作業空間は O((n+1)N)．

    [使用例]  C++17，using namespace std; を想定
        #include <atcoder/modint>

        int main() {
            using mint = atcoder::modint998244353;
            SetPowerSeries<mint> a({0,2,3,0});  // 2*x_0+3*x_1
            auto b = a.exp();
            assert(b[0] == 1 && b[3] == 6);
            assert(b.log().coef == a.coef);
            assert(a.pow(2)[3] == 12);
            assert(a.compose({1,0,1})[3] == 12);  // 1+a²
            assert(a.apply({1,0,2}).coef == a.compose({1,0,1}).coef);
        }

    [検証]  tests/abc-library/algebra.cpp
*/
#ifndef KATU2OU_FPS_POLYNOMIAL_SET_POWER_SERIES_CPP
#define KATU2OU_FPS_POLYNOMIAL_SET_POWER_SERIES_CPP

#include "../convolution/subset-convolution.cpp"
#include <utility>

template<class T>
struct SetPowerSeries {
    using Series=SetPowerSeries;
    std::vector<T> coef;
    explicit SetPowerSeries(std::vector<T> a) : coef(std::move(a)) {
        assert(!coef.empty() && !(coef.size()&(coef.size()-1)));
    }
    int variables() const { return __builtin_ctzll(coef.size()); }
    T& operator[](std::size_t i) { return coef[i]; }
    const T& operator[](std::size_t i) const { return coef[i]; }
    Series operator+(const Series& b) const {
        assert(coef.size()==b.coef.size());
        auto a=coef;
        for (std::size_t i=0;i<a.size();++i) a[i]+=b[i];
        return Series(std::move(a));
    }
    Series operator-(const Series& b) const {
        assert(coef.size()==b.coef.size());
        auto a=coef;
        for (std::size_t i=0;i<a.size();++i) a[i]-=b[i];
        return Series(std::move(a));
    }
    Series operator*(const Series& b) const { return Series(subset_convolution(coef,b.coef)); }
    Series operator/(const Series& b) const { return *this*b.inv(); }

    Series apply(const std::vector<T>& d) const {
        int n=variables();
        assert(int(d.size())==n+1);
        std::vector<std::vector<T>> jet;
        for (const T& x:d) jet.push_back({x});
        for (int i=0;i<n;++i) {
            std::size_t m=std::size_t(1)<<i;
            std::vector<T> b(coef.begin()+m,coef.begin()+2*m);
            for (int j=0;j<n-i;++j) {
                auto high=subset_convolution(jet[j+1],b);
                jet[j].insert(jet[j].end(),high.begin(),high.end());
            }
            jet.pop_back();
        }
        return Series(std::move(jet[0]));
    }
    Series compose(const std::vector<T>& f) const {
        int n=variables();
        std::vector<T> d(n+1);
        for (auto it=f.rbegin();it!=f.rend();++it) {
            for (int j=n;j>0;--j) d[j]=d[j]*coef[0]+T(j)*d[j-1];
            d[0]=d[0]*coef[0]+*it;
        }
        return apply(d);
    }
    Series exp() const {
        assert(coef[0]==T(0));
        return apply(std::vector<T>(variables()+1,T(1)));
    }
    Series log() const {
        assert(coef[0]==T(1));
        std::vector<T> d(variables()+1);
        if (variables()) d[1]=1;
        for (int i=2;i<=variables();++i) d[i]=T(1-i)*d[i-1];
        return apply(d);
    }
    Series inv() const {
        assert(coef[0]!=T(0));
        std::vector<T> d(variables()+1);
        d[0]=T(1)/coef[0];
        for (int i=1;i<=variables();++i) d[i]=T(-i)*d[i-1]*d[0];
        return apply(d);
    }
    Series pow(unsigned long long k) const {
        std::vector<T> d(variables()+1);
        if (coef[0]==T(0)) {
            if (k<d.size()) {
                d[k]=1;
                for (int j=1;j<=int(k);++j) d[k]*=T(j);
            }
        } else {
            T a=coef[0],inverse=T(1)/a;
            d[0]=1;
            for (auto x=k;x;x>>=1,a*=a) if (x&1) d[0]*=a;
            for (std::size_t j=1;j<d.size() && j<=k;++j)
                d[j]=d[j-1]*T(k-j+1)*inverse;
        }
        return apply(d);
    }
};

#endif
