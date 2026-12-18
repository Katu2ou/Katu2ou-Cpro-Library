/*
  <Enumerable DSU | 集合の併合と要素の列挙>
    Union-Find の各成分を巡回リストでも管理する．併合の際に 2 頂点の後続を交換し，
    全頂点を走査せずに指定した成分だけを列挙できる．

    [使い方]
      EnumerableDSU uf(n);  0,...,n-1 を 1 要素ずつの集合に分けて初期化する．
      uf.unite(x,y) は異なる集合を併合して true を返す．同じ集合なら変更せず false．
      uf.leader(x) は代表元，uf.size(x) は集合の大きさ，uf.same(x,y) は同じ集合かを返す．
      uf.get(x) は x から巡回順に各要素を一度ずつ含む vector<int> を返す．昇順の保証はない．

    [使用例]
      EnumerableDSU uf(4);
      uf.unite(1, 3);
      auto members = uf.get(3);     // {3, 1}
      bool changed = uf.unite(3, 1);  // false

    [計算量・制約]
      初期化・空間は O(n)．get は返す要素数 k に対して O(k) 時間・出力領域．
      それ以外の操作はサイズ併合と経路圧縮により償却 O(α(n))．

    [参照] https://noshi91.hatenablog.com/entry/2019/07/19/180606
    [作成] ChatGPT 5.5 Plus
*/

struct EnumerableDSU {
    int n;
    vector<int> par, siz;
    vector<int> nxt;

    EnumerableDSU(int n) : n(n), par(n), siz(n, 1), nxt(n) {
        iota(par.begin(), par.end(), 0);
        iota(nxt.begin(), nxt.end(), 0);
    }

    int leader(int x) {
        if (par[x] == x) return x;
        return par[x] = leader(par[x]);
    }

    bool same(int x, int y) {
        return leader(x) == leader(y);
    }

    int size(int x) {
        return siz[leader(x)];
    }

    // x を含む集合と y を含む集合を併合する
    // ただし，x, y が同じ集合にある場合は呼んではいけない
    bool unite(int x, int y) {
        int rx = leader(x);
        int ry = leader(y);

        if (rx == ry) {
            // 同じ集合に対して呼ぶと巡回リストが壊れるので false を返す
            return false;
        }

        // 巡回リストの併合
        swap(nxt[x], nxt[y]);

        // DSU の併合
        if (siz[rx] < siz[ry]) swap(rx, ry);
        par[ry] = rx;
        siz[rx] += siz[ry];

        return true;
    }

    // x と同じ集合の要素をすべて列挙する
    vector<int> get(int x) const {
        vector<int> res;
        int cur = x;
        do {
            res.push_back(cur);
            cur = nxt[cur];
        } while (cur != x);
        return res;
    }
};