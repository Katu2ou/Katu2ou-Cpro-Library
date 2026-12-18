/*
  <エラトステネスの篩 | 素因数分解・約数列挙・倍数変換>
    上限 N までの最小素因数を前計算し，複数の整数の素因数分解や約数列挙に使う．
    素数の表を使って，倍数全体の和とその逆変換も計算できる．

    [使い方]
      Eratosthenes er(N);  N >= 1．1 <= x <= N の範囲で er.isprime[x] は x が素数なら true．0 番目は使わない．
      er.minfactor[x] は x の最小素因数．素数 p なら p，x=1 のときは 1．
      er.factorize(x) は (素数,指数) の組を素数の昇順に並べた vector<pair<int,int>>．1 なら空．
      er.divisors(x) は正の約数を列挙した vector<int>．昇順が必要なら自分でソートする．
      fast_zeta(f,er.isprime) は長さ N+1 の vector<T> を直接更新する．f[0] は使わない．
        更新後の F[i] は i の倍数 j に対する f[j] の総和．fast_mobius(F,er.isprime) が逆変換．
        特に f[1] = Σ μ(i) F[i] となる（メビウスの反転公式，ARC185 E などの約数系包除原理）．
      M の約数に限定する場合は fact = er.factorize(M)，ds = er.divisors(M) を変数に保存する．
        fast_zeta_M(f,M,fact,ds)，fast_mobius_M(f,M,fact,ds) は ds を昇順にし，約数に対応する項だけを変換する．
        添字には約数そのものを使うため f.size() >= M+1 が必要．4 つの変換はいずれも void．

    [使用例]
      Eratosthenes er(12);
      auto fact = er.factorize(12);  // {{2,2}, {3,1}}
      auto ds = er.divisors(12);     // 6 個
      vector<int> f(13, 1);
      fast_zeta_M(f, 12, fact, ds);    // f[2] == 4（2,4,6,12 の分）
      fast_mobius_M(f, 12, fact, ds);  // f[2] == 1

    [計算量・制約]
      構築は O(N log log N) 時間・O(N) 空間．素数判定 O(1)，分解 O(log x)，約数列挙 O(log x + 約数の個数)．
      全体の変換は O(N log log N)．M の約数が D 個，異なる素因数が K 個なら限定版は O(D log D + KD)．
      篩や変換のループ内の積，特に限定版の「約数 × 素因数」を int の範囲に収める．

    [参照]
      https://qiita.com/drken/items/3beb679e54266f20ab63#7-%E6%B4%BB%E7%94%A8%E4%BE%8B-4-%E9%AB%98%E9%80%9F%E3%83%A1%E3%83%93%E3%82%A6%E3%82%B9%E5%A4%89%E6%8F%9B%E3%81%A8%E7%B4%84%E6%95%B0%E7%B3%BB%E5%8C%85%E9%99%A4%E5%8E%9F%E7%90%86
*/

struct Eratosthenes {
    vector<bool> isprime;
    vector<int> minfactor;

    Eratosthenes(int N) : isprime(N+1, true),
                          minfactor(N+1, -1) {
        isprime[1] = false;
        minfactor[1] = 1;
        for (int p = 2; p <= N; ++p) {
            if (!isprime[p]) continue;
            minfactor[p] = p;
            for (int q = p * 2; q <= N; q += p) {
                isprime[q] = false;
                if (minfactor[q] == -1) minfactor[q] = p;
            }
        }
    }

    vector<pair<int,int>> factorize(int n) {
        vector<pair<int,int>> res;
        while (n > 1) {
            int p = minfactor[n];
            int exp = 0;

            // n で割り切れる限り割る
            while (minfactor[n] == p) {
                n /= p;
                ++exp;
            }
            res.emplace_back(p, exp);
        }
        return res;
    }  

    //高速約数列挙
    vector<int> divisors(int n) {
        vector<int> res({1});
        auto pf = factorize(n);
        for (auto p : pf) {
            int s = (int)res.size();
            for (int i = 0; i < s; ++i) {
                int v = 1;
                for (int j = 0; j < p.second; ++j) {
                    v *= p.first;
                    res.push_back(res[i] * v);
                }
            }
        }
        return res;
    }
};

// f -> F (0-indexed)
template<class T> void fast_zeta(vector<T> &f, vector<bool> &isprime) {
    int N = f.size();
    // 各素数 p 軸に対して
    // 大きい座標 (k * p) から小さい座標 (k) へと足し込む
    for (int p = 2; p < N; ++p) {
        if (!isprime[p]) continue;
        // 座標が大きい方を起点として累積和をとる
        for (int k = (N - 1) / p; k >= 1; --k) {
            f[k] += f[k * p];
        }
    }
}

// F -> f (0-indexed)
template<class T> void fast_mobius(vector<T> &F, vector<bool> &isprime) {
    int N = F.size();
    // 各素数 p 軸に対して
    // 小さい座標 (k) から大きい座標 (k * p) を引いていく
    for (int p = 2; p < N; ++p) {
        if (!isprime[p]) continue;
        // 座標が小さい方を起点として差分をとる
        for (int k = 1; k * p < N; ++k) {
            F[k] -= F[k * p];
        }
    }
}

// f -> F (ある正の整数Mの約数に対して)
// Mを素因数分解したものと，Mの約数列を与える
template<class T> void fast_zeta_M(vector<T> &f, int M, vector<pair<int,int>> &fact, vector<int> &divisor){
    sort(divisor.begin(), divisor.end());
    int N = f.size();
    if(N-1 < M) return;
    int sz = fact.size();
    for(int i=0; i<sz; i++){
        for(int j=divisor.size()-1; j>=0; j--){
            if(M%(divisor[j]*fact[i].first)==0){
                f[divisor[j]] += f[divisor[j]*fact[i].first];
            }
        }
    }
} 


// F -> f (ある正の整数Mの約数に対して)
// Mを素因数分解したものと，Mの約数列を与える
template<class T> void fast_mobius_M(vector<T> &F, int M, vector<pair<int,int>> &fact, vector<int> &divisor){
    sort(divisor.begin(), divisor.end());
    int N = F.size();
    if(N-1 < M) return;
    int sz = fact.size();
    for(int i=0; i<sz; i++){
        for(int j=0; j<=divisor.size()-1; j++){
            if(M%(divisor[j]*fact[i].first)==0){
                F[divisor[j]] -= F[divisor[j]*fact[i].first];
            }
        }
    }
} 

//Fからf(1)を求める