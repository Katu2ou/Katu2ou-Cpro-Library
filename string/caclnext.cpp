/*
  <次の出現位置 | 英小文字の部分列探索>
    各開始位置から右に各文字を探し，最初に見つかる位置を表にする．

    [使い方]
      auto nex = calcNext(S);  S は英小文字だけからなる長さ n の string．
      返り値は (n+1) 行 26 列の vector<vector<int>>．行・列とも 0 始まり．
      nex[i][c-'a'] は j >= i かつ S[j] == c を満たす最小の j．存在しなければ n．
      nex[n] は全て n．部分列を探すときは成功した位置を 1 つ進めてから次の文字を探す．

    [使用例]
      auto nex = calcNext("abaca");
      int j = nex[1]['a'-'a'];        // 2
      int k = nex[j+1]['c'-'a'];      // 3
      int missing = nex[4]['b'-'a'];  // 5

    [計算量・制約]
      構築は時間・空間ともに O(26n)，1 文字の探索は O(1)．
      英小文字以外の入力は列番号が範囲外になり得る．見つからなければ探索を打ち切り，nex[n+1] を参照しない．
*/

vector<vector<int> > calcNext(const string &S) {
    int n = (int)S.size();
    vector<vector<int>> res(n+1, vector<int>(26, n));
    for (int i = n-1; i >= 0; --i) {
        for (int j = 0; j < 26; ++j) res[i][j] = res[i+1][j];
        res[i][S[i]-'a'] = i;
    }
    return res;
}