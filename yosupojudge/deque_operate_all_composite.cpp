/*
  <Deque Operate All Composite>
    両側に一次関数を積み，左右で逆向きの累積合成を持つ．op(f,g) は g∘f．
    削除する側が空のときは，反対側を二分して再構築する．追加・削除は償却 O(1)，全体の合成は O(1)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/deque_operate_all_composite

    [関数の引数と返り値]
      main() → int  両端の写像の追加・削除を処理し，質問ごとに全写像の合成値を出力する．正常終了時は 0．
      op(Affine f, Affine g) → Affine  第 1 引数を先に，第 2 引数を後に適用する合成写像．
      identity() → Affine  恒等写像 x↦x．

    Affine
      operator()(ll x) → ll  一次関数 ax+b の値．

    AffineDeque
      agg(int d) → Affine  側 d（0 は先頭，1 は末尾） のスタック内の合成写像．
      push(int d, Affine f) → void  側 d（0 は先頭，1 は末尾） に写像 f を加える．
      pop(int d) → void  側 d（0 は先頭，1 は末尾） の端の写像を取り除く．
      query() → Affine  先頭から順に適用した全体の合成写像．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr ll MOD = 998244353;
struct Affine {
    ll a = 1, b = 0;
    ll operator()(ll x) const { return (a * x + b) % MOD; }
};
// 合成は左から作用させる．
Affine op(Affine f, Affine g) {
    return {f.a * g.a % MOD, g(f.b)};
}
Affine identity() {
    return {};
}

struct AffineDeque {
    vector<pair<Affine, Affine>> s[2];
    Affine agg(int d) const { return s[d].empty() ? identity() : s[d].back().second; }
    void push(int d, Affine f) { s[d].emplace_back(f, d ? op(agg(d), f) : op(f, agg(d))); }
    void pop(int d) {
        if (s[d].empty()) {
            vector<pair<Affine, Affine>> tmp;
            tmp.swap(s[1 - d]);
            int k = (tmp.size() + 1) / 2;
            for (int i = k - 1; i >= 0; --i) push(d, tmp[i].first);
            for (int i = k; i < int(tmp.size()); ++i) push(1 - d, tmp[i].first);
        }
        s[d].pop_back();
    }
    Affine query() const { return op(agg(0), agg(1)); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    AffineDeque dq;
    while (q--) {
        int t;
        cin >> t;
        if (t < 2) {
            Affine f;
            cin >> f.a >> f.b;
            dq.push(t, f);
        } else if (t < 4)
            dq.pop(t - 2);
        else {
            ll x;
            cin >> x;
            cout << dq.query()(x) << '\n';
        }
    }
}
