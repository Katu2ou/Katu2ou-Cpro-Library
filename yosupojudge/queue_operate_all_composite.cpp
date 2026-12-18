/*
  <Queue Operate All Composite>
    SlideWindowAggregation に一次関数を追加し，先頭から順に合成する．
    op(f,g) = g∘f，単位元は x ↦ x．push・pop は償却 O(1)，query は O(1)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  data-structure/sliding-window-aggregation.cpp
    https://judge.yosupo.jp/problem/queue_operate_all_composite

    [関数の引数と返り値]
      main() → int  キューの更新を反映し，先頭から写像を順に適用した値を出力する．正常終了時は 0．
      op(Affine f, Affine g) → Affine  第 1 引数を先に，第 2 引数を後に適用する合成写像．
      identity() → Affine  恒等写像 x↦x．

    SlideWindowAggregation
      SlideWindowAggregation(F _f, T _i)  結合演算 _f と単位元 _i を持つ空のキューを作る．
      push_s0(const T& x) → void  対応する側のスタックに x を積み集約値を更新する．
      push_s1(const T& x) → void  対応する側のスタックに x を積み集約値を更新する．
      transfer() → void  取り出し側へ要素を移し積を再構築する．
      push(const T& x) → void  末尾に x を追加する．
      pop() → void  先頭を取り除く．
      query() → T  キューの全要素を先頭から演算 f で畳み込んだ値．

    Affine
      operator()(ll x) → ll  一次関数 ax+b の値．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


/*
(https://motsu-xe.hatenablog.com/entry/2021/05/13/224016)
(https://nyaannyaan.github.io/library/data-structure/slide-window-aggregation.hpp.html)

    - 半群Gに対して，
        - new() : Gの元を要素とする空のqueueを生成
        - push(x) : queueにxを追加
        - pop() : queueの先頭の要素を削除する
        - fold() : queueに入っている要素の総積を求める
    を償却計算量O(1)で処理するデータ構造(SWAG)

    - 半群なので，逆元がとれなくてもよい・単位元がなくてもよい

    - SWAGのstack版は累積積を持っておけば良いので簡単
    - queueはstack2本で再現できる
        -> stack2本と元の値を持つstackでSWAGを作る

    - 渡す関数fは次のように定義して，型はdecltype(f)とする．
    auto f = [](const pair<int,int> &a, const pair<int,int> &b) {
        return p{a.first * b.first, a.second * b.first + b.second};
    };

    - verified with https://atcoder.jp/contests/abc125/submissions/60011788
*/

template <typename T, typename F>
struct SlideWindowAggregation {
  vector<T> a0, a1, r0, r1;
  F f;
  T I, f0, f1;

  SlideWindowAggregation(F _f, T _i) : f(_f), I(_i), f0(_i), f1(_i) {}

 private:
  void push_s0(const T &x) {
    a0.push_back(x);
    r0.push_back(f0 = f(x, f0));
  }
  void push_s1(const T &x) {
    a1.push_back(x);
    r1.push_back(f1 = f(f1, x));
  }
  void transfer() {
    while (!a1.empty()) {
      push_s0(a1.back());
      a1.pop_back();
    }
    while (!r1.empty()) r1.pop_back();
    f1 = I;
  }

 public:
  void push(const T &x) {
    if (a0.empty()) {
      push_s0(x);
      transfer();
    } else {
      push_s1(x);
    }
  }
  void pop() {
    if (a0.empty()) transfer();
    a0.pop_back();
    r0.pop_back();
    f0 = r0.empty() ? I : r0.back();
  }
  T query() { return f(f0, f1); }
};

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    SlideWindowAggregation<Affine, decltype(&op)> sw(&op, identity());
    while (q--) {
        int t;
        cin >> t;
        if (!t) {
            Affine f;
            cin >> f.a >> f.b;
            sw.push(f);
        } else if (t == 1)
            sw.pop();
        else {
            ll x;
            cin >> x;
            cout << sw.query()(x) << '\n';
        }
    }
}
