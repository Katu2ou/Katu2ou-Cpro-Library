/*
  <Tree Path Composite Sum>
    RerootingDP の状態を (値の総和，頂点数) とする．辺を 1 本延ばすと総和は b·sum+c·count になる．
    build の後に reroot() を呼び，各根への経路の合成結果の総和をまとめて求める．時間・領域 O(N)．

    深い木でも扱えるように build と reroot を再帰を使わない実装に変更した．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp (LazyMontgomeryModInt), tree/rerooting.cpp
    https://judge.yosupo.jp/problem/tree_path_composite_sum

    [関数の引数と返り値]
      main() → int  各頂点を根にしたときの経路の合成結果の総和を出力する．正常終了時は 0．
      combine(State x, State y) → State  部分木の状態 x,y をまとめた状態．
      empty_state() → State  子がないときの集約の単位元．
      edge_map(State v, int i) → State  辺を介して親側へ伝える状態．
      vertex_map(State x, int v) → State  集約結果 x に頂点 v 自身の寄与を加えた状態．
      print_vec(const vector<T>& a) → void  列の要素を空白区切りで出力する．

    RerootingDP
      RerootingDP(int n_ = 0)  指定された頂点数で辺のないグラフを作る．
      add_edge(int u, int v, int idx, int xdi) → void  u,v 間の辺に両方向の番号 idx,xdi を登録する．
      build(int root_ = 0) → vector<V>  root_ を根とした部分木 DP の各頂点の値．
      reroot() → vector<V>  全頂点をそれぞれ根にしたときの DP 値の列．
      outs_start(int v) → int  頂点 v の隣接辺の開始位置．
      es_build() → void  登録した辺から隣接配列を構築する．

    LazyMontgomeryModInt
      get_r() → u32  Montgomery 還元用の法の逆元．
      LazyMontgomeryModInt()  既定の初期状態を作る．
      LazyMontgomeryModInt(const int64_t& b)  整数 b を現在の法で Montgomery 表現に直す．
      reduce(const u64& b) → u32  積 b を Montgomery 還元した値．
      pow(u64 n) → mint  自身を指定された非負整数乗にした剰余．
      inverse() → mint  法と互いに素な値の乗法逆元．
      get() → u32  通常の整数表示に戻した非負の剰余．
      get_mod() → u32  現在の法．
      operator+= / operator-= / operator*= / operator/=(const mint& b) → mint&  左辺を更新してその参照を返す．
      operator+ / operator- / operator* / operator/(const mint& b) → mint  法の下での演算結果．
      operator== / operator!=(const mint& b) → bool  左右の値を比較した真偽値．
      operator-() → mint  符号を反転した値．
      operator+() → mint  自身と同じ値．
      operator<<(ostream& os, const mint& b) → ostream&  値を出力して出力ストリームを返す．
      operator>>(istream& is, mint& b) → istream&  値を読み込んで入力ストリームを返す．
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
template <uint32_t mod>
struct LazyMontgomeryModInt {
  using mint = LazyMontgomeryModInt;
  using i32 = int32_t;
  using u32 = uint32_t;
  using u64 = uint64_t;

  static constexpr u32 get_r() {
    u32 ret = mod;
    for (i32 i = 0; i < 4; ++i) ret *= 2 - mod * ret;
    return ret;
  }

  static constexpr u32 r = get_r();
  static constexpr u32 n2 = -u64(mod) % mod;
  static_assert(mod < (1 << 30), "invalid, mod >= 2 ^ 30");
  static_assert((mod & 1) == 1, "invalid, mod % 2 == 0");
  static_assert(r * mod == 1, "this code has bugs.");

  u32 a;

  constexpr LazyMontgomeryModInt() : a(0) {}
  constexpr LazyMontgomeryModInt(const int64_t &b)
      : a(reduce(u64(b % mod + mod) * n2)){};

  static constexpr u32 reduce(const u64 &b) {
    return (b + u64(u32(b) * u32(-r)) * mod) >> 32;
  }

  constexpr mint &operator+=(const mint &b) {
    if (i32(a += b.a - 2 * mod) < 0) a += 2 * mod;
    return *this;
  }

  constexpr mint &operator-=(const mint &b) {
    if (i32(a -= b.a) < 0) a += 2 * mod;
    return *this;
  }

  constexpr mint &operator*=(const mint &b) {
    a = reduce(u64(a) * b.a);
    return *this;
  }

  constexpr mint &operator/=(const mint &b) {
    *this *= b.inverse();
    return *this;
  }

  constexpr mint operator+(const mint &b) const { return mint(*this) += b; }
  constexpr mint operator-(const mint &b) const { return mint(*this) -= b; }
  constexpr mint operator*(const mint &b) const { return mint(*this) *= b; }
  constexpr mint operator/(const mint &b) const { return mint(*this) /= b; }
  constexpr bool operator==(const mint &b) const {
    return (a >= mod ? a - mod : a) == (b.a >= mod ? b.a - mod : b.a);
  }
  constexpr bool operator!=(const mint &b) const {
    return (a >= mod ? a - mod : a) != (b.a >= mod ? b.a - mod : b.a);
  }
  constexpr mint operator-() const { return mint() - mint(*this); }
  constexpr mint operator+() const { return mint(*this); }

  constexpr mint pow(u64 n) const {
    mint ret(1), mul(*this);
    while (n > 0) {
      if (n & 1) ret *= mul;
      mul *= mul;
      n >>= 1;
    }
    return ret;
  }

  constexpr mint inverse() const {
    int x = get(), y = mod, u = 1, v = 0, t = 0, tmp = 0;
    while (y > 0) {
      t = x / y;
      x -= t * y, u -= t * v;
      tmp = x, x = y, y = tmp;
      tmp = u, u = v, v = tmp;
    }
    return mint{u};
  }

  friend ostream &operator<<(ostream &os, const mint &b) {
    return os << b.get();
  }

  friend istream &operator>>(istream &is, mint &b) {
    int64_t t;
    is >> t;
    b = LazyMontgomeryModInt<mod>(t);
    return (is);
  }

  constexpr u32 get() const {
    u32 ret = reduce(a);
    return ret >= mod ? ret - mod : ret;
  }

  static constexpr u32 get_mod() { return mod; }
};
using mint = LazyMontgomeryModInt<998244353>;
/*
  <Rerooting(全方位木DP)>
    - n頂点の木Tの各頂点を値とした時の木DPの結果を得る

    [実装/関数]
        (構造体)
        - struct RerootingDP<class E, class V, merge, e, put_edge, put_vertex> dp(n)
            - E : 辺に持たせる情報の型
            - V : 頂点に持たせる情報の型(≠頂点の番号) 各頂点のdp表にはこの型の値を記録する
            - E merge(E e1, E e2) : 同じ頂点を親側に持つ二つの辺をマージして新たな辺の情報として持つ
            - E e() : mergeの単位元
            - E put_edge(V v, int i) : 頂点iの親側に辺を1つ張った時，その辺が持つ情報を計算
            - V put_vertex(E e, int i) : 頂点iの全ての子側の辺をマージした値から，頂点の情報を計算
                - 木の葉のdpの値は，Eの単位元eによってput_vertex(e,i)により定まる
            (葉 : put_vertex(e,i) により生成
            他 : 葉の値をそれぞれput_edge -> merge -> 得られた値をput_vertex)

        (関数)
        - void add_edge(int u, int v, int i, int j) :
            頂点uからvへの番号iの辺と，頂点vからuへの番号jの辺を追加する(i=jでもよい)

        - V build(int v) : 頂点vを根とした時のdp[v]の値を返す(1回しか呼べない)

        - vector<V> reroot() : 頂点iを根とした時のdp[i]の値を持つ配列を返す
            (事前にbuildをちょうど1回呼んでいる必要あり)

    [計算時間]
        - コンストラクタ O(n), build O(n), reroot O(n)

    [備考]
        - (codeforcesのG++ 20ではEとしてpiiを用いるとうまく動かなかった G++ 17 を用いること)
        - put_edgeとput_vertexの添字iの型はintで指定すること(llとするとコンパイルエラー)

    [参照]
        - traP

    [verified at]
        - https://atcoder.jp/contests/abc394/submissions/63066845

*/

