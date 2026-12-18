/*
  <Euclidean MST>
    Delaunay 三角形分割の辺からユークリッド距離の最小全域木を選ぶ．
    候補辺を距離の二乗でソートし，Kruskal 法で閉路を作らない辺だけを残す．

    [利用方法]
    DelaunayTriangulation(A).getEdges() の返す端点対を dsu に渡す．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    連結判定には katu2ou の dsu を使用する．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/geo/euclidean_mst/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    使用ライブラリ  aclibrary-algo/dsu.cpp
    https://judge.yosupo.jp/problem/euclidean_mst

    [関数の引数と返り値]
      main() → int  ユークリッド最小全域木の端点対を出力する．正常終了時は 0．
      weight(pair<int, int> p)（main 内） → auto  端点番号の組 p が表す辺の長さの二乗．

    VecI2
      VecI2()  既定の初期状態を作る．
      VecI2(pair<Int, Int> _p)  入力した座標から二次元ベクトルを作る．
      VecI2(Int _x, Int _y)  入力した座標から二次元ベクトルを作る．
      norm() → Int2  ベクトルの長さの二乗．
      compareYX(VecI2 a, VecI2 b) → bool  y 座標，次に x 座標で a が b に先行するか．
      compareXY(VecI2 a, VecI2 b) → bool  x 座標，次に y 座標で a が b に先行するか．
      operator+= / operator-=(VecI2 r) → VecI2&  左辺を更新してその参照を返す．
      operator*=(Int r) → VecI2&  左辺を更新してその参照を返す．
      operator+ / operator-(VecI2 r) → VecI2  座標ごとに和・差を取ったベクトル．
      operator*(Int r) → VecI2  スカラー倍または 2 ベクトルの内積．
      operator-() → VecI2  符号を反転した値．
      operator*(VecI2 r) → Int2  スカラー倍または 2 ベクトルの内積．
      operator^(VecI2 r) → Int2  2 ベクトルの外積．
      operator< / operator== / operator!=(VecI2 r) → bool  左右の値を比較した真偽値．

    CsrArray::ListRange
      begin() → iterator  先頭を指すイテレータ．
      end() → iterator  末尾の次を指すイテレータ．
      size() → int  要素数．
      operator[](int i) → Elem&  指定位置の要素．

    CsrArray::ConstListRange
      begin() → iterator  先頭を指すイテレータ．
      end() → iterator  末尾の次を指すイテレータ．
      size() → int  要素数．
      operator[](int i) → const Elem&  指定位置の要素．

    CsrArray
      CsrArray()  既定の初期状態を作る．
      Construct(int n, vector<pair<int, Elem>> items) → CsrArray  行番号付き要素 items から作る n 行の圧縮配列．
      FromRaw(vector<Elem> list, vector<int> pos) → CsrArray  連結した要素 list と行境界 pos から作る圧縮配列．
      operator[](int u) → ListRange  指定行の要素をたどれる範囲．
      operator[](int u) → ConstListRange  指定行の要素をたどれる範囲．
      size() → int  行数．
      fullSize() → int  全行の要素数の合計．

    DelaunayTriangulation
      isDinOABC(GPos2 a, GPos2 b, GPos2 c, GPos2 d) → int  向きのそろった 3 点 a,b,c の外接円の内部に d があるか．
      getOpenAddress() → int  使用可能な半辺の番号．
      newEdge(int u, int v) → pair<int, int>  u,v を結ぶ互いに逆向きの半辺番号の組．
      eraseSingleEdge(int e) → void  半辺 e のみを取り除く．
      eraseEdgeBidirectional(int e) → void  e と逆向きの半辺を取り除く．
      insertCcwAfter(int e, int x) → void  e の反時計回りの次に x を挿入する．
      insertCwAfter(int e, int x) → void  e の時計回りの次に x を挿入する．
      isCcw(int a, int b, int c) → int  a,b,c の順が反時計回りか．
      goNext(int, int ea) → pair<int, int>  半辺 ea から境界上を次または前へ移った (頂点, 半辺)．
      goPrev(int, int ea) → pair<int, int>  半辺 ea から境界上を次または前へ移った (頂点, 半辺)．
      goBottom(int a, int ea, int b, int eb) → tuple<int, int, int, int>
        左右の境界をたどって見つけた下側共通接線の両端と半辺．
      getMaximum(int a, int ea, bool toMin) → pair<int, int>  toMin に応じて探索した極端点と半辺．
      isDinOABC(int a, int b, int c, int d) → bool  向きのそろった 3 点 a,b,c の外接円の内部に d があるか．
      dfs(int a, int ea, int b, int eb) → pair<int, int>  左右の分割をつないで得る境界情報．
      solveRange(int l, int r) → pair<int, int>  点の範囲 [l,r) を分割統治して得る境界情報．
      solve() → void  点を整列し三角形分割を構築して元の頂点番号へ戻す．
      DelaunayTriangulation()  既定の初期状態を作る．
      DelaunayTriangulation(vector<GPos2> x_points)  入力点 x_points に対する Delaunay 三角形分割を作る．
      getEdges() → vector<pair<int, int>>  Delaunay 三角形分割の辺を端点番号の組で並べた列．

    acl::dsu
      dsu()  既定の初期状態を作る．
      dsu(int n)  n 個の独立な集合を作る．
      merge(int a, int b) → int  a,b を含む集合を併合し代表を返す．
      same(int a, int b) → bool  a,b が同じ集合か．
      leader(int a) → int  a の属する集合の代表．探索した経路を圧縮する．
      size(int a) → int  a が属する集合の要素数．
      groups() → vector<vector<int>>  連結成分ごとの要素列．
*/

