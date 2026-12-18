/*
  <整数の k 乗根 | 切り捨て>
    非負整数 a に対して x^k <= a を満たす最大の非負整数 x を求める．
    powl の近似値から始め，候補の整数べきを比較して前後に補正する．

    [使い方]
      uint64_t x = kth_root_integral(a,k);  a,k は uint64_t，k >= 1．
      a が 0,1 のとき，または k=1 のときは a を返す．a >= 2 かつ k >= 64 なら 1．

    [使用例]
      auto a = kth_root_integral(27, 3);  // 3
      auto b = kth_root_integral(26, 3);  // 2

    [計算量・制約]
      補正の判定 1 回は O(log(k+1))，追加空間 O(1)．64 bit 入力で近似値の誤差が小さければ判定は定数回．
      <cstdint>，<cmath> と __uint128_t を使用する．k=0 は指定しない．
*/

uint64_t kth_root_integral(uint64_t a, uint64_t k) {
  if (a <= 1 || k == 1) return a;
  if (64 <= k) return 1;
  auto check = [&](__uint128_t n) {
    __uint128_t x = 1, m = n;
    for (int p = k; p; p >>= 1, m *= m)
      if (p & 1) x *= m;
    return x <= a;
  };
  uint64_t n = powl(a, (long double)(1.0) / k);
  while (!check(n)) --n;
  while (check(n + 1)) ++n;
  return n;
}
