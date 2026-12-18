/*
  <Intersection of $\mathbb{F}_{2}$ vector spaces>
    二元体上のベクトルをビット列として保存し，2 つの部分空間に共通の基底を求める．

    [利用方法]
    f2_intersection(A,B) にそれぞれの生成系を渡す．交わりの次元と基底を出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/hitonanode/cplib-cpp/blob/30eca5de7eb8e520cd13d5d7fd23d9edaeebe60e/linear_algebra_matrix/test/f2_intersection.test.cpp (MIT)
    https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces

    [関数の引数と返り値]
      main() → int  2 空間の共通部分の次元と基底を出力する．正常終了時は 0．
      f2_intersection(const vector<int>& A, const vector<int>& B) → vector<int>
        F₂ 上の基底 A,B が張る空間の共通部分の基底．

    f2_vector_space
      f2_vector_space()  既定の初期状態を作る．
      add(Int x) → Int  x を基底で簡約した値．独立なら基底に加え，従属なら 0．
*/

#include <bits/stdc++.h>

// hit/linear_algebra_matrix/f2_linear_space.hpp

#include <algorithm>
#include <utility>
#include <vector>

template <class Int> struct f2_vector_space {
    std::vector<Int> basis;

    f2_vector_space() = default;

    Int add(Int x) {
        for (const Int &b : basis) x = std::min(x, x ^ b);

        if (x) {
            basis.push_back(x);
            return x;
        } else {
            return Int(0);
        }
    }
};

std::vector<int> f2_intersection(const std::vector<int> &A, const std::vector<int> &B) {
    f2_vector_space<long long> tmp;
    for (int a : A) tmp.add(((long long)a << 32) + a);

    std::vector<int> ret;

    for (int b : B) {
        long long v = (long long)b << 32;

        auto u = tmp.add(v);
        if (u < (1LL << 32)) ret.push_back(u);
    }

    return ret;
}

#include <iostream>
using namespace std;

int main() {
    cin.tie(nullptr);
    ios::sync_with_stdio(false);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;
        vector<int> A(n);
        for (int &x : A) cin >> x;

        int m;
        cin >> m;
        vector<int> B(m);
        for (int &x : B) cin >> x;

        auto C = f2_intersection(A, B);

        cout << C.size();
        for (int x : C) cout << ' ' << x;
        cout << '\n';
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
