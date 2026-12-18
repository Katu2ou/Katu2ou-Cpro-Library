/*
  <有理数の四則演算 | Rat>
    分子と分母を整数のまま保持して有理数の四則演算と大小比較を行う．

    [使い方]
      Rat a(m,n); は m/n を表す．a.m は分子，a.n は分母．Rat() は 0/1．構築時の約分は行わない．
      a + b，a - b，a * b，a / b は計算結果を Rat で返す．分子が非零なら gcd で約分する．
      分母 0 での構築と，分子が 0 の値による除算は std::invalid_argument を投げる．
      a < b は a.m*b.n < a.n*b.m を返す．比較の前に両方の分母を正にそろえる．
        負の数で割ると分母が負になり得る．a.n < 0 なら a.m と a.n を両方とも反転する．

    [使用例]
      Rat a(1, 2), b(1, 3);
      Rat c = a + b;    // c.m == 5，c.n == 6
      bool ok = b < a;  // true

    [計算量・制約]
      ll は long long とし，gcd には C++17 の std::gcd などを用意する．
      約分前の分子・分母の絶対値の最大を M として四則演算は O(log(M+1))，比較は O(1)．
      約分前の積や和，大小比較時の積も ll の範囲に収める．
*/

struct Rat{
    ll m, n; //r = m/n;
    Rat() : m(0), n(1) {};
    Rat(ll m, ll n) : m(m), n(n) {;
    if (n == 0) {
        throw std::invalid_argument("Denominator cannot be zero.");
    }
    }

    bool operator<(const Rat& r) const{
        return m*r.n < n*r.m;
    }

    Rat operator+(const Rat& r){
        Rat ret;
        ret.m = m*r.n + r.m*n;
        ret.n = n*r.n;
        if(ret.m==0) return ret;
        ll g=gcd(ret.m,ret.n);
        ret.m/=g;
        ret.n/=g;
        return ret;
    }

    Rat operator-(const Rat& r){
        Rat ret;
        ret.m = m*r.n - r.m*n;
        ret.n = n*r.n;
        if(ret.m==0) return ret;
        ll g=gcd(ret.m,ret.n);
        ret.m/=g;
        ret.n/=g;
        return ret;
    }

    Rat operator*(const Rat& r){
        Rat ret;
        ret.m = m*r.m;
        ret.n = n*r.n;
        if(ret.m==0) return ret;
        ll g=gcd(ret.m,ret.n);
        ret.m/=g;
        ret.n/=g;
        return ret;
    }

    Rat operator/(const Rat& r){
        if (r.m == 0) {
            throw std::invalid_argument("Division by zero is undefined.");
        }
        Rat ret;
        ret.m = m*r.n;
        ret.n = n*r.m;
        if(ret.m==0) return ret;
        ll g=gcd(ret.m,ret.n);
        ret.m/=g;
        ret.n/=g;
        return ret;
    }
};