#include <utility>
#include <vector>
#include <tuple>
#include <algorithm>

template <class Int = long long, class Int2 = long long>
struct VecI2 {
    Int x, y;
    VecI2() : x(0), y(0) {}
    VecI2(std::pair<Int, Int> _p) : x(std::move(_p.first)), y(std::move(_p.second)) {}
    VecI2(Int _x, Int _y) : x(std::move(_x)), y(std::move(_y)) {}
    VecI2& operator+=(VecI2 r) {
        x += r.x;
        y += r.y;
        return *this;
    }
    VecI2& operator-=(VecI2 r) {
        x -= r.x;
        y -= r.y;
        return *this;
    }
    VecI2& operator*=(Int r) {
        x *= r;
        y *= r;
        return *this;
    }
    VecI2 operator+(VecI2 r) const { return VecI2(x + r.x, y + r.y); }
    VecI2 operator-(VecI2 r) const { return VecI2(x - r.x, y - r.y); }
    VecI2 operator*(Int r) const { return VecI2(x * r, y * r); }
    VecI2 operator-() const { return VecI2(-x, -y); }
    Int2 operator*(VecI2 r) const { return Int2(x) * Int2(r.x) + Int2(y) * Int2(r.y); }
    Int2 operator^(VecI2 r) const { return Int2(x) * Int2(r.y) - Int2(y) * Int2(r.x); }
    bool operator<(VecI2 r) const { return x < r.x || (!(r.x < x) && y < r.y); }
    Int2 norm() const { return Int2(x) * Int2(x) + Int2(y) * Int2(y); }
    static bool compareYX(VecI2 a, VecI2 b) { return a.y < b.y || (!(b.y < a.y) && a.x < b.x); }
    static bool compareXY(VecI2 a, VecI2 b) { return a.x < b.x || (!(b.x < a.x) && a.y < b.y); }
    bool operator==(VecI2 r) const { return x == r.x && y == r.y; }
    bool operator!=(VecI2 r) const { return x != r.x || y != r.y; }
};

