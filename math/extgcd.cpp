/*
  <拡張 Euclid の互除法 | Bézout 係数>
    整数 a,b に対し，a*x+b*y=gcd(a,b) を満たす整数解を 1 組求める．

    [使い方]
      T g = extgcd(a,b,x,y);  a,b は値渡し，x,y は同じ符号付き整数型 T の出力用参照．
      返り値は非負の最大公約数 g．x,y の初期値は不要で，結果は負になる場合もある．
      a*x+b*y=c に利用するなら g>0 かつ c が g で割り切れる場合に両係数を c/g 倍する．
      a=b=0 の場合は g=0，x=1，y=0 を返す．

    [使用例]
      long long x, y;
      auto g = extgcd(30LL, 18LL, x, y);  // g == 6，30*x + 18*y == 6

    [計算量・制約]
      時間・再帰スタックは O(log(max(|a|,|b|)+2))．絶対値，商と係数の積，差が T に収まること．
*/

template<typename T>
T extgcd(T a, T b, T &x, T &y) {
    if (b == 0) {
        if (a >= 0) {
            x = 1;
            y = 0;
            return a;
        } else {
            x = -1;
            y = 0;
            return -a;
        }
    }

    T d = extgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return d;
}