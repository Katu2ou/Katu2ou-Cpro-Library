/*
  <Tonelli–Shanks 法 | 素数を法とする平方根>
    素数 p に対して x² ≡ a (mod p) となる x を 1 つ求めるための実装例．
    現状は同じスコープで ll b を二重に宣言している．利用時には 2 回目を b への代入にする．

    [使い方]
      ll x = Tonelli_shanks(a,p);  0 <= a < p とし，ll，pow_mod，inv_mod を用意する．
      解がなければ -1，a=0 なら 0，p=2 なら a を返す．奇素数で a が非零の平方剰余なら，
        返された根 x のほかに p-x も解．小さい方が返る保証はない．

    [使用例]
      // b の重複宣言を解消し，ACL の pow_mod と inv_mod を使えるようにした場合
      ll x = Tonelli_shanks(4, 7);  // 2 または 5
      ll y = Tonelli_shanks(3, 7);  // -1

    [計算量・制約]
      非平方剰余が見つかるまで B 個の候補を試すと O(B log p + log² p) 時間，追加空間 O(1)．
      剰余前の積は ll，1 << (Q-shift) は int で計算する．各値とシフト幅が範囲内であること．
*/

ll Tonelli_shanks(ll a, ll p){
    if(a % p == 0) return 0;
    if(p == 2) return a;
    if(pow_mod(a, (p-1)/2, p) != 1) return -1; 
    ll q = p - 1;
    ll Q = 0;
    while(q % 2 == 0){
        q /= 2;
        Q++;
    }
    ll b = 1;
    while(pow_mod(b, (p-1)/2, p) == 1){
        b++; //randomにしてもよい。
    }
    ll x = pow_mod(a, (q+1)/2, p);
    ll b = pow_mod(b, q, p);

    ll shift = 2;
    while(pow_mod(x, 2, p) != a){
        ll error = inv_mod(a, p) * pow_mod(x, 2, p) % p;
        if(pow_mod(error, 1 << (Q - shift), p) != 1){
            x = x * b % p;
        }
        b = pow_mod(b, 2, p);
        shift +=1;
    }
return x;   
}