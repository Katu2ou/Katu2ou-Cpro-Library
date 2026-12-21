/*
<SMAWK / 全単調行列の各行最小値>
    - n 行 m 列の行列で，各行の最左最小列を合計 O(n+m) 回の評価で求める．
      任意の行・列を選び，元の順序を保って作る全ての部分行列について，
      最左最小列が行番号とともに広義単調増加すること（全単調性）が必要．
    - 例えば i<k，j<l に対し A[i][j]+A[k][l] <= A[i][l]+A[k][j] を満たす Monge 行列で使える．

[できること]
        - vector<int> smawk(int n, int m, Cost cost, Compare cmp = {})
            n は行数，m は列数で，ともに非負．添字は 0 始まり．
            戻り値 p は長さ n の列．p[i] に第 i 行の最適な列番号が入り，最適値は cost(i,p[i])．
            同値のときは最も左の列を選ぶ．n=0 なら空配列，m=0 なら全要素 -1．
            評価・比較を O(1) とすると，計算量 O(n+m+1) 時間・空間．

    [引数として渡す関数]
        - 値型 cost(int i, int j)
            0 <= i < n，0 <= j < m の行列要素を返す．同じ座標では常に同じ値を返すようにする．
            行列全体のメモリ確保は不要．例えば凸関数 f に対する f(i-j)+b[j] をその場で計算できる．
        - bool cmp(値型 a, 値型 b)
            a の方が b より良いときだけ true．既定の std::less<> は最小化．
            最大化なら std::greater<> を渡し，最左最大列についての全単調性を確認する．

    [構造]
        - スタックで候補列を行数以下に減らし，奇数番目の行を再帰的に解く．
            偶数番目の行では，直前と直後の奇数行が選んだ列に挟まれた範囲だけを探索する．
        - 全単調性の検査は行わない．行列全体の最左最小列の単調性だけが分かっている場合は
            monotone-minima.cpp を使う．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            vector<long long> b{1,0,1};
            auto cost = [&](int i,int j) { return 1LL*(i-j)*(i-j)+b[j]; };
            auto p = smawk(4,3,cost);
            assert((p == vector<int>{0,1,1,2}));  // i=2 では列 1 と 2 の値がともに 1
            assert(cost(3,p[3]) == 2);
        }

    [検証]  tests/abc-library/monge.cpp
*/
#ifndef KATU2OU_CONVEX_SMAWK_CPP
#define KATU2OU_CONVEX_SMAWK_CPP

#include <functional>
#include <numeric>
#include <vector>

template<class Cost,class Compare=std::less<>>
std::vector<int> smawk(int n,int m,Cost cost,Compare cmp={}) {
    std::vector<int> ans(n,-1);
    if (!n || !m) return ans;
    std::vector<int> rows(n),cols(m);
    std::iota(rows.begin(),rows.end(),0);
    std::iota(cols.begin(),cols.end(),0);
    auto better=[&](int i,int a,int b){ return cmp(cost(i,a),cost(i,b)); };
    auto rec=[&](auto&& self,const std::vector<int>& rs,const std::vector<int>& cs)->void {
        if (rs.empty()) return;
        std::vector<int> keep,odd;
        for (int c:cs) {
            while (!keep.empty() && better(rs[keep.size()-1],c,keep.back())) keep.pop_back();
            if (keep.size()<rs.size()) keep.push_back(c);
        }
        for (int i=1;i<int(rs.size());i+=2) odd.push_back(rs[i]);
        self(self,odd,keep);
        int l=0;
        for (int i=0;i<int(rs.size());i+=2) {
            int stop=i+1<int(rs.size()) ? ans[rs[i+1]] : keep.back();
            int best=keep[l];
            while (keep[l]!=stop) {
                ++l;
                if (better(rs[i],keep[l],best)) best=keep[l];
            }
            ans[rs[i]]=best;
        }
    };
    rec(rec,rows,cols);
    return ans;
}

#endif