template <class Elem>
class CsrArray {
   public:
    struct ListRange {
        using iterator = typename std::vector<Elem>::iterator;
        iterator begi, endi;
        iterator begin() const { return begi; }
        iterator end() const { return endi; }
        int size() const { return (int)std::distance(begi, endi); }
        Elem& operator[](int i) const { return begi[i]; }
    };
    struct ConstListRange {
        using iterator = typename std::vector<Elem>::const_iterator;
        iterator begi, endi;
        iterator begin() const { return begi; }
        iterator end() const { return endi; }
        int size() const { return (int)std::distance(begi, endi); }
        const Elem& operator[](int i) const { return begi[i]; }
    };

   private:
    int m_n;
    std::vector<Elem> m_list;
    std::vector<int> m_pos;

   public:
    CsrArray() : m_n(0), m_list(), m_pos() {}
    static CsrArray Construct(int n, std::vector<std::pair<int, Elem>> items) {
        CsrArray res;
        res.m_n = n;
        std::vector<int> buf(n + 1, 0);
        for (auto& [u, v] : items) {
            ++buf[u];
        }
        for (int i = 1; i <= n; i++) buf[i] += buf[i - 1];
        res.m_list.resize(buf[n]);
        for (int i = (int)items.size() - 1; i >= 0; i--) {
            res.m_list[--buf[items[i].first]] = std::move(items[i].second);
        }
        res.m_pos = std::move(buf);
        return res;
    }
    static CsrArray FromRaw(std::vector<Elem> list, std::vector<int> pos) {
        CsrArray res;
        res.m_n = pos.size() - 1;
        res.m_list = std::move(list);
        res.m_pos = std::move(pos);
        return res;
    }
    ListRange operator[](int u) {
        return ListRange{m_list.begin() + m_pos[u], m_list.begin() + m_pos[u + 1]};
    }
    ConstListRange operator[](int u) const {
        return ConstListRange{m_list.begin() + m_pos[u], m_list.begin() + m_pos[u + 1]};
    }
    int size() const { return m_n; }
    int fullSize() const { return (int)m_list.size(); }
};

// Int3 must be able to handle the value range :
//  |x| <= | (any input - any input) ** 4 * 12 |

template <class Int = long long, class Int2 = long long, class Int3 = Int2>
class DelaunayTriangulation {
   public:
    using GPos2 = VecI2<Int, Int2>;

    struct Edge {
        int to;
        int ccw;
        int cw;
        int rev;
        bool enabled = false;
    };

   private:
    static int isDinOABC(GPos2 a, GPos2 b, GPos2 c, GPos2 d) {
        a = a - d;
        b = b - d;
        c = c - d;
        auto val = Int3(b ^ c) * Int3(a.norm()) + Int3(c ^ a) * Int3(b.norm()) +
                   Int3(a ^ b) * Int3(c.norm());
        return val > Int3(0) ? 1 : 0;
    }

    int getOpenAddress() {
        if (openAddress.empty()) {
            edges.push_back({});
            return (int)edges.size() - 1;
        }
        int res = openAddress.back();
        openAddress.pop_back();
        return res;
    }

    std::pair<int, int> newEdge(int u, int v) {
        int euv = getOpenAddress();
        int evu = getOpenAddress();
        edges[euv].ccw = edges[euv].cw = euv;
        edges[evu].ccw = edges[evu].cw = evu;
        edges[euv].to = v;
        edges[evu].to = u;
        edges[euv].rev = evu;
        edges[evu].rev = euv;
        edges[euv].enabled = true;
        edges[evu].enabled = true;
        return {euv, evu};
    }

    void eraseSingleEdge(int e) {
        int eccw = edges[e].ccw;
        int ecw = edges[e].cw;
        edges[eccw].cw = ecw;
        edges[ecw].ccw = eccw;
        edges[e].enabled = false;
    }

    void eraseEdgeBidirectional(int e) {
        int ex = edges[e].rev;
        eraseSingleEdge(e);
        eraseSingleEdge(ex);
        openAddress.push_back(e);
        openAddress.push_back(ex);
    }

