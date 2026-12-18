/*
  <Sliding Window Aggregation | キューの総積>
    先頭から削除し末尾へ追加する列の積を，2 本のスタックで管理する．
    結合則と両側単位元があればよく，逆元・可換性は不要．

    [使い方]
      SlideWindowAggregation<T,decltype(f)> q(f,I);  f(a,b) は順に a,b を結合し，I は単位元．
      q.push(x) は末尾に x を追加し，q.pop() は先頭を取り除く．ともに返り値は void．
      q.query() は先頭から末尾へ f で畳み込んだ値を T で返す．空なら I．

    [使用例]
      auto f = [](int x, int y) { return min(x, y); };
      SlideWindowAggregation<int, decltype(f)> q(f, INT_MAX);
      q.push(2); q.push(5);
      int a = q.query();  // 2
      q.pop();
      int b = q.query();  // 5

    [計算量・制約]
      f と T のコピーが定数時間なら push, pop は償却 O(1)，query は O(1)．
      最大要素数 n に対し空間 O(n)．空の状態で pop しない．

    [参照] https://motsu-xe.hatenablog.com/entry/2021/05/13/224016
           https://nyaannyaan.github.io/library/data-structure/slide-window-aggregation.hpp.html
    [提出例] https://atcoder.jp/contests/abc125/submissions/60011788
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