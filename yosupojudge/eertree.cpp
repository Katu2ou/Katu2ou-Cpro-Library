/*
  <Eertree>
    回文木を構築し，異なる回文部分文字列を初出の右端順に管理する．
    Eertree::append(c) は英小文字を右に追加し，最長の接尾回文の頂点番号を返す．
    内部の 0,1 は長さ −1,0 の根．問題の番号へは 1 を引く．全体で O(26N) 時間・領域．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/eertree

    [関数の引数と返り値]
      main() → int  回文木の親・接尾辞リンクと各接頭辞の最長回文接尾辞の番号を出力する．正常終了時は 0．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．

    Eertree
      Eertree(int n = 0)  長さ n の文字列を扱うための 2 つの根を作る．
      append(char c) → int  末尾に c を加え，最長回文接尾辞の節点番号を返す．
      extend(int v)（append 内） → int  節点 v の回文を文字 c で延長できるまで接尾辞リンクをたどった節点．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T>
void print_vec(const vector<T>& a) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}
struct Eertree {
    struct Node {
        int len, parent, link;
        array<int, 26> next{};
    };
    vector<Node> nodes;
    int last = 1;
    string text;
    explicit Eertree(int n = 0) {
        nodes.reserve(n + 2);
        nodes.push_back({-1, 0, 0});
        nodes.push_back({0, 0, 0});
    }
    int append(char c) {
        int i = text.size(), x = c - 'a';
        text += c;
        auto extend = [&](int v) {
            while (i <= nodes[v].len || text[i - 1 - nodes[v].len] != c) v = nodes[v].link;
            return v;
        };
        int v = extend(last);
        if (!nodes[v].next[x]) {
            int link = v == 0 ? 1 : nodes[extend(nodes[v].link)].next[x];
            nodes[v].next[x] = nodes.size();
            nodes.push_back({nodes[v].len + 2, v, link});
        }
        return last = nodes[v].next[x];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    Eertree et(s.size());
    vector<int> last;
    for (char c : s) last.push_back(et.append(c) - 1);
    cout << et.nodes.size() - 2 << '\n';
    for (int i = 2; i < (int)et.nodes.size(); i++)
        cout << et.nodes[i].parent - 1 << ' ' << et.nodes[i].link - 1 << '\n';
    print_vec(last);
}