    void insertCcwAfter(int e, int x) {
        int xccw = edges[x].ccw;
        edges[e].ccw = xccw;
        edges[xccw].cw = e;
        edges[e].cw = x;
        edges[x].ccw = e;
    }

    void insertCwAfter(int e, int x) {
        int xcw = edges[x].cw;
        edges[e].cw = xcw;
        edges[xcw].ccw = e;
        edges[e].ccw = x;
        edges[x].cw = e;
    }

    // move from ab to ac ... is this ccw?
    int isCcw(int a, int b, int c) const {
        auto ab = pos[b] - pos[a];
        auto ac = pos[c] - pos[a];
        auto cp = ab ^ ac;
        if (0 < cp) return 1;
        if (cp < 0) return -1;
        return 0;
    }

    std::pair<int, int> goNext(int, int ea) {
        int ap = edges[ea].to;
        int eap = edges[edges[ea].rev].ccw;
        return {ap, eap};
    }

    std::pair<int, int> goPrev(int, int ea) {
        int ap = edges[edges[ea].cw].to;
        int eap = edges[edges[ea].cw].rev;
        return {ap, eap};
    }

    std::tuple<int, int, int, int> goBottom(int a, int ea, int b, int eb) {
        while (true) {
            auto [ap, eap] = goPrev(a, ea);
            if (isCcw(b, a, ap) > 0) {
                std::tie(a, ea) = {ap, eap};
                continue;
            }
            auto [bp, ebp] = goNext(b, eb);
            if (isCcw(a, b, bp) < 0) {
                std::tie(b, eb) = {bp, ebp};
                continue;
            }
            break;
        }
        return {a, ea, b, eb};
    }

    std::pair<int, int> getMaximum(int a, int ea, bool toMin) {
        std::pair<int, int> ans = {a, ea};
        int p = a, ep = ea;
        do {
            std::tie(p, ep) = goNext(p, ep);
            if (toMin)
                ans = std::min(ans, std::make_pair(p, ep));
            else
                ans = std::max(ans, std::make_pair(p, ep));
        } while (ep != ea);
        return ans;
    }

    bool isDinOABC(int a, int b, int c, int d) { return isDinOABC(pos[a], pos[b], pos[c], pos[d]); }

    std::pair<int, int> dfs(int a, int ea, int b, int eb) {
        std::tie(a, ea) = getMaximum(a, ea, false);
        std::tie(b, eb) = getMaximum(b, eb, true);
        auto [al, eal, bl, ebl] = goBottom(a, ea, b, eb);
        auto [bu, ebu, au, eau] = goBottom(b, eb, a, ea);
        ebl = edges[ebl].cw;
        ebu = edges[ebu].cw;

        auto [abl, bal] = newEdge(al, bl);
        insertCwAfter(abl, eal);
        insertCcwAfter(bal, ebl);
        if (al == au) eau = abl;
        if (bl == bu) ebu = bal;

        int ap = al, eap = eal;
        int bp = bl, ebp = ebl;
        while (ap != au || bp != bu) {
            int a2 = edges[eap].to;
            int b2 = edges[ebp].to;
            int nxeap = edges[eap].ccw;
            int nxebp = edges[ebp].cw;

            if (eap != eau && nxeap != abl) {
                int a1 = edges[nxeap].to;
                if (isDinOABC(ap, bp, a2, a1)) {
                    eraseEdgeBidirectional(eap);
                    eap = nxeap;
                    continue;
                }
            }

            if (ebp != ebu && nxebp != bal) {
                int b1 = edges[nxebp].to;
                if (isDinOABC(b2, ap, bp, b1)) {
                    eraseEdgeBidirectional(ebp);
                    ebp = nxebp;
                    continue;
                }
            }

            bool chooseA = ebp == ebu;
            if (eap != eau && ebp != ebu) {
                if (isCcw(ap, bp, b2) < 0)
                    chooseA = true;
                else if (isCcw(a2, ap, bp) < 0)
                    chooseA = false;
                else
                    chooseA = isDinOABC(ap, bp, b2, a2);
            }

            if (chooseA) {
                nxeap = edges[edges[eap].rev].ccw;
                auto [hab, hba] = newEdge(a2, bp);
                insertCwAfter(hab, nxeap);
                insertCcwAfter(hba, ebp);
                eap = nxeap;
                ap = a2;
            } else {
                nxebp = edges[edges[ebp].rev].cw;
                auto [hba, hab] = newEdge(b2, ap);
                insertCcwAfter(hba, nxebp);
                insertCwAfter(hab, eap);
                ebp = nxebp;
                bp = b2;
            }
        }

        return {al, abl};
    }

