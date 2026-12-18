/*
  <固定長ビット列 | std::bitset>
    整数集合の要素 i の有無をビット i に対応させ，和集合や共通部分をまとめて計算する．
    以下は書き方の一覧．同じ変数の宣言例が複数あるため，必要な行を選んで関数内で使う．

    [使い方]
      bitset<N> b(x); の N はコンパイル時定数．整数 x の最下位ビットが b[0] に対応する．
      b.test(i) は i 番目の真偽値．b.set(i)，b.reset(i)，b.flip(i) は順に 1 に設定，0 に設定，反転．
      b.count() は 1 の個数を size_t で返す．b.any() は 1 が存在するか，b.none() は全て 0 かを返す．
      a | b は和集合，a & b は共通部分．b << k は各要素に k を足し，N 以上を捨てた集合を返す．
      b._Find_first() と b._Find_next(i) は最初の 1 と i より後の最初の 1 の位置を返す．なければ N．

    [使用例]
      bitset<8> b(5);        // 00000101
      b.set(3);
      size_t n = b.count();   // 3
      auto v = b.to_ullong(); // 13

    [計算量・制約]
      末尾の列挙例を使うときはループの最後に } を補う．
      通常のワード単位の実装で 1 ビットの操作は O(1)，全体の論理演算・count は O(⌈N/ワード幅⌉)．
      _Find_first と _Find_next は libstdc++ 拡張．to_ullong は戻り値の型に収まらないと例外を投げる．
*/

#include <bitset>
using namespace std;

bitset<N> b;              // N bit の固定長 bitset。全 bit 0
bitset<N> b(x);           // 整数 x の2進表現で初期化。b[0] は最下位bit（右端）
bitset<N> b("010101");    // 文字列で初期化。右端の文字が b[0]

b[i];                     // i bit目を取得/変更
b.test(i);                // i bit目を取得（範囲外なら例外）

b.set();                  // 全 bit を 1 にする
b.set(i);                 // i bit目を 1 にする
b.set(i, v);              // i bit目を v にする

b.reset();                // 全 bit を 0 にする
b.reset(i);               // i bit目を 0 にする

b.flip();                 // 全 bit を反転
b.flip(i);                // i bit目だけ反転

b.count();                // 1 の個数を返す
b.any();                  // 1 が1つでもあれば true
b.none();                 // 全 bit が 0 なら true
b.all();                  // 全 bit が 1 なら true
b.size();                 // bit 数 N を返す

a & b;                    // bitwise AND
a | b;                    // bitwise OR
a ^ b;                    // bitwise XOR
~a;                       // bitwise NOT

a &= b;                   // a = a & b
a |= b;                   // a = a | b
a ^= b;                   // a = a ^ b

a << k;                   // k bit 左シフト（はみ出したbitは捨てる）
a >> k;                   // k bit 右シフト
a <<= k;                  // a を k bit 左シフト
a >>= k;                  // a を k bit 右シフト

b.to_string();            // "0101..." 形式の string に変換
b.to_ulong();             // unsigned long に変換
b.to_ullong();            // unsigned long long に変換

cin >> b;                 // 0/1文字列を入力
cout << b;                // 0/1文字列として出力

b._Find_first();          // 最初の 1 bit の index。なければ b.size()（GCC/libstdc++拡張）
b._Find_next(i);          // i より後の最初の 1 bit の index。なければ b.size()（GCC/libstdc++拡張）

for (size_t i = b._Find_first(); i < b.size(); i = b._Find_next(i)) {
    // 1 になっている bit の index を順に列挙