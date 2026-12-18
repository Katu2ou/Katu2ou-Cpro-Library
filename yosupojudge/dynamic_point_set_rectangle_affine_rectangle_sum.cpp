/*
  <Dynamic Point Rectangle Affine Rectangle Sum>
    平面上の重み付き点に対する追加，重み変更，矩形内のアフィン変換と総和に対応する．
    追加予定の点を先読みして遅延伝播付き KD 木を作り，有効な点数と重みの和を管理する．

    [利用方法]
    LazyKDTree の set，apply，prod を使う．木の矩形は両端を含むため，入力の上端から 1 を引く．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    係数型を既存の LazyMontgomeryModInt に置き換え，質問の境界で座標を圧縮した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/data_structure/dynamic_point_set_rectangle_affine_rectangle_sum/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum

    [関数の引数と返り値]
      main() → signed  点の追加・変更と長方形への一次変換を処理し，質問領域の和を出力する．正常終了時は 0．
      X(u32 x)（main 内） → u32  対応する軸で指定値以下の登録座標の個数．
      Y(u32 y)（main 内） → u32  対応する軸で指定値以下の登録座標の個数．

    LazyKDTree
      領域の両端を含むため，main では半開区間の上端から 1 を引く．
      min_pt(const PT& a, const PT& b, index_sequence<Is...>) → PT  a,b の各座標の小さい方を取った点．
      max_pt(const PT& a, const PT& b, index_sequence<Is...>) → PT  a,b の各座標の大きい方を取った点．
      cle_pt_impl(const PT& a, const PT& b, index_sequence<Is...>) → bool  各座標で第 1 点が第 2 点以下か．
      cle_pt(const PT& a, const PT& b) → bool  各座標で第 1 点が第 2 点以下か．
      LazyKDTree()  既定の初期状態を作る．
      LazyKDTree(u32 _n, const vec<PT>& p, const vec<S>& s)  _n 個の点 p と初期値 s を登録し木を作る．
      apply_at(u32 x, const A& a, u32 len) → void  節点 x の長さ len の集約値に作用 a を反映する．
      push_down(u32 x, u32 l, u32 r) → void  節点 x の作用を，点数が l 個と r 個の左右の子に伝える．
      prod(const PT& st, const PT& ed) → S  各座標が st 以上 ed 以下の閉領域にある点の集約値．
      get(u32 x) → S  内部の配列で位置 x にある値．
      set(u32 x, const S& v) → void  入力順で x 番目の点の値を v にする．
      apply(const PT& st, const PT& ed, const A& a) → void  各座標が st 以上 ed 以下の閉領域の全点に a を作用させる．
      print_val(RIt o) → void  各点の値を o に出力する．
      build_rec(const vec<PT>& p, const vec<S>& s, vec<u32>& idx, u32 l, u32 r, u32 x) → void
        点列 p と値 s の添字列 idx を分割して [l,r) の節点 x を構築する．
      cmp(u32 a, u32 b)（build_rec 内） → bool  分割軸で a が b に先行するか．
      same(u32 a)（build_rec 内） → bool  指定軸の座標の一致判定．
      prod_rec(const PT& st, const PT& ed, u32 l, u32 r, u32 x) → S  各座標が st 以上 ed 以下の閉領域にある点の集約値．
      apply_rec(const PT& st, const PT& ed, const A& a, u32 l, u32 r, u32 x) → void
        各座標が st 以上 ed 以下の閉領域の全点に a を作用させる．
      set_rec(u32 p, const S& v, u32 l, u32 r, u32 x) → void  指定した点の値を v にする．
      get_rec(u32 p, u32 l, u32 r, u32 x) → S  指定した点での現在値．
      print_rec(const vec<u32>& idx, u32 l, u32 r, u32 x, RIt o) → void  各点の値を o に出力する．

    LazyKDTree::Node
      Node(const PT& _sp, const PT& _tp, const S& s = M::un())  引数を節点の初期データにし，子のない状態から始める．
      Node()  既定の初期状態を作る．

    MonoidSum
      op(S a, S b) → S  和と個数を成分ごとに足した組．
      un() → S  和も個数も 0 の組．

    MonoidAffine
      op(const S& a, const S& b) → S  a の後に b を適用する合成写像．
      un() → S  恒等写像．

    ActedMonoid
      act(const pair<mint, u32> v, const pair<mint, mint>& a, u32) → pair<mint, u32>
        集約値 v にアフィン写像 a を適用した (和, 個数)．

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

// Offline solution

#include <iostream>
#include <cstdio>
#include <vector>
#include <cstring>
#include <algorithm>
#include <bits/stdc++.h>
using namespace std;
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
    constexpr LazyMontgomeryModInt(const int64_t &b) : a(reduce(u64(b % mod + mod) * n2)) {};

    static constexpr u32 reduce(const u64 &b) { return (b + u64(u32(b) * u32(-r)) * mod) >> 32; }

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

    friend ostream &operator<<(ostream &os, const mint &b) { return os << b.get(); }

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

using namespace std;

using i32 = int;
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;

template <typename T>
using vec = vector<T>;

template <typename PT, typename M, u32 K = tuple_size<PT>::value>
struct LazyKDTree {
#define KDT_MIS \
    make_index_sequence<K> {}
#define KDT_ARGS const PT &a, const PT &b, index_sequence<Is...>

    template <size_t... Is>
    PT min_pt(KDT_ARGS) {
        return {min(std::get<Is>(a), std::get<Is>(b))...};
    }
    template <size_t... Is>
    PT max_pt(KDT_ARGS) {
        return {max(std::get<Is>(a), std::get<Is>(b))...};
    }

    template <size_t... Is>
    bool cle_pt_impl(KDT_ARGS) {
        return ((std::get<Is>(a) <= std::get<Is>(b)) && ...);
    }
    bool cle_pt(const PT &a, const PT &b) { return cle_pt_impl(a, b, KDT_MIS); }

    using MS = typename M::MS;
    using MA = typename M::MA;
    using S = typename MS::S;
    using A = typename MA::S;

    struct Node {
        // Vector sp -> ep describes the hypercube.
        PT sp, ep;
        S val;
        Node(const PT &_sp, const PT &_tp, const S &s = M::un()) : sp(_sp), ep(_tp), val(s) {}
        Node() {}
    };

    u32 n;
    vec<A> t;
    vec<Node> d;
    vec<u32> rnk;

    LazyKDTree() : n() {}
    LazyKDTree(u32 _n, const vec<PT> &p, const vec<S> &s) : n(_n), t(), d(), rnk(n) {
        u32 m = 1;
        while (m < n) m += m;
        t.resize(m, MA::un());
        d.resize(m * 2);
        vec<u32> idx(n);
        for (u32 i = 0; i < n; i++) idx[i] = i;
        build_rec<0>(p, s, idx, 0, n, 1);
    }

    void apply_at(u32 x, const A &a, u32 len) {
        d[x].val = M::act(d[x].val, a, len);
        if (len > 1) t[x] = MA::op(t[x], a);
    }
    void push_down(u32 x, u32 l, u32 r) {
        if (t[x] == MA::un()) return;
        apply_at(x * 2, t[x], l);
        apply_at(x * 2 + 1, t[x], r);
        t[x] = MA::un();
    }

    // Vector st -> ed describes a hypercube.
    S prod(const PT &st, const PT &ed) { return prod_rec(st, ed, 0, n, 1); }
    S get(u32 x) { return get_rec(x, 0, n, 1); }
    void set(u32 x, const S &v) { set_rec(rnk[x], v, 0, n, 1); }
    void apply(const PT &st, const PT &ed, const A &a) { apply_rec(st, ed, a, 0, n, 1); }
    template <typename RIt>
    void print_val(RIt o) {
        vec<u32> idx(n);
        for (u32 i = 0; i < n; i++) idx[rnk[i]] = i;
        print_rec(idx, 0, n, 1, o);
    }

    template <u32 D>
    void build_rec(const vec<PT> &p, const vec<S> &s, vec<u32> &idx, u32 l, u32 r, u32 x) {
        if (l + 1 == r) {
            u32 idn = idx[l];
            d[x] = {p[idn], p[idn], s[idn]};
            rnk[idn] = l;
            return;
        }
        u32 mid = (l + r) >> 1;
        // 同じ座標しかない軸で分割すると，両側の探索が必要になる．
        auto cmp = [&p](u32 a, u32 b) { return std::get<D>(p[a]) < std::get<D>(p[b]); };
        if constexpr (K == 2) {
            auto same = [&](u32 a) { return std::get<D>(p[a]) == std::get<D>(p[idx[l]]); };
            if (std::all_of(idx.begin() + l, idx.begin() + r, same)) {
                nth_element(
                    idx.begin() + l, idx.begin() + mid, idx.begin() + r,
                    [&p](u32 a, u32 b) { return std::get<1 - D>(p[a]) < std::get<1 - D>(p[b]); });
            } else
                nth_element(idx.begin() + l, idx.begin() + mid, idx.begin() + r, cmp);
        } else
            nth_element(idx.begin() + l, idx.begin() + mid, idx.begin() + r, cmp);
        build_rec<(D + 1) % K>(p, s, idx, l, mid, x * 2);
        build_rec<(D + 1) % K>(p, s, idx, mid, r, x * 2 + 1);
        d[x].sp = min_pt(d[x * 2].sp, d[x * 2 + 1].sp, KDT_MIS);
        d[x].ep = max_pt(d[x * 2].ep, d[x * 2 + 1].ep, KDT_MIS);
        d[x].val = MS::op(d[x * 2].val, d[x * 2 + 1].val);
    }

   private:
    S prod_rec(const PT &st, const PT &ed, u32 l, u32 r, u32 x) {
        if (cle_pt(st, d[x].sp) && cle_pt(d[x].ep, ed)) return d[x].val;
        if (!cle_pt(d[x].sp, ed) || !cle_pt(st, d[x].ep)) return MS::un();
        u32 mid = (l + r) >> 1;
        push_down(x, mid - l, r - mid);
        return MS::op(prod_rec(st, ed, l, mid, x * 2), prod_rec(st, ed, mid, r, x * 2 + 1));
    }

    void apply_rec(const PT &st, const PT &ed, const A &a, u32 l, u32 r, u32 x) {
        if (cle_pt(st, d[x].sp) && cle_pt(d[x].ep, ed)) {
            apply_at(x, a, r - l);
            return;
        }
        if (!cle_pt(d[x].sp, ed) || !cle_pt(st, d[x].ep)) return;
        u32 mid = (l + r) >> 1;
        push_down(x, mid - l, r - mid);
        apply_rec(st, ed, a, l, mid, x * 2);
        apply_rec(st, ed, a, mid, r, x * 2 + 1);
        d[x].val = MS::op(d[x * 2].val, d[x * 2 + 1].val);
    }

    void set_rec(u32 p, const S &v, u32 l, u32 r, u32 x) {
        if (l + 1 == r) {
            d[x].val = v;
            return;
        }
        u32 mid = (l + r) >> 1;
        push_down(x, mid - l, r - mid);
        if (p < mid)
            set_rec(p, v, l, mid, x * 2);
        else
            set_rec(p, v, mid, r, x * 2 + 1);
        d[x].val = MS::op(d[x * 2].val, d[x * 2 + 1].val);
    }

    S get_rec(u32 p, u32 l, u32 r, u32 x) {
        if (l + 1 == r) return d[x].val;
        u32 mid = (l + r) >> 1;
        push_down(x, mid - l, r - mid);
        if (p < mid) return get_rec(p, l, mid, x * 2);
        return get_rec(p, mid, r, x * 2 + 1);
    }

    template <typename RIt>
    void print_rec(const vec<u32> &idx, u32 l, u32 r, u32 x, RIt o) {
        if (l + 1 == r) {
            o[idx[l]] = d[x].val;
            return;
        }
        u32 mid = (l + r) >> 1;
        push_down(x, mid - l, r - mid);
        print_rec(idx, l, mid, x * 2, o);
        print_rec(idx, mid, r, x * 2 + 1, o);
    }

#undef KDT_MIS
#undef KDT_ARGS
};

using mint = LazyMontgomeryModInt<998244353>;

struct MonoidSum {
    using S = pair<mint, u32>;
    static S op(S a, S b) { return {a.first + b.first, a.second + b.second}; }
    static S un() { return S(); }
};
struct MonoidAffine {
    using S = pair<mint, mint>;
    static S op(const S &a, const S &b) {
        return {a.first * b.first, a.second * b.first + b.second};
    }
    static S un() { return {1, 0}; }
};
struct ActedMonoid {
    using MS = MonoidSum;
    using MA = MonoidAffine;
    static pair<mint, u32> act(const pair<mint, u32> v, const pair<mint, mint> &a, u32) {
        return {v.first * a.first + a.second * v.second, v.second};
    }
};

struct Query {
    u32 op, a, b, c, d, e, f;
};

signed main() {
    using Point = pair<u32, u32>;
    u32 n, q;
    scanf("%u %u", &n, &q);
    vec<Point> pt;
    vec<pair<mint, u32>> v;
    vec<Query> qr(q);
    for (u32 i = 0, x, y, z; i < n; i++) {
        scanf("%u %u %u", &x, &y, &z);
        pt.emplace_back(x, y);
        v.emplace_back(z, 1);
    }
    for (auto &[op, a, b, c, d, e, f] : qr) {
        scanf("%u", &op);
        if (op == 0) {
            scanf("%u %u %u", &a, &b, &c);
            pt.emplace_back(a, b);
            v.emplace_back(0, 0);
            a = pt.size() - 1, b = c;
        } else if (op == 1) {
            scanf("%u %u", &a, &b);
        } else if (op == 2) {
            scanf("%u %u %u %u", &a, &b, &c, &d);
        } else {
            scanf("%u %u %u %u %u %u", &a, &b, &c, &d, &e, &f);
        }
    }
    // どの質問に対しても区別できない座標を同じ区間番号に写す．
    // 同一点の重みも ID ごとに管理するので，点更新に影響しない．
    vector<u32> xs, ys;
    for (auto [op, a, b, c, d, e, f] : qr)
        if (op >= 2) {
            xs.push_back(a);
            xs.push_back(c);
            ys.push_back(b);
            ys.push_back(d);
        }
    sort(xs.begin(), xs.end());
    sort(ys.begin(), ys.end());
    auto X = [&](u32 x) { return u32(upper_bound(xs.begin(), xs.end(), x) - xs.begin()); };
    auto Y = [&](u32 y) { return u32(upper_bound(ys.begin(), ys.end(), y) - ys.begin()); };
    for (auto &[x, y] : pt) {
        x = X(x);
        y = Y(y);
    }
    for (auto &[op, a, b, c, d, e, f] : qr)
        if (op >= 2) {
            a = X(a);
            b = Y(b);
            c = X(c);
            d = Y(d);
        }
    LazyKDTree<Point, ActedMonoid> t(pt.size(), pt, v);
    for (auto [op, a, b, c, d, e, f] : qr) {
        if (op <= 1)
            t.set(a, {b, 1});
        else if (op == 2) {
            printf("%u\n", t.prod({a, b}, {c - 1, d - 1}).first.get());
        } else
            t.apply({a, b}, {c - 1, d - 1}, {e, f});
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
