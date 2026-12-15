/*
  <Rooted Tree Isomorphism Classification>
    根付き木の各部分木を，子の同型類番号の多重集合で同定する．
    葉から順にソート済みの列を辞書で番号付けし，同型類の総数と各頂点の番号を返す．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification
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
pair<int, vector<int>> classify(const vector<vector<int>>& children) {
    vector<int> order{0};
    for (int i = 0; i < (int)order.size(); i++)
        for (int v : children[order[i]]) order.push_back(v);
    vector<int> id(children.size());
    map<vector<int>, int> ids;
    reverse(order.begin(), order.end());
    for (int v : order) {
        vector<int> a;
        for (int w : children[v]) a.push_back(id[w]);
        sort(a.begin(), a.end());
        id[v] = ids.emplace(move(a), int(ids.size())).first->second;
    }
    return {ids.size(), id};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> g(n);
    for (int i = 1; i < n; i++) {
        int p;
        cin >> p;
        g[p].push_back(i);
    }
    auto [k, ans] = classify(g);
    cout << k << '\n';
    print_vec(ans);
}
