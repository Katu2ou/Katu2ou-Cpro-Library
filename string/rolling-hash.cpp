/*
  <Rolling Hash | 部分文字列の比較>
    文字列の先頭からのハッシュと基数の累乗を前計算し，任意の連続部分文字列のハッシュを求める．
    文字は unsigned char の値に 1 を加えて符号化する．

    [使い方]
      rolling_hash rh(s);  s は const string&．構築後は元の文字列を参照しない．
      rh.get(l, r) は 0 始まり半開区間 s[l,r) のハッシュを unsigned long long で返す．
        0 <= l <= r <= s.size() が必要．空区間では 0．
      法 M は 2^61-1．基数 B は初期化時の時計から決め，全インスタンスで共有する．
      長さの等しい部分文字列どうしは，異なるインスタンスの get の値でも比較できる．
      h[i] は先頭 i 文字の値，p[i] は B の i 乗．mul(a,b) は [0,M) の 2 値の積を法 M で返す．

    [使用例]
      rolling_hash a("abracadabra"), b("abra");
      bool same = a.get(0, 4) == a.get(7, 11);  // "abra" と "abra"
      bool hit = a.get(7, 11) == b.get(0, 4);   // 別の文字列との比較
      auto empty = a.get(3, 3);                 // 0

    [計算量・制約]
      長さ n の構築は O(n) 時間・空間．get は h[r] - h[l] * p[r-l] を法 M で計算し O(1)．
      C++17 以上，__uint128_t を扱える環境で string，vector，chrono を用意する．
      ハッシュには衝突がある．厳密な一致が必要なら候補を絞った後に実際の文字列も比較する．
      基数を途中で変更しない．実行をまたいでハッシュ値を保存・比較しない．
*/

struct rolling_hash{
    using ull=unsigned long long; using u128=__uint128_t;
    static constexpr ull M=(1ULL<<61)-1;
    static ull mul(ull a,ull b){
        u128 x=(u128)a*b;
        ull y=(x>>61)+(x&M);
        return y>=M?y-M:y;
    }
    inline static ull B=
        chrono::steady_clock::now().time_since_epoch().count()%(M-256)+256;
    vector<ull>h,p;
    rolling_hash(const string&s):h(s.size()+1),p(s.size()+1,1){
        for(int i=0;i<(int)s.size();i++)
            p[i+1]=mul(p[i],B),
            h[i+1]=(mul(h[i],B)+(unsigned char)s[i]+1)%M;
    }
    ull get(int l,int r)const{
        ull x=h[r]+M-mul(h[l],p[r-l]);
        return x>=M?x-M:x;
    }
};