/*
    - n頂点の木Tが与えられている

    - RerootingDP<E,V,merge,e,put_edge,put_vertex> g(n) : コンストラクタ O(n)
        E : 親のdpの計算をする際に用いる値の型
        V : 頂点のdpの値の型
        E put_edge (V v, int i) : 頂点vを根とする部分木のdpの値に辺iを追加した時に得られる値
        E merge(E e1, E e2) :  2つの子について求めたput_edgeの値を結合する
            mergeは可換モノイドによる結合を要求される
        E e() : mergeの単位元を返す関数
        V put_vertex(E e, int u) : 全ての子についてmergeした値から，頂点uのdp[u]を計算する

    - void add_edge(int u, int v, int idx, int xdi) : 頂点u->vの辺番号idxの辺と
        頂点v->uの辺番号xdiの辺を追加する (ちょうどn-1回呼ぶ．ならしO(1))

    - V bulid(int v): 頂点vを根とした時の，dp[v]の値を返す (1回までしか呼べない O(n))

    - vector<V> reroot(): 長さnの配列(i番目には，頂点iを根とした時の，dp[i]の値)を返す
        (先にbuildをちょうど1回呼んでいる必要あり O(n))



    (codeforcesのG++ 20ではEとしてpiiを用いるとうまく動かなかった G++ 17 を用いること)
*/

