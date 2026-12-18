/*
  <Baby-step Giant-step | 離散対数>
    整数 x のべきが法 p で y となる正の指数を，平方根程度の大きさの表を使って探す．

    [使い方]
      ll a = modlog(x,y,p);  2 <= p，0 <= x,y < p，gcd(x,p)=1 を仮定する．
      条件下で x^a ≡ y (mod p) を満たす最小の正整数 a を返す．存在しなければ -1．
      この実装が調べる指数は a*H-b（a >= 1，0 <= b < H）で，指数 0 は含まれない．
      最小の非負整数が必要なら y==1 の場合は呼び出し側で 0 を返す．

    [使用例]
      ll a = modlog(2, 3, 5);   // 3
      ll b = modlog(2, 1, 5);   // 4（正の指数）
      ll c = modlog(4, 2, 7);   // 2

    [計算量・制約]
      H = floor(sqrt(p))+1 として O(H log H) 時間．固定配列の容量は 100010 組．
      H <= 100010 とし，剰余を取る前の積を ll に収める．x と p が互いに素でないときは保証されない．
*/

ll modlog(ll x, ll y, ll p) {
    ll H = sqrt(p) + 1;
    static std::pair<ll, ll> baby[100010];
    for (ll b = 0, xby = y; b < H; b++, xby = (xby * x) % p) {
        baby[b] = std::make_pair(xby, b);
    }
    std::sort(baby, baby + H);
    ll xH = 1;
    for (int i = 0; i < H; ++i) {
        xH = (xH * x) % p;
    }
    for (ll a = 1, xaH = xH; a <= H; a++, xaH = (xaH * xH) % p) {
        auto it = std::lower_bound(baby, baby + H, std::make_pair(xaH + 1, 0LL));
        if (it == baby) continue;
        it--;
        if (it->first == xaH) return a * H - it->second;
    }
    return -1;
}