/*
<Sparse Table / 静的な区間積>
    - 更新のない配列の区間最小値・最大値・gcd・bitwise AND・OR などを O(1) で取得する．
    - SparseTable<S,op> の S は要素の型，S op(S a,S b) は 2 区間の結果をまとめる関数．
      結合則 op(op(a,b),c) == op(a,op(b,c)) と冪等性 op(a,a) == a の両方が必要．
      通常の和や XOR は冪等性を満たさないので使えない．単位元は不要．

[できること]
        - SparseTable(const vector<S>& a)
            長さ n の配列 a をコピーし，長さが 2 の冪である各区間の積を前計算する．
            元の配列を後で書き換えても表には反映されない．空配列でも構築できる．
            op と S のコピーが O(1) なら時間・空間ともに O(1+n log(n+1))．

        - S prod(int l, int r) const
            添字は 0 始まり．半開区間 [l,r) に含まれる a[l],...,a[r-1] の積を返す．
            0 <= l < r <= n が必要．空区間を渡すと assert に失敗する．
            最小値を求める場合は最小の値そのものを返す．位置も必要なら S を pair<値,添字> にする．
            計算量 O(1)．

    [構造]
        - table[k][i] は [i,i+2^k) の積，lg[d] は正の d に対する floor(log2 d)．
        - k=lg[r-l] として [l,l+2^k) と [r-2^k,r) の積を結合する．
            中央の重なる部分が 2 回現れても，冪等性により 1 回分と同じ結果になる．

    [使用例]  C++17，using namespace std; を想定
        int minimum(int a,int b) { return min(a,b); }

        int main() {
            vector<int> a{7,4,9,2,5};
            SparseTable<int,minimum> st(a);
            assert(st.prod(1,4) == 2);  // min(4,9,2)
            assert(st.prod(2,3) == 9);
        }

    [検証]  tests/abc-library/data.cpp
*/
#ifndef KATU2OU_DATA_STRUCTURE_SPARSE_TABLE_CPP
#define KATU2OU_DATA_STRUCTURE_SPARSE_TABLE_CPP

#include <algorithm>
#include <cassert>
#include <vector>

template<class S, auto op>
class SparseTable {
    std::vector<std::vector<S>> table;
    std::vector<int> lg;
public:
    explicit SparseTable(const std::vector<S>& a) : table{a}, lg(a.size()+1) {
        int n=int(a.size());
        for (int i=2;i<=n;++i) lg[i]=lg[i/2]+1;
        for (int k=1;k<=lg[n];++k) {
            int w=1<<(k-1);
            table.emplace_back();
            table[k].reserve(n-2*w+1);
            for (int i=0;i<=n-2*w;++i)
                table[k].push_back(op(table[k-1][i],table[k-1][i+w]));
        }
    }
    S prod(int l,int r) const {
        assert(0<=l && l<r && r<=int(table[0].size()));
        int k=lg[r-l];
        return op(table[k][l],table[k][r-(1<<k)]);
    }
};

#endif
