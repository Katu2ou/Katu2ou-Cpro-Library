/*
  <Majority Voting>
    点更新と区間過半数クエリを処理する．異なる要素を対にして打ち消し，候補を 1 つ残す．
    相殺順序にかかわらず過半数があれば候補に残る．候補の実際の出現回数は Fenwick 木で確認する．
    更新値を先読みし (値,位置) を座標圧縮する．各操作 O(log(N+Q))，領域 O(N+Q)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/segtree.cpp, aclibrary-algo/fenwicktree.cpp
    https://judge.yosupo.jp/problem/majority_voting

    [関数の引数と返り値]
      main() → int  各区間の過半数を占める値の有無とその値を出力する．正常終了時は 0．
      no_vote() → Vote  候補のない票数 0 の状態．
      cancel_votes(Vote a, Vote b) → Vote  2 区間の異なる候補の票を相殺した後の (候補, 残票数)．
      idx(int x, int i)（main 内） → auto  値と位置の組 (x,i) を挿入できる先頭の添字．

    acl::segtree
      segtree()  既定の初期状態を作る．
      segtree(int n)  長さ n の配列を単位元で初期化する．
      segtree(const vector<S>& v)  配列 v を初期値として木を構築する．
      set(int p, S x) → void  位置 p の値を x に置き換える．
      get(int p) → S  位置 p の現在値．
      prod(int l, int r) → S  [l,r) を左から結合した値．空なら単位元．
      all_prod() → S  配列全体の積．
      max_right(int l) → int  l を固定し，区間積が単調な判定関数を満たす最大の右端 r．
      max_right(int l, F f) → int  l を固定し，区間積が単調な判定関数を満たす最大の右端 r．
      min_left(int r) → int  r を固定し，区間積が単調な判定関数を満たす最小の左端 l．
      min_left(int r, F f) → int  r を固定し，区間積が単調な判定関数を満たす最小の左端 l．
      update(int k) → void  節点 k の値を左右の子から再計算する．

    acl::fenwick_tree
      fenwick_tree()  既定の初期状態を作る．
      fenwick_tree(int n)  長さ n の配列を全て 0 で初期化する．
      add(int p, T x) → void  添字 p の値に x を加える．
      sum(int l, int r) → T  半開区間 [l,r) の総和．
      sum(int r) → U  [0,r) の和．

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
    - モノイド(S,・)に対して使える

    [実装/関数]
        - segtree<S, op, e> seg(int n)
        - egtree<S, op, e> seg(vector<T> v)
            - モノイドの型 S
            - S,S->S を計算する関数 S op(S a, S b)
            - eを返す関数 S e()

        - void seg.set(int p, int x) : a[p]=xをする (O(logN))
        - S seg.get(int p) : a[p]を返す (O(logN))
        - S seg.prod(int l, int r) : op(a[l],...,a[r-1])を返す l=rのときはe()を返す
        - S seg.all_prod() : op(a[0],...,a[n-1])を計算する O(1)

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
        -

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
}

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


template <class S, S (*op)(S, S), S (*e)()> struct segtree {
  public:
    segtree() : segtree(0) {}
    segtree(int n) : segtree(std::vector<S>(n, e())) {}
    segtree(const std::vector<S>& v) : _n(int(v.size())) {
        log = internal::ceil_pow2(_n);
        size = 1 << log;
        d = std::vector<S>(2 * size, e());
        for (int i = 0; i < _n; i++) d[size + i] = v[i];
        for (int i = size - 1; i >= 1; i--) {
            update(i);
        }
    }

    void set(int p, S x) {
        assert(0 <= p && p < _n);
        p += size;
        d[p] = x;
        for (int i = 1; i <= log; i++) update(p >> i);
    }

    S get(int p) {
        assert(0 <= p && p < _n);
        return d[p + size];
    }

    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        S sml = e(), smr = e();
        l += size;
        r += size;

        while (l < r) {
            if (l & 1) sml = op(sml, d[l++]);
            if (r & 1) smr = op(d[--r], smr);
            l >>= 1;
            r >>= 1;
        }
        return op(sml, smr);
    }

    S all_prod() { return d[1]; }

    template <bool (*f)(S)> int max_right(int l) {
        return max_right(l, [](S x) { return f(x); });
    }
    template <class F> int max_right(int l, F f) {
        assert(0 <= l && l <= _n);
        assert(f(e()));
        if (l == _n) return _n;
        l += size;
        S sm = e();
        do {
            while (l % 2 == 0) l >>= 1;
            if (!f(op(sm, d[l]))) {
                while (l < size) {
                    l = (2 * l);
                    if (f(op(sm, d[l]))) {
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

    template <bool (*f)(S)> int min_left(int r) {
        return min_left(r, [](S x) { return f(x); });
    }
    template <class F> int min_left(int r, F f) {
        assert(0 <= r && r <= _n);
        assert(f(e()));
        if (r == 0) return 0;
        r += size;
        S sm = e();
        do {
            r--;
            while (r > 1 && (r % 2)) r >>= 1;
            if (!f(op(d[r], sm))) {
                while (r < size) {
                    r = (2 * r + 1);
                    if (f(op(d[r], sm))) {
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

    void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
};

} // namespace acl
namespace acl {
/*
  <fenwick tree>
    -
    [実装/関数]
        - fenwick_tree<T> fw(int n) : 長さnの配列(初期値0)を作る
        - void fw.add(int p, T x) : a[p] += x をする
        - T fw.sum(int l int r) : a[l]+ ... + a[r-1] を返す Tが整数型なら，オーバーフローした時に
            mod 2^bit で等しい値を返す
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

#ifndef _MSC_VER
template <class T>
using is_signed_int128 =
    typename std::conditional<std::is_same<T, __int128_t>::value ||
                                  std::is_same<T, __int128>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using is_unsigned_int128 =
    typename std::conditional<std::is_same<T, __uint128_t>::value ||
                                  std::is_same<T, unsigned __int128>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using make_unsigned_int128 =
    typename std::conditional<std::is_same<T, __int128_t>::value,
                              __uint128_t,
                              unsigned __int128>;

template <class T>
using is_integral = typename std::conditional<std::is_integral<T>::value ||
                                                  is_signed_int128<T>::value ||
                                                  is_unsigned_int128<T>::value,
                                              std::true_type,
                                              std::false_type>::type;

template <class T>
using is_signed_int = typename std::conditional<(is_integral<T>::value &&
                                                 std::is_signed<T>::value) ||
                                                    is_signed_int128<T>::value,
                                                std::true_type,
                                                std::false_type>::type;

template <class T>
using is_unsigned_int =
    typename std::conditional<(is_integral<T>::value &&
                               std::is_unsigned<T>::value) ||
                                  is_unsigned_int128<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using to_unsigned = typename std::conditional<
    is_signed_int128<T>::value,
    make_unsigned_int128<T>,
    typename std::conditional<std::is_signed<T>::value,
                              std::make_unsigned<T>,
                              std::common_type<T>>::type>::type;

#else

template <class T> using is_integral = typename std::is_integral<T>;

template <class T>
using is_signed_int =
    typename std::conditional<is_integral<T>::value && std::is_signed<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using is_unsigned_int =
    typename std::conditional<is_integral<T>::value &&
                                  std::is_unsigned<T>::value,
                              std::true_type,
                              std::false_type>::type;

template <class T>
using to_unsigned = typename std::conditional<is_signed_int<T>::value,
                                              std::make_unsigned<T>,
                                              std::common_type<T>>::type;

#endif

template <class T>
using is_signed_int_t = std::enable_if_t<is_signed_int<T>::value>;

template <class T>
using is_unsigned_int_t = std::enable_if_t<is_unsigned_int<T>::value>;

template <class T> using to_unsigned_t = typename to_unsigned<T>::type;

}  // namespace internal

// Reference: https://en.wikipedia.org/wiki/Fenwick_tree
template <class T> struct fenwick_tree {
    using U = internal::to_unsigned_t<T>;

  public:
    fenwick_tree() : _n(0) {}
    fenwick_tree(int n) : _n(n), data(n) {}

    void add(int p, T x) {
        assert(0 <= p && p < _n);
        p++;
        while (p <= _n) {
            data[p - 1] += U(x);
            p += p & -p;
        }
    }

    T sum(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        return sum(r) - sum(l);
    }

  private:
    int _n;
    std::vector<U> data;

    U sum(int r) {
        U s = 0;
        while (r > 0) {
            s += data[r - 1];
            r -= r & -r;
        }
        return s;
    }
};

} // namespace acl


struct Vote {
    int value, count;
};
Vote no_vote() {
    return {-1, 0};
}
Vote cancel_votes(Vote a, Vote b) {
    if (a.value == b.value) return {a.value, a.count + b.count};
    if (a.count < b.count) swap(a, b);
    return {a.value, a.count - b.count};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    vector<pair<int, int>> pos;
    vector<Vote> v(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        v[i] = {a[i], 1};
        pos.emplace_back(a[i], i);
    }
    vector<array<int, 3>> qs(q);
    for (auto& [t, l, r] : qs) {
        cin >> t >> l >> r;
        if (!t) pos.emplace_back(r, l);
    }
    sort(pos.begin(), pos.end());
    pos.erase(unique(pos.begin(), pos.end()), pos.end());
    auto idx = [&](int x, int i) {
        return lower_bound(pos.begin(), pos.end(), make_pair(x, i)) - pos.begin();
    };
    acl::fenwick_tree<int> bit(pos.size());
    for (int i = 0; i < n; i++) bit.add(idx(a[i], i), 1);
    acl::segtree<Vote, cancel_votes, no_vote> seg(v);
    for (auto [t, l, r] : qs) {
        if (!t) {
            bit.add(idx(a[l], l), -1);
            a[l] = r;
            bit.add(idx(a[l], l), 1);
            seg.set(l, {a[l], 1});
        } else {
            auto [x, cnt] = seg.prod(l, r);
            int k = cnt ? bit.sum(idx(x, l), idx(x, r)) : 0;
            cout << (k * 2 > r - l ? x : -1) << '\n';
        }
    }
}