    std::pair<int, int> solveRange(int l, int r) {
        if (r - l == 2) {
            int u = l;
            int v = l + 1;
            auto [uv, vu] = newEdge(u, v);
            return {u, uv};
        }
        if (r - l == 3) {
            int u = l;
            int v = l + 1;
            int w = l + 2;
            auto [uv, vu] = newEdge(u, v);
            auto [vw, wv] = newEdge(v, w);
            int ccw = isCcw(u, v, w);
            if (ccw == 0) {
                insertCcwAfter(vu, vw);
            }
            if (ccw > 0) {
                auto [uw, wu] = newEdge(u, w);
                insertCwAfter(uv, uw);
                insertCwAfter(vw, vu);
                insertCwAfter(wu, wv);
                return {u, uv};
            }
            if (ccw < 0) {
                auto [uw, wu] = newEdge(u, w);
                insertCcwAfter(uv, uw);
                insertCcwAfter(vw, vu);
                insertCcwAfter(wu, wv);
                return {v, vu};
            }
            return {u, uv};
        }
        int m = (l + r) / 2;

        auto [a, ea] = solveRange(l, m);
        auto [b, eb] = solveRange(m, r);

        return dfs(a, ea, b, eb);
    }

    void solve() {
        int sz = (int)pos.size();
        if (sz <= 1) return;

        std::vector<int> pi(pos.size());
        for (int i = 0; i < (int)pi.size(); i++) pi[i] = i;
        std::stable_sort(pi.begin(), pi.end(), [&](int l, int r) {
            return pos[l].x != pos[r].x ? pos[l].x < pos[r].x : pos[l].y < pos[r].y;
        });
        auto posbuf = pos;
        int posptr = 0;
        mappings.assign(sz, 0);
        for (int i = 0; i < sz; i++) {
            int v = pi[i];
            if (i == 0 || !(posbuf[pi[posptr - 1]] == posbuf[v])) {
                pi[posptr] = v;
                pos[posptr++] = posbuf[v];
                mappings[v] = v;
            } else {
                mappings[v] = pi[posptr - 1];
            }
        }

        if (posptr >= 2) outerOneEdge = solveRange(0, posptr).second;
        std::swap(pos, posbuf);
        for (auto& e : edges) e.to = pi[e.to];
    }

    std::vector<int> openAddress;
    std::vector<GPos2> pos;
    std::vector<Edge> edges;
    std::vector<int> mappings;
    int outerOneEdge = -1;

   public:
    DelaunayTriangulation() : pos() { solve(); }

    DelaunayTriangulation(std::vector<GPos2> x_points) : pos(std::move(x_points)) { solve(); }

    std::vector<std::pair<int, int>> getEdges() const {
        std::vector<std::pair<int, int>> res;
        for (int e = 0; e < (int)edges.size(); e++)
            if (edges[e].enabled) {
                int re = edges[e].rev;
                if (e < re) continue;
                res.push_back({edges[e].to, edges[re].to});
            }
        for (int v = 0; v < int(mappings.size()); v++) {
            if (mappings[v] != v) res.push_back({v, mappings[v]});
        }
        return res;
    }
};

