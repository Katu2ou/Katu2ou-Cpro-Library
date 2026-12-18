/*
  <分割統治 FFT | 過去の DP 値からの畳み込み遷移>
    dp[i] = base[i] + Σ_{0 <= j < i} dp[j] * g[i-j] を添字 0 から順に求める．
    区間 [l,r) の左半分を解き，左半分から右半分への寄与を多項式の積でまとめて加え，右半分を解く．

    [使い方]
      先に formal-power-series.cpp などを読み込み，係数型 mint とその係数列型 fps を用意する．
      DivideConquerFFT<mint> solver(base,g);  長さ n の vector<mint> を 2 本渡す．両方とも内部にコピーされる．
      base[i] は他の状態からの遷移を含まない初期値．g[d] は添字の差 d に対する係数で，g[0] は使わない．
      solver.run() は内部の dp を更新し，長さ n の vector<mint> を返す．同じインスタンスで呼ぶのは 1 回だけ．
      単一要素を確定するときに追加処理が必要なら，solve(l,r) の r-l==1 で戻る直前に書く．

    [使用例]
      vector<mint> base{1, 0, 0, 0, 0}, g{0, 1, 1, 0, 0};
      DivideConquerFFT<mint> solver(base, g);
      auto dp = solver.run();  // {1, 1, 2, 3, 5}

    [計算量・制約]
      n >= 1．長さ k の畳み込みを O(k log k) 時間・O(k) 空間で行うと，全体は O(n log²(n+1)) 時間・O(n) 空間．
      内部で使う fps はテンプレート引数から自動で切り替わらないため，mint と係数型をそろえる．
*/

template <typename mint>
struct DivideConquerFFT {
    int n;
    vector<mint> dp;
    vector<mint> base;
    vector<mint> g;

    DivideConquerFFT(
        const vector<mint>& base_,
        const vector<mint>& g_
    ) 
        : n((int)base_.size()), dp(base_), base(base_), g(g_) {}

    void solve(int l, int r) {
        if (r - l == 1) return;

        int m = (l + r) / 2;

        solve(l, m);

        fps A(m - l);
        fps B(r - l);

        for (int i = l; i < m; i++) {
            A[i - l] = dp[i];
        }

        for (int i = 0; i < r - l; i++) {
            B[i] = g[i];
        }

        auto C = A * B;

        for (int i = m; i < r; i++) {
            dp[i] += C[i - l];
        }

        solve(m, r);
    }

    vector<mint> run() {
        solve(0, n);
        return dp;
    }
};