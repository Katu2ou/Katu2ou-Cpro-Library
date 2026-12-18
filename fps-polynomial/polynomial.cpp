/*
  <多項式の四則演算と余り | Polynomial<T>>
    係数を低次から順に保持し，積を二重ループ，商と余りを筆算で求める．
    項数が小さい場合や，係数型 T に合わせて素朴な演算を使いたい場合に便利．

    [使い方]
      Polynomial<T> f(v); は vector<T> v の i 番目を x^i の係数とする．
      Polynomial<T> f(n,c); は先頭 n 項を c で埋める．どちらの初期化でも末尾の 0 を除く．
      f.coeffs は係数列．const の f[i] は範囲外なら 0，非 const の f[i] は必要なら配列を伸ばして参照を返す．
      f.trim() で高次側の 0 を除く．手動更新後は次数を調べたり除算したりする前に呼ぶ．
      f.size() は現在の項数，f.degree() は項数から 1 を引いた値．零多項式は空配列で次数を 0 とする．
      f + g，f - g，f * g は和・差・積．f.divmod(g) は f = q*g + r を満たす pair{q,r} を返す．
      f / g は商 q，f % g は余り r．f.print() は式を標準出力に書く．

    [使用例]
      using P = Polynomial<long long>;
      P f(vector<long long>{-1, 0, 1}), g(vector<long long>{-1, 1});
      auto [q, r] = f.divmod(g);  // (x²-1)/(x-1) の商は 1+x，余りは 0

    [計算量・制約]
      項数を n，m として，加減算は O(n+m)，積は O(nm+n+m)，除算は O(n+m*max(0,n-m+1))．
      除数 g は非零で，各段階で最高次の項を正確に消せることが必要．通常は素数 mod の modint を使う．
      整数の切り捨てや浮動小数点の誤差で最高次の項が残ると divmod のループが終了しない．

    [参照]
      ChatGPT 作
*/

template<typename T>
class Polynomial {
public:
    vector<T> coeffs;

    Polynomial() {}

    Polynomial(size_t n, const T& init_val = T(0)) : coeffs(n, init_val) {
        trim();
    }
    
    Polynomial(const vector<T>& vec) : coeffs(vec) {
        trim();
    }

    T operator[](size_t idx) const {
        return idx < coeffs.size() ? coeffs[idx] : T(0);
    }
    
    T& operator[](size_t idx) {
        if (idx >= coeffs.size())
            coeffs.resize(idx + 1, T(0));
        return coeffs[idx];
    }

    size_t size() const {
        return coeffs.size();
    }
    
    int degree() const {
        return coeffs.empty() ? 0 : coeffs.size() - 1;
    }

    void trim() {
        while (!coeffs.empty() && coeffs.back() == T(0))
            coeffs.pop_back();
    }

    Polynomial operator+(const Polynomial& other) const {
        Polynomial res;
        size_t n = max(coeffs.size(), other.coeffs.size());
        res.coeffs.resize(n, T(0));
        for (size_t i = 0; i < n; ++i)
            res.coeffs[i] = (*this)[i] + other[i];
        res.trim();
        return res;
    }

    Polynomial operator-(const Polynomial& other) const {
        Polynomial res;
        size_t n = max(coeffs.size(), other.coeffs.size());
        res.coeffs.resize(n, T(0));
        for (size_t i = 0; i < n; ++i)
            res.coeffs[i] = (*this)[i] - other[i];
        res.trim();
        return res;
    }
    
    Polynomial operator*(const Polynomial& other) const {
        Polynomial res;
        res.coeffs.resize(coeffs.size() + other.coeffs.size(), T(0));
        for (size_t i = 0; i < coeffs.size(); ++i) {
            for (size_t j = 0; j < other.coeffs.size(); ++j) {
                res.coeffs[i+j] += coeffs[i] * other.coeffs[j];
            }
        }
        res.trim();
        return res;
    }

    pair<Polynomial, Polynomial> divmod(const Polynomial& divisor) const {
        assert(!divisor.coeffs.empty()); 
        Polynomial a(*this);
        Polynomial quotient;
        quotient.coeffs.resize(max(0, a.degree() - divisor.degree() + 1), T(0));
        
        while (a.degree() >= divisor.degree() && !a.coeffs.empty()) {
            int diff = a.degree() - divisor.degree();
            T factor = a.coeffs.back() / divisor.coeffs.back();
            quotient.coeffs[diff] = factor; 
            for (size_t i = 0; i < divisor.coeffs.size(); ++i) {
                a.coeffs[i + diff] -= divisor.coeffs[i] * factor;
            }
            a.trim();
        }
        quotient.trim();
        return {quotient, a};  // first: 商, second: 余り
    }
    
    Polynomial operator/(const Polynomial& divisor) const {
        return divmod(divisor).first;
    }
    
    Polynomial operator%(const Polynomial& divisor) const {
        return divmod(divisor).second;
    }
    
    void print() const {
        if (coeffs.empty()) {
            cout << "0" << endl;
            return;
        }
        for (int i = 0; i < coeffs.size(); ++i) {
            if (coeffs[i] == T(0)) continue;
            if (i > 0) cout << " + ";
            cout << "(" << coeffs[i] << ")*x^" << i;
        }
        cout << "\n";
    }
};