#include <bits/stdc++.h>
using namespace std;
namespace acl {
/*
  <disjoint union set>
    -
    [実装/関数]
        - dsu d(int n) : n頂点0辺の無向グラフを作る
        - int d.merge(int a, int b) :
  辺(a,b)を足し，a,bが連結ならその代表元，非連結なら新たな代表元を返す
        - bool d.same(int a, int b)
        - int d.leader(int a) : aの代表元を返す
        - int d.size(int a) : aの属する連結成分のサイズを返す
        - vector<vector<int>> d.groups() : 「一つの連結成分の頂点番号のリスト」のリストを返す

    [計算時間]
        -

    [備考]
        -

    [参照]
        - https://atcoder.github.io/ac-library/production/document_ja/index.html

    [verified at]
        -

    [使用例]

*/

// Implement (union by size) + (path compression)
// Reference:
// Zvi Galil and Giuseppe F. Italiano,
// Data structures and algorithms for disjoint set union problems
struct dsu {
   public:
    dsu() : _n(0) {}
    dsu(int n) : _n(n), parent_or_size(n, -1) {}

    int merge(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        int x = leader(a), y = leader(b);
        if (x == y) return x;
        if (-parent_or_size[x] < -parent_or_size[y]) std::swap(x, y);
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;
        return x;
    }

    bool same(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        return leader(a) == leader(b);
    }

    int leader(int a) {
        assert(0 <= a && a < _n);
        if (parent_or_size[a] < 0) return a;
        return parent_or_size[a] = leader(parent_or_size[a]);
    }

    int size(int a) {
        assert(0 <= a && a < _n);
        return -parent_or_size[leader(a)];
    }

    std::vector<std::vector<int>> groups() {
        std::vector<int> leader_buf(_n), group_size(_n);
        for (int i = 0; i < _n; i++) {
            leader_buf[i] = leader(i);
            group_size[leader_buf[i]]++;
        }
        std::vector<std::vector<int>> result(_n);
        for (int i = 0; i < _n; i++) {
            result[i].reserve(group_size[i]);
        }
        for (int i = 0; i < _n; i++) {
            result[leader_buf[i]].push_back(i);
        }
        result.erase(std::remove_if(result.begin(), result.end(),
                                    [&](const std::vector<int>& v) { return v.empty(); }),
                     result.end());
        return result;
    }

   private:
    int _n;
    // root node: -1 * component size
    // otherwise: parent
    std::vector<int> parent_or_size;
};
}  // namespace acl

int main() {
    using namespace std;

    using i64 = long long;
    using Point = VecI2<i64, i64>;

    int N;
    scanf("%d", &N);
    vector<Point> A(N);
    for (int i = 0; i < N; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        A[i].x = x;
        A[i].y = y;
    }
    auto weight = [&](pair<int, int> p) { return (A[p.first] - A[p.second]).norm(); };

    // if coord value bounding is like 0 <= x, y <= 10^9
    //    DelaunayTriangulation<i64, i64, __int128_t>
    auto tri = DelaunayTriangulation(A).getEdges();
    stable_sort(tri.begin(), tri.end(),
                [&](pair<int, int> l, pair<int, int> r) -> bool { return weight(l) < weight(r); });

    auto dsu = acl::dsu(N);
    vector<pair<int, int>> ans;
    for (auto a : tri) {
        if (dsu.same(a.first, a.second)) continue;
        dsu.merge(a.first, a.second);
        if (a.first > a.second) swap(a.first, a.second);
        ans.push_back(a);
    }

    stable_sort(ans.begin(), ans.end());

    for (auto a : ans) {
        printf("%d %d\n", a.first, a.second);
    }

    return 0;
}

/*
                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

   TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

   1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

   2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

   3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

   4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

   5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

   6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

   7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

   8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

   9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

   END OF TERMS AND CONDITIONS

   APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

   Copyright 2024 Kohei Morita

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.
*/
