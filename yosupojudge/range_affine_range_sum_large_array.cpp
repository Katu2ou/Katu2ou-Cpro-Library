/*
  <Range Affine Range Sum (Large Array)>
    全クエリの区間端点を座標圧縮し，隣り合う端点間の長さと総和を RangeAffine で管理する．
    初期値はすべて 0．区間長を実際の長さにすることで，定数項の寄与を正しく数える．O(Q log Q) 時間．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/lazysegtree.cpp
    https://judge.yosupo.jp/problem/range_affine_range_sum_large_array

    [関数の引数と返り値]
      main() → int  長大な配列の区間への一次変換を反映した区間和を出力する．正常終了時は 0．
      op(Affine f, Affine g) → Affine  第 1 引数を先に，第 2 引数を後に適用する合成写像．
      identity() → Affine  恒等写像 x↦x．
      merge_node(Node a, Node b) → Node  隣り合う区間 a,b の和と要素数を合算した節点．
      empty_node() → Node  和も要素数も 0 の空区間．
      apply_to(Affine f, Node v) → Node  区間 v の全要素に写像 f を適用した後の節点．
      compose(Affine newer, Affine older) → Affine  older の後に newer を作用させる合成写像．
      id(int x)（main 内） → auto  指定座標を座標圧縮した添字．

    acl::lazy_segtree
      lazy_segtree()  既定の初期状態を作る．
      lazy_segtree(int n)  長さ n の配列を単位元で初期化する．
      lazy_segtree(const vector<S>& v)  配列 v を初期値として木を構築する．
      set(int p, S x) → void  位置 p の値を x に置き換える．
      get(int p) → S  位置 p の現在値．
      prod(int l, int r) → S  [l,r) を左から結合した値．空なら単位元．
      all_prod() → S  配列全体の積．
      apply(int p, F f) → void  位置 p または [l,r) の各要素に作用 f を適用する．
      apply(int l, int r, F f) → void  位置 p または [l,r) の各要素に作用 f を適用する．
      max_right(int l) → int  l を固定し，区間積が単調な判定関数を満たす最大の右端 r．
      max_right(int l, G g) → int  l を固定し，区間積が単調な判定関数を満たす最大の右端 r．
      min_left(int r) → int  r を固定し，区間積が単調な判定関数を満たす最小の左端 l．
      min_left(int r, G g) → int  r を固定し，区間積が単調な判定関数を満たす最小の左端 l．
      update(int k) → void  節点 k の値を左右の子から再計算する．
      all_apply(int k, F f) → void  節点 k の区間全体に f を反映し遅延作用も合成する．
      push(int k) → void  節点 k の遅延作用を両方の子に伝える．

    Affine
      operator()(ll x) → ll  一次関数 ax+b の値．

    acl::internal
      ceil_pow2(int n) → int  2^k≥n を満たす最小の非負整数 k．
      bsf(unsigned int n) → int  非零整数の下位から連続する 0 の個数．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


namespace acl {
/*
  <lazy segtree>
    - モノイド(S,・)と，SからSへの写像の集合Fであって，
        - Fは恒等写像idを含む
        - Fは写像の合成について閉じている
        - f(x・y) = f(x) ・ f(y)
    を満たすものに使える．

    [実装/関数]
        - lazy_segtree<S, op, e, F, mapping, composition, id> seg(int n)
        - lazy_segtree<S, op, e, F, mapping, composition, id> seg(vector<T> v)
            - モノイドの型 S
            - S,S->S を計算する関数 S op(S a, S b)
            - eを返す関数 S e()
            - 写像の型 F
            - f(x)を返す関数 S mapping(F f, S x)
            - f ⚪︎ g を返す関数 F composition(F f, F g)
            - idを返す関数 F id()

        - void seg.set(int p, int x) : a[p]=xをする (O(logN))
        - S seg.get(int p) : a[p]を返す (O(logN))
        - S seg.prod(int l, int r) : op(a[l],...,a[r-1])を返す l=rのときはe()を返す
        - S seg.all_prod() : op(a[0],...,a[n-1])を計算する O(1)
        - void seg.apply(int p, F f) : a[p] = f(a[p])
        - void seg.apply(int l, int r, F f) : i=l,...,r-1について a[i] = f(a[i])

        - int seg.max_right<g>(int l) : 関数bool g(S x) を定義して渡す
        - int seg.max_right<G>(int l, G g) : Sを引数に取りboolを返す関数オブジェクトを渡す
            - 次の条件を両方満たすrをいずれか一つ返す
                - r = l もしくはg(op(a[l] , ..., a[r-1])) = true
                - r = n もしくはg(op(a[l], ..., a[r])) = false
            - gが単調とすると，g(op(a[l], ..., a[r-1])) = trueとなる最大のrを返すといえる．
            (true,true,....,true,false,false,...)
                - g(e()) = true が制約

        - int seg.min_left<g>(int r)
        - int seg.min_left<G>(int r, G g)
            - 次の条件を両方満たすlをいずれか一つ返す
                - l = r もしくはg(op(a[l], a[l + 1], ..., a[r - 1])) = true
                - l = 0 もしくは g(op(a[l - 1], a[l], ..., a[r - 1])) = false
            - gが単調だとすれば、g(op(a[l], a[l + 1], ..., a[r - 1])) = true となる
            最小のlを返すといえる．
            (false,false,...,false,true,true,...)
                - g(e()) = true が制約

    [計算時間]
        -

    [備考]
        -

    [参照]
        - https://atcoder.github.io/ac-library/production/document_ja/fenwicktree.html

    [verified at]
        -

    [使用例]

*/

