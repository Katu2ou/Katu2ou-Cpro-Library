/*
<Suffix Automaton / 接尾辞オートマトン>
    - 文字列 s の部分文字列を，出現終了位置の集合が同じものごとにまとめたオートマトン．
      根から遷移をたどると全ての部分文字列を読める．部分文字列の判定，出現回数，ゲーム DP に使える．
    - 文字は 1 バイト単位で扱う．以下，n は現在の s の長さ，m は検索文字列 t の長さ．
      計算量は文字集合を 256 種類に固定し，1 状態の遷移表の検索・コピーを O(1) とした場合．

[できること]
        - SuffixAutomaton(const string& s = {})
            s の各文字を左から追加して構築する．引数なしでは根 0 のみ．
            時間・空間 O(n+1)．

        - void extend(unsigned char c)
            現在の文字列の末尾に 1 文字 c を追加する．既存の部分文字列の状態が分割される場合がある．
            追加後に使う出現回数表や検索語の終点は改めて求める．償却 O(1)．

        - int next(int v, unsigned char c) const
            有効な状態番号 v から c で進んだ先の番号を返す．遷移がなければ -1．
            -1 を次の呼び出しに渡さないこと．計算量 O(1)．

        - int find(const string& t) const
            根から t を読んだ終点の状態番号を返す．出現しなければ -1，空文字なら 0．
            文字列中の開始位置を表す番号ではない．計算量 O(m+1)．

        - bool contains(const string& t) const
            t が s の連続する部分文字列なら true．空文字も含む．計算量 O(m+1)．

        - long long distinct() const
            空文字を除く，相異なる部分文字列の総数を返す．重複出現は 1 種類にまとめる．計算量 O(1)．

        - vector<int> occurrences() const
            状態番号ごとの出現回数を返す．v=find(t) が 0 以上なら，戻り値の v 番目が t の出現回数．
            重複・重なりを含み，空文字は n+1 回．時間・追加空間 O(n+1)．同じ s への多数の質問で共有できる．

        - int lcs_length(const string& t) const
            s と t の両方に連続して出現する最長の文字列の長さを返す．共通の文字がなければ 0．
            部分列のように文字を飛ばすことはできない．計算量 O(m+1)．

    [構造]
        - vector<State> states
            states[v].len は状態 v に対応する最長文字列の長さ．link は接尾辞リンクで，根のみ -1．
            根以外の v が担当する長さは states[link].len+1 から states[v].len まで．
        - map<unsigned char,int> go，bool prefix
            go は文字から遷移先番号への対応．遷移先では len が必ず増える．
            prefix は 1 文字追加時に作った接頭辞の終点で true，根と分割用の複製状態で false．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            SuffixAutomaton sa("aba");
            assert(sa.distinct() == 5);  // a, b, ab, ba, aba
            sa.extend('b');
            auto occ = sa.occurrences();
            int v = sa.find("ab");
            assert(v >= 0 && occ[v] == 2);
            assert(!sa.contains("aa"));
            assert(sa.lcs_length("xbcaba") == 3);  // aba
        }

    [検証]  tests/abc-library/string.cpp
*/
#ifndef KATU2OU_STRING_SUFFIX_AUTOMATON_CPP
#define KATU2OU_STRING_SUFFIX_AUTOMATON_CPP

#include <algorithm>
#include <map>
#include <string>
#include <vector>

struct SuffixAutomaton {
    struct State {
        int len=0,link=-1;
        std::map<unsigned char,int> go;
        bool prefix=false;
    };
    std::vector<State> states{1};
private:
    int last=0;
    long long total=0;
public:
    explicit SuffixAutomaton(const std::string& s={}) {
        states.reserve(2*s.size()+1);
        for (char c:s) extend(c);
    }
    int next(int v,unsigned char c) const {
        auto it=states[v].go.find(c);
        return it==states[v].go.end() ? -1 : it->second;
    }
    void extend(unsigned char c) {
        int p=last, cur=int(states.size());
        states.push_back({states[p].len+1,0,{},true});
        while (p>=0 && next(p,c)<0) {
            states[p].go[c]=cur;
            p=states[p].link;
        }
        if (p>=0) {
            int q=next(p,c);
            if (states[q].len==states[p].len+1) states[cur].link=q;
            else {
                int clone=int(states.size());
                states.push_back(states[q]);
                states[clone].len=states[p].len+1;
                states[clone].prefix=false;
                while (p>=0 && next(p,c)==q) {
                    states[p].go[c]=clone;
                    p=states[p].link;
                }
                states[q].link=states[cur].link=clone;
            }
        }
        last=cur;
        total+=states[cur].len-states[states[cur].link].len;
    }
    int find(const std::string& s) const {
        int v=0;
        for (char c:s) if ((v=next(v,c))<0) break;
        return v;
    }
    bool contains(const std::string& s) const { return find(s)>=0; }
    long long distinct() const { return total; }
    std::vector<int> occurrences() const {
        std::vector<int> freq(states[last].len+1),order(states.size()),occ(states.size());
        for (const auto& s:states) ++freq[s.len];
        for (int i=1;i<int(freq.size());++i) freq[i]+=freq[i-1];
        for (int i=0;i<int(states.size());++i) {
            order[--freq[states[i].len]]=i;
            occ[i]=states[i].prefix;
        }
        for (int i=int(order.size())-1;i>0;--i) {
            int v=order[i];
            occ[states[v].link]+=occ[v];
        }
        ++occ[0];
        return occ;
    }
    int lcs_length(const std::string& t) const {
        int v=0,len=0,ans=0;
        for (char c:t) {
            while (v && next(v,c)<0) {
                v=states[v].link;
                len=states[v].len;
            }
            int u=next(v,c);
            if (u<0) continue;
            v=u;
            ans=std::max(ans,++len);
        }
        return ans;
    }
};

#endif
