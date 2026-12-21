/*
<Mo on Tree / 木上の Mo>
    - 木のパスについて，頂点や辺の集合を少しずつ更新しながら複数の質問をまとめて処理する．
      出現頻度や色の種類数のように，追加・削除の順序によらない集計に使う．
    - すべての質問を登録してから run を呼ぶ．処理中に木や頂点の値を変更しない．

[できること]
        - MoOnTree(const LevelAncestor& tree)
            n 頂点の無向木の隣接リスト g から LevelAncestor t(g,root) を作り，MoOnTree mo(t) とする．
            頂点は 0 始まり．root の既定値は 0．HeavyLightDecomposition も渡せる．
            tree への参照を保持するため，一時オブジェクトを渡さず，mo の使用中は tree を生存させる．
            計算量 O(n) 時間・空間．level-ancestor.cpp を読み込む．

        - int add_query(int u, int v, bool edge = false)
            u から v への単純パスを登録し，登録順で 0 始まりの質問番号を返す．
            edge=false は両端を含む頂点列．edge=true は各辺を深い側の頂点で表し，LCA の位置を除く．
            u == v のとき，頂点は u だけ，辺は空．計算量は償却 O(log(n+1))．

        - void run(Add add, Erase erase, Answer answer) const
            登録済みの全質問を並べ替えて処理する．空の状態から開始し，最後に空に戻す．
            add(v) は頂点番号 v を追加，erase(v) は v を削除する．辺の質問では v は親辺を表す．
            answer(id) はそのパスの集合が揃った時点で呼ばれる．結果は登録番号 id に対応する位置に保存する．
            3 関数の返り値は使わない．質問は消えないため，再度 run すると全件を再処理する．
            q 件ならソート O(q log(q+1))，追加・削除 O(n√q+q) 回，回答 q 回，空間 O(n+q)．

    [構造]
        - DFS の入場・退場を並べた長さ 2n の列で区間を動かす．
            区間内に奇数回現れる頂点だけを集計し，必要なら回答の前後で LCA を追加・削除する．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            vector<vector<int>> g{{1,2}, {0,3}, {0}, {1}};
            LevelAncestor t(g);
            MoOnTree mo(t);
            int q0 = mo.add_query(3,2);       // 頂点 3,1,0,2
            int q1 = mo.add_query(3,2,true);  // 辺の深い側 3,1,2
            vector<int> value{10,20,30,40}, ans(2);
            int sum = 0;
            mo.run([&](int v) { sum += value[v]; },
                   [&](int v) { sum -= value[v]; },
                   [&](int id) { ans[id] = sum; });
            assert(ans[q0] == 100 && ans[q1] == 90);
        }

    [検証]  tests/abc-library/tree.cpp
*/
#ifndef KATU2OU_TREE_MO_ON_TREE_CPP
#define KATU2OU_TREE_MO_ON_TREE_CPP

#include "level-ancestor.cpp"
#include <cmath>

class MoOnTree {
    struct Query { int l,r,extra,id; };
    const LevelAncestor& t;
    std::vector<int> tour;
    std::vector<Query> qs;
    int enter(int v) const { return 2*t.in[v]-t.depth[v]; }
    int leave(int v) const { return 2*t.out[v]-t.depth[v]-1; }
public:
    explicit MoOnTree(const LevelAncestor& tree) : t(tree), tour(2*t.order.size()) {
        for (int v:t.order) tour[enter(v)]=tour[leave(v)]=v;
    }
    int add_query(int u,int v,bool edge=false) {
        if (t.in[u]>t.in[v]) std::swap(u,v);
        int a=t.lca(u,v), id=int(qs.size());
        if (u==a) qs.push_back({enter(u)+edge,enter(v)+1,-1,id});
        else qs.push_back({leave(u),enter(v)+1,edge ? -1 : a,id});
        return id;
    }
    template<class Add,class Erase,class Answer>
    void run(Add add,Erase erase,Answer answer) const {
        if (qs.empty()) return;
        int width=std::max(1,int(tour.size()/std::sqrt(double(qs.size()))));
        auto sorted=qs;
        std::sort(sorted.begin(),sorted.end(),[&](Query a,Query b) {
            int x=a.l/width, y=b.l/width;
            if (x!=y) return x<y;
            return x%2 ? a.r>b.r : a.r<b.r;
        });
        std::vector<bool> active(t.order.size());
        auto toggle=[&](int v){
            if (active[v]) erase(v);
            else add(v);
            active[v]=!active[v];
        };
        int l=0,r=0;
        for (auto q:sorted) {
            while (l>q.l) toggle(tour[--l]);
            while (r<q.r) toggle(tour[r++]);
            while (l<q.l) toggle(tour[l++]);
            while (r>q.r) toggle(tour[--r]);
            if (q.extra>=0) toggle(q.extra);
            answer(q.id);
            if (q.extra>=0) toggle(q.extra);
        }
        while (l<r) toggle(tour[l++]);
    }
};

#endif
