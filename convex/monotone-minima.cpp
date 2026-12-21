/*
<Monotone Minima / 各行の最小値の位置を求める分割統治>
    - n 行 m 列の行列について，最小値を取る最も左の列番号を各行で求める．
      最左最小列を p[i] として，p[0] <= p[1] <= ... <= p[n-1] が成り立つ場合に使える．
    - 行列全体を保存する必要はない．添字から値を計算する関数を渡せばよい．

[できること]
        - vector<int> monotone_minima(int n, int m, Cost cost, Compare cmp = {})
            n は行数，m は列数で，ともに非負．行と列は 0 始まり．
            返り値は長さ n の列 p．第 i 行の最適値は cost(i,p[i]) で取得する．
            同値なら最左列を選ぶ．n=0 なら空配列，m=0 なら全要素 -1 を返す．
            評価・比較が O(1) のとき時間 O(n+m log(n+1)+1)，出力を含めて空間 O(n+1)．

    [引数として渡す関数]
        - 値型 cost(int i, int j)
            0 <= i < n，0 <= j < m の行列要素を返す．実配列なら a[i][j] を返せばよい．
            同じ要素が何度も呼ばれる可能性があるので，呼び出し順に依存させない．
        - bool cmp(値型 a, 値型 b)
            a の方が b より良いときだけ true．既定の std::less<> は最小化．
            std::greater<> で最大化する場合は，最左最大列が行番号とともに広義単調増加することが必要．

    [構造]
        - 中央行の最適列 j を調べ，上側の行は j 以下，下側の行は j 以上だけを再帰的に探索する．
            行列全体での単調性を仮定する．条件を検査する処理はないため，適用前に確認すること．
        - どの部分行列でも同じ単調性が成り立つなら，smawk.cpp で評価回数を O(n+m) にできる．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            vector<vector<int>> a{{1,1,9},{8,2,2},{5,4,0}};
            auto cost = [&](int i,int j) { return a[i][j]; };
            auto p = monotone_minima(3,3,cost);
            assert((p == vector<int>{0,1,2}));
            assert(cost(1,p[1]) == 2);  // 最小値 2 は列 1 と 2 にあるので列 1
        }

    [検証]  tests/abc-library/monge.cpp
*/
#ifndef KATU2OU_CONVEX_MONOTONE_MINIMA_CPP
#define KATU2OU_CONVEX_MONOTONE_MINIMA_CPP

#include <functional>
#include <vector>

template<class Cost,class Compare=std::less<>>
std::vector<int> monotone_minima(int n,int m,Cost cost,Compare cmp={}) {
    std::vector<int> ans(n,-1);
    if (!m) return ans;
    auto rec=[&](auto&& self,int l,int r,int a,int b)->void {
        if (l>=r) return;
        int i=l+(r-l)/2,best=a;
        for (int j=a+1;j<b;++j) if (cmp(cost(i,j),cost(i,best))) best=j;
        ans[i]=best;
        self(self,l,i,a,best+1);
        self(self,i+1,r,best,b);
    };
    rec(rec,0,n,0,m);
    return ans;
}

#endif
