/*
  <Persistent Queue>
    操作前のキューを残したまま，任意の過去の版から末尾追加または先頭削除を行う．

    [利用方法]
    初期状態を空列とし，参照する版を指定して新しい版を保存する．先頭削除時に取り出した値を出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/hitonanode/cplib-cpp/blob/30eca5de7eb8e520cd13d5d7fd23d9edaeebe60e/data_structure/test/persistent_queue.test.cpp (MIT)
    https://judge.yosupo.jp/problem/persistent_queue

    [関数の引数と返り値]
      main() → int  指定した版の先頭を取り出すたびにその値を出力する．正常終了時は 0．

    persistent_queue
      persistent_queue()  既定の初期状態を作る．
      pop(int t) → pair<int, T>  版 t の先頭を除いた (新しい版番号, 除いた要素)．
      push(int t, const T& dat) → int  版 t の末尾に dat を加えた新しい版番号．
*/

#include <bits/stdc++.h>

// hit/data_structure/persistent_queue.hpp

#include <array>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
// Fully persistent queue
template <typename T, int D> struct persistent_queue {
    int now;

    std::vector<T> data;                     // Elements on each node of tree
    std::vector<std::array<int, D + 1>> par; // binary-lifted parents
    std::vector<int> back_id;                // back_id[t] = leaf id of the tree at time t
    std::vector<int> size;                   // size[t] = size of the queue at time t

    persistent_queue() : now(0), data(1), par(1), back_id(1, 0), size(1, 0) {}

    // Complexity: O(lgD)
    // return: (curret_time, popped element)
    std::pair<int, T> pop(int t) {
        now++;
        assert(now < 1 << (D + 1));
        int r = back_id[t], len = size[t] - 1;
        back_id.emplace_back(r), size.emplace_back(len);
        for (int d = 0; d <= D; d++)
            if ((len >> d) & 1) r = par[r][d];
        return std::make_pair(now, data[r]);
    }

    // Complexity: O(lgD)
    // return: curret_time
    int push(int t, const T &dat) {
        now++;
        assert(now < 1 << (D + 1));
        int newid = data.size();
        data.emplace_back(dat);
        par.push_back({}), par.back()[0] = back_id[t];
        back_id.emplace_back(newid), size.emplace_back(size[t] + 1);
        for (int d = 1; d <= D; d++) par[newid][d] = par[par[newid][d - 1]][d - 1];
        return now;
    }
};

#include <iostream>

using namespace std;

int main() {
    cin.tie(nullptr), ios::sync_with_stdio(false);

    persistent_queue<int, 18> pq;
    int Q;
    cin >> Q;
    while (Q--) {
        int q, t;
        cin >> q >> t;
        if (q == 0) {
            int x;
            cin >> x;
            pq.push(t + 1, x);
        } else {
            cout << pq.pop(t + 1).second << '\n';
        }
    }
}

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/
