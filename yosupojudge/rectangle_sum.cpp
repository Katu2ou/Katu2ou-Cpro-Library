/*
  <Rectangle Sum>
    静的な重み付き点集合に対し，半開長方形 [l,r)×[d,u) 内の重みの総和を求める．
    各質問を x<r と x<l の差に分け，x の小さい順に点を Fenwick 木へ加える．
    rectangle_sum(points,queries) は入力順に 64 bit 整数の配列を返す．
    時間 O((N+Q) log(N+Q))，領域 O(N+Q)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  aclibrary-algo/fenwicktree.cpp
    https://judge.yosupo.jp/problem/rectangle_sum

    [関数の引数と返り値]
      main() → int  各長方形内の点の重みの総和を出力する．正常終了時は 0．
      rectangle_sum(vector<WeightedPoint> points, const vector<Rectangle>& queries) → vector<ll>
        重み付き点 points のうち各半開長方形に入る点の重みの総和を質問順に並べた列．
      rank(int y)（rectangle_sum 内） → auto  y 未満の登録座標数．
      by_x(const auto& a, const auto& b)（rectangle_sum 内） → bool  x 座標の昇順で a が b より前か．

    acl::fenwick_tree
      fenwick_tree()  既定の初期状態を作る．
      fenwick_tree(int n)  長さ n の配列を全て 0 で初期化する．
      add(int p, T x) → void  添字 p の値に x を加える．
      sum(int l, int r) → T  半開区間 [l,r) の総和．
      sum(int r) → U  [0,r) の和．
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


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


struct WeightedPoint {
    int x, y;
    ll weight;
};
struct Rectangle {
    int l, d, r, u;
};
vector<ll> rectangle_sum(vector<WeightedPoint> points, const vector<Rectangle>& queries) {
    vector<int> ys;
    ys.reserve(points.size());
    for (auto p : points) ys.push_back(p.y);
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    auto rank = [&](int y) { return int(lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
    struct Event {
        int x, lo, hi, id, sign;
    };
    vector<Event> events;
    events.reserve(2 * queries.size());
    for (int i = 0; i < (int)queries.size(); i++) {
        auto [l, d, r, u] = queries[i];
        int lo = rank(d), hi = rank(u);
        events.push_back({l, lo, hi, i, -1});
        events.push_back({r, lo, hi, i, 1});
    }
    auto by_x = [](const auto& a, const auto& b) { return a.x < b.x; };
    sort(points.begin(), points.end(), by_x);
    sort(events.begin(), events.end(), by_x);
    acl::fenwick_tree<ll> bit(ys.size());
    vector<ll> ans(queries.size());
    int j = 0;
    for (auto [x, lo, hi, i, sign] : events) {
        while (j < (int)points.size() && points[j].x < x) {
            auto p = points[j++];
            bit.add(rank(p.y), p.weight);
        }
        ans[i] += sign * bit.sum(lo, hi);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<WeightedPoint> p(n);
    for (auto& [x, y, w] : p) cin >> x >> y >> w;
    vector<Rectangle> queries(q);
    for (auto& [l, d, r, u] : queries) cin >> l >> d >> r >> u;
    for (auto a : rectangle_sum(move(p), queries)) cout << a << '\n';
}
