/*
<Aho–Corasick 法 / 複数パターン検索>
    - 複数の文字列を登録しておき，テキストを左から 1 回走査して各登録語の出現回数を求める．
      1 文字ずつの状態遷移も使えるため，禁止語を含まない文字列の数え上げなどにも利用できる．
    - AhoCorasick<Sigma,First> は First から始まる連続した Sigma 種類のバイトを扱う．
      既定の AhoCorasick<> は 'a'〜'z'．数字なら AhoCorasick<10,'0'> とする．
      登録語とテキストの全ての文字をこの範囲に収める．文字列内の位置はバイト単位．

[できること]
        ※ add を必要な回数呼び，build を 1 回だけ呼んでから検索する．各種番号は 0 始まり．
        - AhoCorasick()
            空文字に対応する根（状態番号 0）だけを持つ Trie を作る．計算量 O(Sigma)．

        - int add(const string& s)
            パターン s を登録して，登録順に ID を返す．同一の文字列も登録するごとに別 ID を持つ．
            空文字も登録できる．build 後の追加は不可．新規状態数を d として償却 O(1+|s|+Sigma*d)．

        - void build()
            全状態の失敗リンクと 1 文字遷移を確定する．登録後に 1 回だけ実行する．
            状態数 V，登録数 k として時間 O(Sigma*V)，全体の空間 O(Sigma*V+k)．

        - int size() const
            根を含む状態数を返す．登録語の個数は重複により状態数と異なる．計算量 O(1)．

        - int state(int id) const
            登録番号 id の語を根から読んだときの終点の状態番号を返す．重複語は同じ終点になる．計算量 O(1)．

        - int parent(int v) const
            Trie 上で末尾の 1 文字を外した親の番号を返す．根の場合は -1．計算量 O(1)．

        - int link(int v) const
            v の文字列の真の接尾辞のうち，Trie に存在する最長のものの状態番号を返す．
            根の失敗リンクは 0．build 後に使う．計算量 O(1)．

        - int next(int v, char c) const
            状態 v で 1 文字 c を読んだ後の状態番号を返す．接尾辞のうち Trie 上で最長のものを保持する．
            最初は v=0 とし，文字ごとに v=ac.next(v,c) と更新する．計算量 O(1)．

        - bool is_terminal(int v) const
            今までに読んだ文字列の末尾で 1 個以上の登録語が一致するなら true．
            失敗リンクをたどって見つかる語も含む．空文字の登録があれば常に true．計算量 O(1)．

        - vector<int> match(int v) const
            その位置を末尾として一致する全ての登録 ID を，長い語から順に返す．
            同じ語の ID は登録順．一致数を z として計算量 O(1+z)．

        - vector<long long> count(const string& text) const
            各登録語の text 内での出現回数を ID 順に返す．重なる出現も別に数える．
            空文字は |text|+1 回．計算量 O(|text|+V+k) 時間，追加空間 O(V+k)．

    [構造]
        - 各節点に Trie の親，失敗リンク，次に一致する短い語へのリンク，遷移表，登録 ID 列を持つ．
            count は Trie の幅優先探索の逆順に，状態 v の訪問回数を link(v) に加える．
            例えば "ab" と "b" を登録すると，"ab" の親は "a" で，失敗リンクの行き先は "b" になる．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            AhoCorasick<> ac;
            int a = ac.add("a");
            int aa = ac.add("aa");
            ac.build();
            int v = ac.next(ac.next(0,'a'),'a');
            assert(v == ac.state(aa) && ac.link(v) == ac.state(a));
            assert((ac.match(v) == vector<int>{aa,a}));
            auto cnt = ac.count("aaa");
            assert(cnt[a] == 3 && cnt[aa] == 2);
        }

    [検証]  tests/abc-library/string.cpp
*/
#ifndef KATU2OU_STRING_AHO_CORASICK_CPP
#define KATU2OU_STRING_AHO_CORASICK_CPP

#include <array>
#include <cassert>
#include <string>
#include <vector>

template<int Sigma=26,int First='a'>
class AhoCorasick {
    struct Node {
        std::array<int,Sigma> go{};
        int fail=0,dict=-1,parent=-1;
        std::vector<int> ids;
    };
    std::vector<Node> nodes{1};
    std::vector<int> ends,order;
    bool built=false;
    static int index(unsigned char c) {
        int x=int(c)-First;
        assert(0<=x && x<Sigma);
        return x;
    }
public:
    int size() const { return int(nodes.size()); }
    int state(int id) const { return ends[id]; }
    int parent(int v) const { return nodes[v].parent; }
    int link(int v) const { assert(built); return nodes[v].fail; }
    int add(const std::string& s) {
        assert(!built);
        int v=0;
        for (char c:s) {
            int x=index(c);
            if (!nodes[v].go[x]) {
                nodes[v].go[x]=size();
                nodes.emplace_back();
                nodes.back().parent=v;
            }
            v=nodes[v].go[x];
        }
        int id=int(ends.size());
        ends.push_back(v);
        nodes[v].ids.push_back(id);
        return id;
    }
    void build() {
        assert(!built);
        built=true;
        order.push_back(0);
        for (int i=0;i<int(order.size());++i) {
            int v=order[i],f=nodes[v].fail;
            if (v) nodes[v].dict=nodes[f].ids.empty() ? nodes[f].dict : f;
            for (int c=0;c<Sigma;++c) {
                int u=nodes[v].go[c];
                if (u) {
                    nodes[u].fail=v ? nodes[f].go[c] : 0;
                    order.push_back(u);
                } else if (v) nodes[v].go[c]=nodes[f].go[c];
            }
        }
    }
    int next(int v,char c) const { assert(built); return nodes[v].go[index(c)]; }
    bool is_terminal(int v) const {
        assert(built);
        return !nodes[v].ids.empty() || nodes[v].dict>=0;
    }
    std::vector<int> match(int v) const {
        assert(built);
        std::vector<int> ans;
        for (;v>=0;v=nodes[v].dict)
            ans.insert(ans.end(),nodes[v].ids.begin(),nodes[v].ids.end());
        return ans;
    }
    std::vector<long long> count(const std::string& text) const {
        assert(built);
        std::vector<long long> hits(size()),ans;
        int v=0;
        hits[0]=1;
        for (char c:text) { v=next(v,c); ++hits[v]; }
        for (int i=size()-1;i>0;--i) hits[link(order[i])]+=hits[order[i]];
        for (int u:ends) ans.push_back(hits[u]);
        return ans;
    }
};

#endif
