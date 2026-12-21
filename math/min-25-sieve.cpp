/*
<Min_25 篩 / 乗法的関数の累積和>
    - 大きな n に対して，乗法的関数 f の f(1)+...+f(n) を求める．
      f(1)=1 で，互いに素な a,b に対して f(ab)=f(a)f(b) が成立すること．
    - 入力は「素数上の累積和」と「素数冪での値」の 2 種類．
      prime_sums で前者を作り，sum に後者を計算する関数と一緒に渡す．
      I は long long．T は和と積を計算する型で，整数型や modint を使える．

[できること]
        - Min25Sieve(I limit)
            上限 n=limit >= 0 を指定して商の配列 xs と √n 以下の素数表を構築する．
            2√n が int に収まる範囲で使う．n=0 なら xs は空．
            エラトステネスの篩を使い，時間 O(√n log log(n+3)+1)，空間 O(√n+1)．

        - int index(I x) const
            xs に含まれる正整数 x の添字を返す．xs[index(x)] == x が成り立つ．
            x は必ず xs の要素であること．任意の整数の位置を探す関数ではない．計算量 O(1)．

        - vector<T> prime_sums<T>(Prefix prefix) const
            全ての正整数 a,b で g(ab)=g(a)g(b)，g(1)=1 となる完全乗法的関数 g に対して使う．
            引数 prefix(x) は 1 <= i <= x の全整数について g(i) を足した値を返す関数．
            戻り値の j 番目は，素数 p <= xs[j] について g(p) を足した値．
            例えば g(i)=1 なら prefix(x)=x で素数個数，g(i)=i なら prefix(x)=x(x+1)/2 で素数和を得る．
            prefix が O(1) のとき O(n^(3/4)+1) 時間以内，O(√n+1) 空間．

        - T sum(const vector<T>& prime, F f) const
            prime[j] に素数 p <= xs[j] についての f(p) の総和を入れる．長さと順序を xs に合わせる．
            第 2 引数は f(p,e) の形で，素数 p と正の指数 e を受け取り f(p^e) を返す関数．
            求めたい f は乗法的であればよい．prime は複数の prime_sums の結果を線形結合して作ってもよい．
            戻り値は 1 <= i <= n に対する f(i) の総和．n=0 なら 0，n=1 なら 1．
            f(p,e) の計算が O(1) なら O(n^(3/4)+1) 時間以内，O(√n+1) 空間．

    [構造]
        - vector<I> xs
            1 <= i <= n に対する floor(n/i) の相異なる値を降順に保持する．
            例えば n=10 なら {10,5,3,2,1}．配列は構築後に変更しないこと．
        - prime_sums は小さい素数から順に合成数の寄与を除く．
            sum は逆に大きい素数から処理し，最小素因子 p とその指数 e ごとに合成数の寄与を加える．
        - prefix 内の積も含めて，計算途中でオーバーフローしない型を選ぶ．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            // f(i) を i の正の約数の個数とする．f(p)=2，f(p^e)=e+1．
            Min25Sieve s(10);
            auto prime = s.prime_sums<long long>([](long long x) { return x; });
            assert(prime[s.index(10)] == 4);  // 2,3,5,7
            for (auto& x : prime) x *= 2;
            auto ans = s.sum(prime,[](long long,int e) { return e+1; });
            assert(ans == 27);  // 1+2+2+3+2+4+2+4+3+4
        }

    [検証]  tests/abc-library/math.cpp
*/
#ifndef KATU2OU_MATH_MIN_25_SIEVE_CPP
#define KATU2OU_MATH_MIN_25_SIEVE_CPP

#include <cassert>
#include <cmath>
#include <vector>

class Min25Sieve {
    using I=long long;
    I n;
    int root;
    std::vector<int> primes;
public:
    std::vector<I> xs;
    explicit Min25Sieve(I limit) : n(limit),root(0) {
        assert(n>=0);
        root=int(std::sqrt((long double)n));
        while (I(root)*root>n) --root;
        while (I(root+1)*(root+1)<=n) ++root;
        for (I l=1;l<=n;) {
            xs.push_back(n/l);
            l=n/xs.back()+1;
        }
        std::vector<bool> composite(root+1);
        for (int p=2;p<=root;++p) if (!composite[p]) {
            primes.push_back(p);
            for (I x=I(p)*p;x<=root;x+=p) composite[x]=true;
        }
    }
    int index(I x) const {
        assert(x>0 && x<=n);
        int i=x<=root ? int(xs.size()-x) : int(n/x-1);
        assert(xs[i]==x);
        return i;
    }
    template<class T,class Prefix>
    std::vector<T> prime_sums(Prefix prefix) const {
        std::vector<T> a;
        a.reserve(xs.size());
        for (I x:xs) a.push_back(T(prefix(x))-T(1));
        for (I p:primes) {
            T base=a[index(p-1)],gp=a[index(p)]-base;
            for (int i=0;i<int(xs.size()) && xs[i]>=p*p;++i)
                a[i]-=gp*(a[index(xs[i]/p)]-base);
        }
        return a;
    }
    template<class T,class F>
    T sum(const std::vector<T>& prime,F f) const {
        assert(prime.size()==xs.size());
        if (!n) return T{};
        auto a=prime;
        for (auto it=primes.rbegin();it!=primes.rend();++it) {
            I p=*it;
            const T& small=prime[index(p)];
            std::vector<T> fp;
            for (I q=n;q>=p;q/=p) fp.push_back(T(f(p,int(fp.size())+1)));
            for (int i=0;i<int(xs.size()) && xs[i]>=p*p;++i) {
                I y=xs[i]/p;
                for (int e=0;y>=p;++e,y/=p)
                    a[i]+=fp[e]*(a[index(y)]-small)+fp[e+1];
            }
        }
        return a[0]+T(1);
    }
};

#endif
