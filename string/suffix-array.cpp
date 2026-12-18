/*
  <Suffix Array | 接尾辞配列と巡回シフト>
    文字列の全ての接尾辞を辞書順に並べ，その開始位置の列を返す．
    長さ 1, 2, 4, ... の順位を倍々に更新し，順位の組を計数ソートする．

    [使い方]
      auto sa = suffix_array_construction(s);  string を値渡しし，vector<int> を返す．
      sa[k] は小さい方から k 番目の接尾辞の開始位置（いずれも 0 始まり）．空の接尾辞は除く．
      逆に位置 i の順位を求めたい場合は rank[sa[k]] = k として逆引き表を作る．
      sort_cyclic_shifts(s) は空でない文字列の巡回シフトを辞書順に並べた開始位置を返す．
      接尾辞配列は末尾に '$' を付けてこの関数を呼び，先頭の '$' から始まる項を除いて得る．

    [使用例]
      auto sa = suffix_array_construction("banana");  // {5, 3, 1, 0, 4, 2}
      auto rot = sort_cyclic_shifts("cab");          // {1, 2, 0}

    [計算量・制約]
      時間 O(n log(n+1))，空間 O(n+256)．入力の各 char は 0 以上の添字として扱えること．
      接尾辞配列では全ての入力文字が '$' より大きい必要がある．英小文字ならそのまま使える．
*/

vector<int> sort_cyclic_shifts(string const& s) {
    int n = s.size();
    const int alphabet = 256;
    vector<int> p(n), c(n), cnt(max(alphabet, n), 0);

    //k=0のソート

    for (int i = 0; i < n; i++){
        cnt[s[i]]++;
    }
    for (int i = 1; i < alphabet; i++){
        cnt[i] += cnt[i-1];
    }
    for (int i = 0; i < n; i++){
        p[--cnt[s[i]]] = i;
    }
    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; i++) {
        if (s[p[i]] != s[p[i-1]]){
            classes++;
        }
        c[p[i]] = classes - 1;
    }


    //以下k=1…logn+1の反復をする
    vector<int> pn(n), cn(n);
    for (int k = 0; (1 << k) < n; ++k) {
        for (int i = 0; i < n; i++) {
            pn[i] = p[i] - (1 << k);
            if (pn[i] < 0){
                pn[i] += n;
            }
        }
        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; i++){
            cnt[c[pn[i]]]++;
        }
        for (int i = 1; i < classes; i++){
            cnt[i] += cnt[i-1];
        }
        for (int i = n-1; i >= 0; i--){
            p[--cnt[c[pn[i]]]] = pn[i];
        }
        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; i++) {
            pair<int, int> cur = {c[p[i]], c[(p[i] + (1 << k)) % n]};
            pair<int, int> prev = {c[p[i-1]], c[(p[i-1] + (1 << k)) % n]};
            if (cur != prev){
                ++classes;
            }
            cn[p[i]] = classes - 1;
        }
        c.swap(cn);
    }
    return p;
}

vector<int> suffix_array_construction(string s) {
    s += "$";
    vector<int> sorted_shifts = sort_cyclic_shifts(s);
    sorted_shifts.erase(sorted_shifts.begin());
    return sorted_shifts;
}
