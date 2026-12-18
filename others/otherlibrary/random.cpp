/*
  <乱数生成 | RNG と randInt>
    閉区間から一様に整数を選ぶ RNG と，固定の初期状態から整数列を作る Xorshift を収録する．

    [使い方]
      RNG rng; で mt19937_64 を random_device の値で初期化する．同じインスタンスを繰り返し使う．
      rng.uniform(n) は 0 以上 n 以下の long long を返す（n >= 0）．添字を選ぶなら uniform(要素数-1)．
      実験を再現するには，同じ環境で初回の生成前に rng.eng.seed(seed) を呼ぶ．
      他の分布も使える．例えば bernoulli_distribution(0.3)(rng.eng) は確率 0.3 で true を返す．
      randInt() は unsigned int を返す．状態は関数内で共有され，rng.eng のシード設定には依存しない．

    [使用例]
      RNG rng;
      rng.eng.seed(123);
      long long x = 1 + rng.uniform(5);  // 1 以上 6 以下
      double y = uniform_real_distribution<double>(0, 1)(rng.eng);  // [0,1)

    [計算量・制約]
      <random> を使用．uniform は期待 O(1)，randInt は O(1)．
      randInt() % n には偏りが生じ得る．一様性が必要なら uniform を使う．
*/

unsigned int randInt() {
        static unsigned int tx = 123456789, ty = 362436069, tz = 521288629, tw = 88675123;
        unsigned int tt = (tx ^ (tx << 11));
        tx = ty; ty = tz; tz = tw;
        return (tw = (tw ^ (tw >> 19)) ^ (tt ^ (tt >> 8)));
}

// 構造体として持つ
struct RNG {
    std::mt19937_64 eng;            // 64bit Mersenne Twister

    RNG() : eng(std::random_device{}()) {}   // ここでだけ OS 乱数を消費

    /// [0, n] の一様乱数を返す
    long long uniform(long long n) {
        std::uniform_int_distribution<long long> dist(0, n);
        return dist(eng);
    }
};