namespace internal {

// @param n `0 <= n`
// @return minimum non-negative `x` s.t. `n <= 2**x`
int ceil_pow2(int n) {
    int x = 0;
    while ((1U << x) < (unsigned int)(n)) x++;
    return x;
}//a

// @param n `1 <= n`
// @return minimum non-negative `x` s.t. `(n & (1 << x)) != 0`
int bsf(unsigned int n) {
#ifdef _MSC_VER
    unsigned long index;
    _BitScanForward(&index, n);
    return index;
#else
    return __builtin_ctz(n);
#endif
}

}  // namespace internal

template <class S,
          S (*op)(S, S),
          S (*e)(),
          class F,
          S (*mapping)(F, S),
          F (*composition)(F, F),
          F (*id)()>
struct lazy_segtree {
  public:
    lazy_segtree() : lazy_segtree(0) {}
    lazy_segtree(int n) : lazy_segtree(std::vector<S>(n, e())) {}
    lazy_segtree(const std::vector<S>& v) : _n(int(v.size())) {
        log = internal::ceil_pow2(_n);
        size = 1 << log;
        d = std::vector<S>(2 * size, e());
        lz = std::vector<F>(size, id());
        for (int i = 0; i < _n; i++) d[size + i] = v[i];
        for (int i = size - 1; i >= 1; i--) {
            update(i);
        }
    }

