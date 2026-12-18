/*
  <Double-Ended Priority Queue>
    DoubleEndedPriorityQueue に整数を格納し，最小値・最大値の片方を取り出す．
    重複を許し，挿入 O(log N)，両端の参照 O(1)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  data-structure/double-ended-priority-queue.cpp
    https://judge.yosupo.jp/problem/double_ended_priority_queue

    [関数の引数と返り値]
      main() → int  各取り出し操作で最小値または最大値を出力する．正常終了時は 0．

    DoubleEndedPriorityQueue
      DoubleEndedPriorityQueue()  既定の初期状態を作る．
      push(const T& value) → void  value を 1 個加える．
      top_min() → const T&  最小値への参照．
      top_max() → const T&  最大値への参照．
      pop_min() → void  最小値を 1 個削除する．
      pop_max() → void  最大値を 1 個削除する．
      erase(const T& value) → bool  value を 1 個削除できたか．
      count(const T& value) → int  value の出現数．
      contains(const T& value) → bool  value があるか．
      empty() → bool  空なら true．
      size() → int  要素数．
      clear() → void  全要素を取り除く．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


/*
  <両端 priority queue>
    - 最小値・最大値の両方を効率的に取得・削除できるデータ構造
    - multiset によって実装する
    - 重複要素を扱うことができる

    [実装/関数]
        - DoubleEndedPriorityQueue<T> pq
            型 T の両端 priority queue を作る

        - void push(T x)
            x を追加する

        - const T& top_min()
            最小値を返す
            空の場合は assert で落ちる

        - const T& top_max()
            最大値を返す
            空の場合は assert で落ちる

        - void pop_min()
            最小値を 1 個削除する
            空の場合は assert で落ちる

        - void pop_max()
            最大値を 1 個削除する
            空の場合は assert で落ちる

        - bool erase(T x)
            x を 1 個削除する
            削除できたら true, 存在しなければ false を返す

        - int count(T x)
            x の個数を返す

        - bool empty()
            空かどうかを返す

        - int size()
            要素数を返す

        - void clear()
            全要素を削除する

    [計算時間]
        - push       : O(log N)
        - top_min    : O(1)
        - top_max    : O(1)
        - pop_min    : O(log N)
        - pop_max    : O(log N)
        - erase      : O(log N)
        - count      : O(log N + 個数)
            ※ multiset::count の仕様上，重複数ぶんかかることがある

    [備考]
        - 内部では multiset<T> を用いる
        - T は比較演算子 < が定義されている必要がある
        - top_min(), top_max() が返す参照は，対応する要素を削除すると無効になる
        - 値を長く保持したい場合は，T x = pq.top_min(); のようにコピーして使う
        - priority_queue 2 個で lazy deletion する実装もあるが，
          multiset 実装は簡潔でバグりにくい

    [参照]
        -

    [verified at]
        -

    [使用例]
        DoubleEndedPriorityQueue<int> pq;
        pq.push(3);
        pq.push(1);
        pq.push(5);
        pq.push(1);

        cout << pq.top_min() << endl; // 1
        cout << pq.top_max() << endl; // 5

        pq.pop_min(); // 1 を 1 個削除
        pq.pop_max(); // 5 を削除

        cout << pq.top_min() << endl; // 1
        cout << pq.top_max() << endl; // 3
*/

template <typename T>
class DoubleEndedPriorityQueue {
private:
    multiset<T> data;

public:
    DoubleEndedPriorityQueue() = default;

    void push(const T& value) {
        data.insert(value);
    }

    const T& top_min() const {
        assert(!data.empty());
        return *data.begin();
    }

    const T& top_max() const {
        assert(!data.empty());
        return *prev(data.end());
    }

    void pop_min() {
        assert(!data.empty());
        data.erase(data.begin());
    }

    void pop_max() {
        assert(!data.empty());
        data.erase(prev(data.end()));
    }

    bool erase(const T& value) {
        auto it = data.find(value);
        if (it == data.end()) return false;
        data.erase(it);
        return true;
    }

    int count(const T& value) const {
        return (int)data.count(value);
    }

    bool contains(const T& value) const {
        return data.find(value) != data.end();
    }

    bool empty() const {
        return data.empty();
    }

    int size() const {
        return (int)data.size();
    }

    void clear() {
        data.clear();
    }
};



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    DoubleEndedPriorityQueue<int> h;
    while (n--) {
        int x;
        cin >> x;
        h.push(x);
    }
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int x;
            cin >> x;
            h.push(x);
        } else if (t == 1) {
            cout << h.top_min() << '\n';
            h.pop_min();
        } else {
            cout << h.top_max() << '\n';
            h.pop_max();
        }
    }
}
