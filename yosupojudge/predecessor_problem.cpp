/*
  <Predecessor Problem>
    各段で 64 個のビットを 1 語にまとめ，非空の語だけを上の段に記録する．
    next(k) は k 以上の最小値，prev(k) は k 以下の最大値．存在しなければ −1．
    更新・検索は O(log₆₄ N)．下位段からの構築は O(N)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/predecessor_problem

    [関数の引数と返り値]
      main() → int  集合の更新を処理し，所属判定または指定値の前後の要素を出力する．正常終了時は 0．

    FastSet
      FastSet(const string& s)  文字列 s で 1 の位置を集合に登録する．
      contains(int k) → bool  k が集合にあるか．
      set(int k, bool value) → void  value の真偽に応じて k を追加または削除する．
      next(int k) → int  k 以上の最小要素．なければ −1．
      prev(int k) → int  k 以下の最大要素．なければ −1．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


struct FastSet {
    using U = uint64_t;
    vector<vector<U>> levels;
    explicit FastSet(const string &s) {
        levels.emplace_back((s.size() + 63) / 64);
        for (int i = 0; i < (int)s.size(); ++i)
            if (s[i] == '1') levels[0][i / 64] |= U(1) << (i % 64);
        while (levels.back().size() > 1) {
            const auto &v = levels.back();
            vector<U> up((v.size() + 63) / 64);
            for (int i = 0; i < int(v.size()); i++)
                if (v[i]) up[i / 64] |= U(1) << (i % 64);
            levels.push_back(move(up));
        }
    }
    bool contains(int k) const { return levels[0][k / 64] >> (k % 64) & 1; }
    void set(int k, bool value) {
        for (auto &v : levels) {
            U mask = U(1) << (k % 64);
            if (value)
                v[k / 64] |= mask;
            else
                v[k / 64] &= ~mask;
            k /= 64;
            value = v[k] != 0;
        }
    }
    int next(int k) const {
        for (int h = 0; h < (int)levels.size(); h++) {
            const auto &v = levels[h];
            if (k / 64 >= (int)v.size()) return -1;
            U w = v[k / 64] >> (k % 64);
            if (!w) {
                k = k / 64 + 1;
                continue;
            }
            k += __builtin_ctzll(w);
            while (h > 0) {
                --h;
                k = k * 64 + __builtin_ctzll(levels[h][k]);
            }
            return k;
        }
        return -1;
    }
    int prev(int k) const {
        for (int h = 0; h < (int)levels.size() && k >= 0; h++) {
            const auto &v = levels[h];
            U w = v[k / 64] << (63 - k % 64);
            if (!w) {
                k = k / 64 - 1;
                continue;
            }
            k -= __builtin_clzll(w);
            while (h > 0) {
                --h;
                k = k * 64 + 63 - __builtin_clzll(levels[h][k]);
            }
            return k;
        }
        return -1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    string bits;
    cin >> bits;
    FastSet fs(bits);
    while (q--) {
        int t, k;
        cin >> t >> k;
        if (t < 2)
            fs.set(k, t == 0);
        else
            cout << (t == 2 ? int(fs.contains(k)) : t == 3 ? fs.next(k) : fs.prev(k)) << '\n';
    }
}
