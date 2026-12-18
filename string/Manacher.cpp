/*
  <Manacher 法 | 各中心の最長回文>
    区切り文字を挟んだ列の対称性を使い，奇数長と偶数長の回文をまとめて求める．
    現状は関数内で vector<int> rad を二重に宣言している．利用時は片方の宣言だけを残す．

    [使い方]
      auto rad = manacher(s);  引数は string&．s は変更しない．以下は重複宣言を解消した場合の仕様．
      長さ n の入力から長さ 2n+1 の vector<int> を返す．位置は全て 0 始まり．
      rad[2*i+1] は文字 s[i] を中心にした片側の文字数（中心を含む）．最長の長さは 2*rad[2*i+1]-1．
      rad[2*i] は s[i] の直前の隙間を中心にした片側の文字数．最長の長さは 2*rad[2*i]．
      半開区間 [l,r) の中心は l+r．rad[l+r] >= (r-l+1)/2 なら回文である（整数除算）．

    [使用例]
      string s = "abba";
      auto rad = manacher(s);               // rad[4] == 2，中心は 2 文字の b の間
      int l = 1, r = 3;
      bool ok = rad[l+r] >= (r-l+1)/2;      // "bb" は回文

    [計算量・制約]
      前計算 O(n) 時間・空間，区間判定 O(1)．0 <= l <= r <= n．空区間も回文とする．
*/

vector<int> manacher(string &u){
    int n = u.size();
    string s(2 * n + 1, '#');
    vector<int> rad(2 * n + 1);

    for (int i = 0; i < n; i++) s[2 * i + 1] = u[i];
    n = 2 * n + 1;

    vector<int> rad(n);
    int c = 0, r = 0;

    while (c < n) {
        // cを中心に同じ文字がどこまで連続するか
        while (0 <= c - r && c + r < n && s[c - r] == s[c + r]) r++;
        rad[c] = r;

        //回文の長さに応じて利用可能な範囲を確認しつつメモ
        int k = 1;
        while (0 <= c - k && k + rad[c - k] < r) {
        rad[c + k] = rad[c - k];
        k++;
        }
        //すでに計算が終わった分だけ中心と探索半径をずらす
        c += k;
        r -= k;
    }
    //'＃'分の補正
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0)
        rad[i] = (rad[i] - 1) / 2;
        else
        rad[i] /= 2;
    }
    
    return rad;
}

