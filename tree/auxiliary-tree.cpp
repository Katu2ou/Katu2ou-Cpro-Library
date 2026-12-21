/*
<Auxiliary Tree / Virtual Tree（補助木）>
    - 元の木から指定頂点と，それらの最小共通祖先（LCA）だけを残した木を作る．
      間にある頂点を省略し，圧縮した各辺に元の木での距離を記録する．
    - 同じ色の頂点間の距離を合計する場合など，頂点の一部だけに注目して木 DP を行うときに使う．

[できること]
        - LevelAncestor(const vector<vector<int>>& g, int r = 0)
            根が 0 なら LevelAncestor t(g);，根が r なら LevelAncestor t(g,r); として 1 回だけ構築する．
            level-ancestor.cpp が自動で読み込まれる．
            g は長さ n の vector<vector<int>>．無向辺 {u,v} ごとに g[u] に v，g[v] に u を入れる．
            頂点番号は 0 始まり．n >= 1 の連結な木を渡す．計算量 O(n) 時間・空間．

        - AuxiliaryTree auxiliary_tree(const LevelAncestor& t, vector<int> vs)
            t は元の木の前処理結果．HeavyLightDecomposition も渡せる．
            vs は残したい元の頂点番号だけを並べた配列．例として頂点 3,4,5 を選ぶなら {3,4,5} を渡す．
            ソート，重複除去，必要な LCA の追加は関数内で行う．呼び出し側の配列は変わらない．
            元の根は指定点または必要な LCA である場合だけ残る．vs が空なら返り値の全配列も空．
            k = vs.size() として O(1 + k log(k+1) + k log(n+1)) 時間，追加空間 O(k+1)．

    [構造]  戻り値を a，圧縮後の頂点数を m = a.vertex.size() とする
        ※ 次の 4 配列は全て長さ m．添字 i は圧縮後の番号 0,...,m-1．
        - vector<int> vertex
            a.vertex[i] は i に対応する元の頂点番号．元の木の DFS 順に並ぶ．
        - vector<int> parent
            a.parent[i] は圧縮後の親番号．根は i=0 で，a.parent[0] は -1．
            i > 0 の親の元の番号は a.vertex[a.parent[i]] で取得する．
        - vector<int> length
            a.length[i] は圧縮後の親までに通る元の木の辺数．根では 0．
        - vector<bool> marked
            a.vertex[i] が入力 vs に含まれていれば true．LCA としてのみ追加された頂点は false．
        - 使い方
            指定した相異なる頂点数が s > 0 なら m <= 2s-1．i > 0 では parent[i] < i が成立する．
            i=m-1,...,1 と降順に処理すれば，隣接リストを作らずに子から親へ集計できる．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            // 元の無向辺は (0,1), (0,2), (1,5), (2,3), (2,4)．
            vector<vector<int>> g{{1,2}, {0,5}, {0,3,4}, {2}, {2}, {1}};
            LevelAncestor t(g);
            vector<int> vs{3,4,5};
            auto a = auxiliary_tree(t,vs);
            // vertex = {0,2,3,4,5}      parent = {-1,0,1,1,0}
            // length = {0,1,1,1,2}      marked = {false,false,true,true,true}
            int m = int(a.vertex.size());
            vector<long long> cnt(m);
            for (int i=0;i<m;++i) cnt[i] = a.marked[i];
            long long k = count(a.marked.begin(),a.marked.end(),true), sum = 0;
            for (int i=m-1;i>0;--i) {
                sum += cnt[i]*(k-cnt[i])*a.length[i];
                cnt[a.parent[i]] += cnt[i];
            }
            assert(sum == 10);  // dist(3,4) + dist(3,5) + dist(4,5) = 2+4+4
        }

    [検証]  tests/abc-library/tree.cpp
*/
#ifndef KATU2OU_TREE_AUXILIARY_TREE_CPP
#define KATU2OU_TREE_AUXILIARY_TREE_CPP

#include "level-ancestor.cpp"

struct AuxiliaryTree {
    std::vector<int> vertex, parent, length;
    std::vector<bool> marked;
};
inline AuxiliaryTree auxiliary_tree(const LevelAncestor& t, std::vector<int> vs) {
    auto cmp = [&](int a,int b){ return t.in[a]<t.in[b]; };
    std::sort(vs.begin(),vs.end(),cmp);
    vs.erase(std::unique(vs.begin(),vs.end()),vs.end());
    AuxiliaryTree a;
    a.vertex=vs;
    for (int i=1; i<int(vs.size()); ++i) a.vertex.push_back(t.lca(vs[i-1],vs[i]));
    auto& v=a.vertex;
    std::sort(v.begin(),v.end(),cmp);
    v.erase(std::unique(v.begin(),v.end()),v.end());
    std::vector<int> stack;
    int j=0;
    for (int i=0; i<int(v.size()); ++i) {
        bool take=j<int(vs.size()) && v[i]==vs[j];
        j+=take;
        a.marked.push_back(take);
        while (!stack.empty() && !t.is_ancestor(v[stack.back()],v[i])) stack.pop_back();
        int p=stack.empty() ? -1 : stack.back();
        a.parent.push_back(p);
        a.length.push_back(p<0 ? 0 : t.depth[v[i]]-t.depth[v[p]]);
        stack.push_back(i);
    }
    return a;
}

#endif