    void set(int p, S x) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        d[p] = x;
        for (int i = 1; i <= log; i++) update(p >> i);
    }

    S get(int p) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        return d[p];
    }

    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return e();

        l += size;
        r += size;

        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push(r >> i);
        }

        S sml = e(), smr = e();
        while (l < r) {
            if (l & 1) sml = op(sml, d[l++]);
            if (r & 1) smr = op(d[--r], smr);
            l >>= 1;
            r >>= 1;
        }

        return op(sml, smr);
    }

    S all_prod() { return d[1]; }

    void apply(int p, F f) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--) push(p >> i);
        d[p] = mapping(f, d[p]);
        for (int i = 1; i <= log; i++) update(p >> i);
    }
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return;

        l += size;
        r += size;

        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }

        {
            int l2 = l, r2 = r;
            while (l < r) {
                if (l & 1) all_apply(l++, f);
                if (r & 1) all_apply(--r, f);
                l >>= 1;
                r >>= 1;
            }
            l = l2;
            r = r2;
        }

        for (int i = 1; i <= log; i++) {
            if (((l >> i) << i) != l) update(l >> i);
            if (((r >> i) << i) != r) update((r - 1) >> i);
        }
    }

    template <bool (*g)(S)> int max_right(int l) {
        return max_right(l, [](S x) { return g(x); });
    }
    template <class G> int max_right(int l, G g) {
        assert(0 <= l && l <= _n);
        assert(g(e()));
        if (l == _n) return _n;
        l += size;
        for (int i = log; i >= 1; i--) push(l >> i);
        S sm = e();
        do {
            while (l % 2 == 0) l >>= 1;
            if (!g(op(sm, d[l]))) {
                while (l < size) {
                    push(l);
                    l = (2 * l);
                    if (g(op(sm, d[l]))) {
                        sm = op(sm, d[l]);
                        l++;
                    }
                }
                return l - size;
            }
            sm = op(sm, d[l]);
            l++;
        } while ((l & -l) != l);
        return _n;
    }

    template <bool (*g)(S)> int min_left(int r) {
        return min_left(r, [](S x) { return g(x); });
    }
    template <class G> int min_left(int r, G g) {
        assert(0 <= r && r <= _n);
        assert(g(e()));
        if (r == 0) return 0;
        r += size;
        for (int i = log; i >= 1; i--) push((r - 1) >> i);
        S sm = e();
        do {
            r--;
            while (r > 1 && (r % 2)) r >>= 1;
            if (!g(op(d[r], sm))) {
                while (r < size) {
                    push(r);
                    r = (2 * r + 1);
                    if (g(op(d[r], sm))) {
                        sm = op(d[r], sm);
                        r--;
                    }
                }
                return r + 1 - size;
            }
            sm = op(d[r], sm);
        } while ((r & -r) != r);
        return 0;
    }

  private:
    int _n, size, log;
    std::vector<S> d;
    std::vector<F> lz;

    void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
    void all_apply(int k, F f) {
        d[k] = mapping(f, d[k]);
        if (k < size) lz[k] = composition(f, lz[k]);
    }
    void push(int k) {
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = id();
    }
};


} // namespace acl

constexpr ll MOD = 998244353;
struct Affine {
    ll a = 1, b = 0;
    ll operator()(ll x) const { return (a * x + b) % MOD; }
};
// 合成は左から作用させる．
Affine op(Affine f, Affine g) {
    return {f.a * g.a % MOD, g(f.b)};
}
Affine identity() {
    return {};
}

struct Node {
    ll sum = 0, len = 0;
};
Node merge_node(Node a, Node b) {
    return {(a.sum + b.sum) % MOD, a.len + b.len};
}
Node empty_node() {
    return {};
}
Node apply_to(Affine f, Node v) {
    return {(f.a * v.sum + f.b * v.len) % MOD, v.len};
}
Affine compose(Affine newer, Affine older) {
    return op(older, newer);
}
using RangeAffine =
    acl::lazy_segtree<Node, merge_node, empty_node, Affine, apply_to, compose, identity>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    struct Query {
        int type, l, r;
        Affine f;
    };
    vector<Query> queries(q);
    vector<int> xs{0, n};
    for (auto &[t, l, r, f] : queries) {
        cin >> t >> l >> r;
        if (!t) cin >> f.a >> f.b;
        xs.push_back(l);
        xs.push_back(r);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    auto id = [&](int x) { return lower_bound(xs.begin(), xs.end(), x) - xs.begin(); };
    vector<Node> nodes;
    for (int i = 1; i < int(xs.size()); i++) nodes.push_back({0, xs[i] - xs[i - 1]});
    RangeAffine st(nodes);
    for (auto [t, l, r, f] : queries)
        if (!t)
            st.apply(id(l), id(r), f);
        else
            cout << st.prod(id(l), id(r)).sum << '\n';
}