template <class E, class V, E (*merge)(E, E), E (*e)(), E (*put_edge)(V, int), V (*put_vertex)(E, int)>
struct RerootingDP {
    struct edge {
        int to, idx, xdi;
    };
    RerootingDP(int n_ = 0) : n(n_), inner_edge_id(0) {
        es.resize(2*n-2);
        start.resize(2*n-2);
        if (n == 1) es_build();
    }
    void add_edge(int u, int v, int idx, int xdi){
        start[inner_edge_id] = u;
        es[inner_edge_id] = {v,idx,xdi};
        inner_edge_id++;
        start[inner_edge_id] = v;
        es[inner_edge_id] = {u,xdi,idx};
        inner_edge_id++;
        if (inner_edge_id == 2*n-2){
            es_build();
        }
    }
    vector<V> build(int root_ = 0){
        root = root_;
        order = {root};
        vector<int> parent(n,-1);
        for (int j = 0; j < n; ++j){
            int v = order[j];
            for (int i = start[v]; i < start[v+1]; ++i){
                if (es[i].to == parent[v]) swap(es[start[v+1]-1],es[i]);
                if (es[i].to == parent[v]) continue;
                parent[es[i].to] = v;
                order.push_back(es[i].to);
            }
        }
        vector<V> subdp(n);
        outs.resize(n-1);
        for (int j = n-1; j >= 0; --j){
            int v = order[j], l = outs_start(v), r = outs_start(v+1);
            E val = e();
            for (int i = 0; i < r-l; ++i){
                auto edge = es[start[v]+i];
                outs[l+i] = put_edge(subdp[edge.to],edge.idx);
                val = merge(val,outs[l+i]);
            }
            subdp[v] = put_vertex(val,v);
        }
        return subdp;
    }
    vector<V> reroot(){
        vector<E> reverse_edge(n);
        reverse_edge[root] = e();
        vector<V> answers(n);
        for (int v : order){
            int le = outs_start(v), siz = outs_start(v+1)-le;
            vector<E> rui(siz+1);
            rui[siz] = e();
            for (int i = siz-1; i >= 0; --i) rui[i] = merge(outs[le+i],rui[i+1]);
            answers[v] = put_vertex(merge(rui[0],reverse_edge[v]),v);
            E lui = e();
            for (int i = 0; i < siz; ++i){
                V rdp = put_vertex(merge(merge(lui,rui[i+1]),reverse_edge[v]),v);
                reverse_edge[es[start[v]+i].to] = put_edge(rdp,es[start[v]+i].xdi);
                lui = merge(lui,outs[le+i]);
            }
        }
        return answers;
    }
    private:
    int n, root, inner_edge_id;
    vector<E> outs;
    vector<edge> es;
    vector<int> start, order;
    int outs_start(int v){
        int res = start[v] - v;
        if (root < v) res++;
        return res;
    }
    void es_build(){
        vector<edge> nes(2*n-2);
        vector<int> nstart(n+2,0);
        for (int i = 0; i < 2*n-2; i++) nstart[start[i]+2]++;
        for (int i = 0; i < n; i++) nstart[i+1] += nstart[i];
        for (int i = 0; i < 2*n-2; i++) nes[nstart[start[i]+1]++] = es[i];
        swap(es,nes);
        swap(start,nstart);
    }
};


vector<mint> a, b, c;
struct State {
    mint sum;
    int count;
};
State combine(State x, State y) {
    return {x.sum + y.sum, x.count + y.count};
}
State empty_state() {
    return {0, 0};
}
State edge_map(State v, int i) {
    return {b[i] * v.sum + c[i] * v.count, v.count};
}
State vertex_map(State x, int v) {
    return {x.sum + a[v], x.count + 1};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    a.resize(n);
    for (auto &x : a) cin >> x;
    b.resize(n - 1);
    c.resize(n - 1);
    RerootingDP<State, State, combine, empty_state, edge_map, vertex_map> tree(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v >> b[i] >> c[i];
        tree.add_edge(u, v, i, i);
    }
    tree.build();
    vector<mint> ans;
    for (auto [sum, cnt] : tree.reroot()) ans.push_back(sum);
    print_vec(ans);
}
