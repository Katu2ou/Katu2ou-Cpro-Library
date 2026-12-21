/*
<DSU on Tree / Sack>
    - 全ての頂点 v について，v を根とする部分木の情報を 1 つの集計用データ構造で求める．
      頂点を 1 個追加・削除できれば，部分木内の色の種類数や最頻値などを集計できる．

[できること]
        - void dsu_on_tree(const LevelAncestor& t, Add add, Erase erase, Answer answer)
            t は空でない無向木の隣接リスト g から LevelAncestor t(g,root) で前処理したもの．
            root の既定値は 0．HeavyLightDecomposition も渡せる．level-ancestor.cpp を読み込む．
            集計対象を空にして呼び出す．終了時も空に戻る．結果は answer から外部の配列に保存する．
            頂点数を n として，add と erase は合計 O(n log(n+1)) 回，answer は n 回．
            各操作が O(1) なら時間 O(n log(n+1))，追加空間 O(n)．

    [引数として渡す関数]
        ※ 3 関数に渡される v は全て元の頂点番号（0 始まり）．返り値は使わない．
        - void add(int v)
            頂点 v を 1 個集計対象に加える．例えば色 color[v] の頻度を 1 増やす．
        - void erase(int v)
            現在集計中の頂点 v を除く．同じ色の別の頂点の寄与は残す．
        - void answer(int v)
            v 自身と全ての子孫を含み，それ以外を含まない状態で 1 回だけ呼ばれる．
            処理順は頂点番号順とは限らないので ans[v] に保存する．集計状態は変更しない．

    [構造]
        - 各頂点では，軽い子の部分木を処理するたびに集計を消し，重い子の集計だけを残す．
            そこに軽い子の部分木と v を加えて answer(v) を呼ぶ．探索はスタックで行う．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            vector<vector<int>> g{{1,2}, {0,3}, {0}, {1}};
            LevelAncestor t(g);
            vector<int> color{0,1,0,2}, freq(3), ans(4);
            int kinds = 0;
            dsu_on_tree(t,
                [&](int v) { if (++freq[color[v]] == 1) ++kinds; },
                [&](int v) { if (--freq[color[v]] == 0) --kinds; },
                [&](int v) { ans[v] = kinds; }
            );
            assert((ans == vector<int>{3,2,1,1}));
            assert(kinds == 0);
        }

    [検証]  tests/abc-library/tree.cpp
*/
#ifndef KATU2OU_TREE_DSU_ON_TREE_CPP
#define KATU2OU_TREE_DSU_ON_TREE_CPP

#include "level-ancestor.cpp"

template<class Add, class Erase, class Answer>
void dsu_on_tree(const LevelAncestor& t, Add add, Erase erase, Answer answer) {
    struct Event { int v; bool finish; };
    std::vector<Event> todo{{t.root,false}};
    while (!todo.empty()) {
        auto [v,finish]=todo.back();
        todo.pop_back();
        int h=t.heavy[v];
        int first=h<0 ? t.out[v] : t.out[h];
        if (!finish) {
            todo.push_back({v,true});
            if (h>=0) todo.push_back({h,false});
            for (int i=first; i<t.out[v]; i=t.out[t.order[i]])
                todo.push_back({t.order[i],false});
        } else {
            for (int i=first; i<t.out[v]; ++i) add(t.order[i]);
            add(v);
            answer(v);
            if (t.head[v]==v)
                for (int i=t.in[v]; i<t.out[v]; ++i) erase(t.order[i]);
        }
    }
}

#endif
