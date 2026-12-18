#pragma once
#include <bits/stdc++.h>
#include <atcoder/lazysegtree>
#include <atcoder/modint>

// ACL 遅延セグ木チートシート / GNU C++17
// 例番号と名前空間の末尾 2 桁が対応します。競技プログラミング用の単一翻訳単位を想定。
// 0 始まり半開区間 [l,r)。leaf は 1 要素を構築します。空区間の e() と区別してください。
// composition(f,g) は先に g、後で f を適用します。Z は法 998244353 の modint です。
// 例  std::vector<lazy01::S> v(n, lazy01::leaf(0));
//     lazy01::Seg seg(v); seg.apply(0,n,3); auto sum=seg.all_prod().sum;

// 01  加算 → 総和   op など 5 関数の時間上界 O(1)
// 総和と要素数 len を一緒に足し合わせる。全ての要素に d を足すと、総和は d × len だけ増える。
// Seg(n) の各葉は e() なので長さ 0。初期値が全て 0 でも leaf(0) を n 個作る。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy01 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I sum, len; };
using F = I;
S leaf(I x) { return {x, 1}; }
S op(S a, S b) { return {a.sum + b.sum, a.len + b.len}; }
S e() { return {0, 0}; }
S mapping(F f, S s) { return {s.sum + f * s.len, s.len}; }
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy01

// 02  代入 → 総和   op など 5 関数の時間上界 O(1)
// 最後の代入だけが残る。optional の空を「更新なし」とし、0 や負数の代入と区別する。
// f の有無を調べる。値そのものを条件にすると、0 を代入したときに失敗する。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{4});   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy02 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I sum, len; };
using F = optional<I>;
S leaf(I x) { return {x, 1}; }
S op(S a, S b) { return {a.sum + b.sum, a.len + b.len}; }
S e() { return {0, 0}; }
S mapping(F f, S s) {
    if (f) s.sum = (*f) * s.len;
    return s;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy02

// 03  加算 → 最小値とその個数   op など 5 関数の時間上界 O(1)
// 最小値が同じ子だけ個数を足す。一様な加算で最小位置は変わらない。
// 最小値は s.mn。全要素が非負のとき、0 の個数は s.mn == 0 ? s.cnt : 0。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.cnt;
namespace lazy03 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I mn, cnt; };
using F = I;
S leaf(I x) { return {x, 1}; }
S e() { return {0, 0}; }
S op(S a, S b) {
    if (!a.cnt) return b;
    if (!b.cnt) return a;
    if (a.mn != b.mn) return a.mn < b.mn ? a : b;
    return {a.mn, a.cnt + b.cnt};
}
S mapping(F f, S s) {
    if (s.cnt) s.mn += f;
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy03

// 04  加算 → 最大値の最左位置   op など 5 関数の時間上界 O(1)
// 葉に絶対添字を保存する。最大値が同じときは左の子を選ぶ。区間全体の加算では最左位置が変わらない。
// 最大値は s.mx。比較を > にすると同値で右を優先し、最右位置になる。空の位置は −1。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.pos;
namespace lazy04 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I mx; int pos; };
using F = I;
S leaf(I x, int i) { return {x, i}; }
S e() { return {0, -1}; }
S op(S a, S b) {
    if (a.pos < 0) return b;
    if (b.pos < 0) return a;
    return a.mx >= b.mx ? a : b;
}
S mapping(F f, S s) {
    if (s.pos >= 0) s.mx += f;
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy04

// 05  代入・加算 → 総和   op など 5 関数の時間上界 O(1)
// x → a x + b として扱う。a=0 で代入、a=1 で加算。履歴を場合分けせずに合成できる。
// F{0,7} で 7 に代入、F{1,3} で 3 を加算。整数があふれない範囲なら乗算もできる。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{0, 7});   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy05 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I sum, len; };
struct F { I a, b; };
S leaf(I x) { return {x, 1}; }
S op(S l, S r) { return {l.sum + r.sum, l.len + r.len}; }
S e() { return {0, 0}; }
S mapping(F f, S s) { return {f.a * s.sum + f.b * s.len, s.len}; }
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy05

// 06  代入・加算 → 最小値・最大値・総和   op など 5 関数の時間上界 O(1)
// 代入では区間が一様になる。加算では両端の値を同じだけ動かし、総和に長さ倍を足す。
// s.mn、s.mx、s.sum を同時に参照できる。F の a は 0 または 1 とする。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{1, 4});   取得  auto s=seg.prod(l,r); auto ans=s.mx-s.mn;
namespace lazy06 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I mn, mx, sum, n; };
struct F { I a, b; };
S leaf(I x) { return {x, x, x, 1}; }
S e() { return {}; }
S op(S l, S r) {
    if (!l.n) return r;
    if (!r.n) return l;
    return {min(l.mn, r.mn), max(l.mx, r.mx), l.sum + r.sum, l.n + r.n};
}
S mapping(F f, S s) {
    if (!s.n) return s;
    return {f.a * s.mn + f.b, f.a * s.mx + f.b, f.a * s.sum + f.b * s.n,
            s.n};
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy06

// 07  代入 → 最小値と最左位置   op など 5 関数の時間上界 O(1)
// 区間を同じ値で塗ると、最小値の最左位置は区間の左端に戻る。左端 l は別に残す。
// s.mn が最小値、s.at がその最左位置。上書きすると最小位置も変わるため、区間の左端を保持する。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,F{4});   取得  auto s=seg.prod(l,r); auto ans=s.at;
namespace lazy07 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I mn; int l, at; };
using F = optional<I>;
S leaf(I x, int i) { return {x, i, i}; }
S e() { return {0, -1, -1}; }
S op(S a, S b) {
    if (a.l < 0) return b;
    if (b.l < 0 || a.mn <= b.mn) return a;
    return {b.mn, a.l, b.at};
}
S mapping(F f, S s) { return (f && s.l >= 0) ? S{*f, s.l, s.l} : s; }
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy07

// 08  加算 → 異なる第 2 最大値の個数   op など 5 関数の時間上界 O(1)
// 上位 2 種の値と頻度を残す。子の第 3 位以下が親の上位 2 種に入ることはない。
// 最大値 s.v1 の頻度は s.c1。異なる値が 1 種類しかないなら s.c2 は 0。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.c2;
namespace lazy08 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I v1, c1, v2, c2; };
using F = I;
S leaf(I x) { return {x, 1, 0, 0}; }
S e() { return {}; }
S op(S a, S b) {
    S t{};
    auto put = [&](I x, I n) {
        if (!n) return;
        if (!t.c1 || x > t.v1) t = {x, n, t.v1, t.c1};
        else if (x == t.v1) t.c1 += n;
        else if (!t.c2 || x > t.v2) t.v2 = x, t.c2 = n;
        else if (x == t.v2) t.c2 += n;
    };
    put(a.v1, a.c1);
    put(a.v2, a.c2);
    put(b.v1, b.c1);
    put(b.v2, b.c2);
    return t;
}
S mapping(F f, S s) {
    if (s.c1) s.v1 += f;
    if (s.c2) s.v2 += f;
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy08

// 09  chmin → 最大値   op など 5 関数の時間上界 O(1)
// 各値を min(x, c) に置き換える。この写像は単調非減少なので、最大値にも直接作用する。
// この集計は通常の遅延セグ木で閉じる。更新後の総和を出すには別の情報が必要。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s;
namespace lazy09 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using S = I;
using F = I;
S leaf(I x) { return x; }
S op(S a, S b) { return max(a, b); }
S e() { return LLONG_MIN; }
S mapping(F f, S s) { return min(s, f); }
F composition(F f, F g) { return min(f, g); }
F id() { return LLONG_MAX; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy09

// 10  chmax → 最小値   op など 5 関数の時間上界 O(1)
// 各値を max(x, c) に置き換える。この写像は単調非減少なので、最小値にも直接作用する。
// この集計は通常の遅延セグ木で閉じる。更新後の総和を出すには別の情報が必要。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s;
namespace lazy10 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using S = I;
using F = I;
S leaf(I x) { return x; }
S op(S a, S b) { return min(a, b); }
S e() { return LLONG_MAX; }
S mapping(F f, S s) { return max(s, f); }
F composition(F f, F g) { return max(f, g); }
F id() { return LLONG_MIN; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy10

// 11  加算・chmin・chmax → 最小値・最大値   op など 5 関数の時間上界 O(1)
// F は「d を足してから [lo,hi] へ丸める」操作。合成後の上下限は古い上下限に新しい操作を適用して得る。
// 加算は F{d,-B,B}、chmin は F{0,-B,c}、chmax は F{0,c,B}。無限端点 ±B を除き、途中の値や累積加算も絶対値 B 未満で使う。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{3, -2, 6});   取得  auto s=seg.prod(l,r); auto ans=s.mx-s.mn;
namespace lazy11 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr I B = 1LL << 60;
struct S { I mn, mx; };
struct F { I d, lo, hi; };
S leaf(I x) { return {x, x}; }
S e() { return {B, -B}; }
S op(S a, S b) { return {min(a.mn, b.mn), max(a.mx, b.mx)}; }
I act(F f, I x) {
    if (x != -B && x != B) x += f.d;
    return clamp(x, f.lo, f.hi);
}
S mapping(F f, S s) {
    if (s.mn > s.mx) return s;
    return {act(f, s.mn), act(f, s.mx)};
}
F composition(F f, F g) { return {g.d + f.d, act(f, g.lo), act(f, g.hi)}; }
F id() { return {0, -B, B}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy11

// 12  符号付きアフィン → 最小値・最大値   op など 5 関数の時間上界 O(1)
// a が負なら大小が反転する。両端を別々に写してから並べ直すと、代入 a=0 も統一できる。
// F{-1,0} で符号反転。|a| が 2 以上なら短い更新列でも積のオーバーフローに注意。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{-1, 2});   取得  auto s=seg.prod(l,r); auto ans=s.mx;
namespace lazy12 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I mn, mx; };
struct F { I a, b; };
S leaf(I x) { return {x, x}; }
S e() { return {LLONG_MAX, LLONG_MIN}; }
S op(S l, S r) { return {min(l.mn, r.mn), max(l.mx, r.mx)}; }
S mapping(F f, S s) {
    if (s.mn > s.mx) return s;
    I x = f.a * s.mn + f.b, y = f.a * s.mx + f.b;
    return {min(x, y), max(x, y)};
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy12

// 13  加算・代入・chmax → 履歴を含む最大値   op など 5 関数の時間上界 O(1)
// 各時点の写像を max(x+d,b) で表す。現在値 now と途中の最大値 peak を組にして過去を子に伝える。
// 加算は add(d)、代入は put(x)、chmax は raise_to(x)。初期値も履歴に含む。−B は使わず、累積値の絶対値を B 未満とする。
// 葉  leaf(x[i])    更新  seg.apply(l,r,add(9));   取得  auto s=seg.prod(l,r); auto ans=s.hist;
namespace lazy13 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr I B = 1LL << 60;
struct S { I mx, hist; };
struct T { I d = 0, b = -B; };
struct F { T now, peak; };
F add(I d) { return {{d, -B}, {max(0LL, d), -B}}; }
F put(I x) { return {{-B, x}, {0, x}}; }
F raise_to(I x) { return {{0, x}, {0, x}}; }
S leaf(I x) { return {x, x}; }
S e() { return {-B, -B}; }
S op(S a, S b) { return {max(a.mx, b.mx), max(a.hist, b.hist)}; }
I inc(I a, I b) { return a == -B || b == -B ? -B : a + b; }
I val(T f, I x) { return max(inc(f.d, x), f.b); }
T after(T f, T g) { return {inc(f.d, g.d), val(f, g.b)}; }
S mapping(F f, S s) {
    if (s.mx == -B) return s;
    return {val(f.now, s.mx), max(s.hist, val(f.peak, s.mx))};
}
F composition(F f, F g) {
    T t = after(f.peak, g.now);
    return {after(f.now, g.now), {max(g.peak.d, t.d), max(g.peak.b, t.b)}};
}
F id() { return {}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy13

// 14  加算 → 後の値と前の値の差の最大   op など 5 関数の時間上界 O(1)
// 最大の上昇幅を左右それぞれで取る場合と、左で買い右で売る場合に分ける。区間内での差は平行移動に不変。
// 添字 i ≤ j を許しているので、単調減少なら答えは 0。左右の順序を入れ替えない。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.gain;
namespace lazy14 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I mn, mx, gain; };
using F = I;
S e() { return {LLONG_MAX, LLONG_MIN, 0}; }
S leaf(I x) { return {x, x, 0}; }
S op(S a, S b) {
    if (a.mn > a.mx) return b;
    if (b.mn > b.mx) return a;
    return {min(a.mn, b.mn), max(a.mx, b.mx),
            max({a.gain, b.gain, b.mx - a.mn})};
}
S mapping(F f, S s) {
    if (s.mn <= s.mx) s.mn += f, s.mx += f;
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy14

// 15  整数アフィン → 最大公約数   op など 5 関数の時間上界 O(log V)
// 全要素の GCD は「先頭値と隣接差の GCD」。加算は差を保ち、倍率 a は差の GCD を |a| 倍にする。
// 両端を持つので境界の差を合成できる。gcd(0,0) は 0。全ての絶対値・差・積を I に収める。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{1, 6});   取得  auto s=seg.prod(l,r); auto ans=gcd(s.l, s.d);
namespace lazy15 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I l, r, d; bool ok; };
struct F { I a, b; };
S e() { return {}; }
S leaf(I x) { return {x, x, 0, true}; }
S op(S p, S q) {
    if (!p.ok) return q;
    if (!q.ok) return p;
    return {p.l, q.r, gcd(gcd(p.d, q.d), q.l - p.r), true};
}
S mapping(F f, S s) {
    if (!s.ok) return s;
    return {f.a * s.l + f.b, f.a * s.r + f.b, abs(f.a) * s.d, true};
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy15

// 16  乗算・代入 → GCD と LCM   op など 5 関数の時間上界 O(log V)
// 非空区間の値を全て a 倍すると、GCD も LCM も |a| 倍。代入すればどちらも代入値の絶対値にそろう。
// LCM は特にあふれやすい。lcm(0,x)=0。中間値とタグの積まで I に収まる場合に限定。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{false, 2});   取得  auto s=seg.prod(l,r); auto ans=s.lc;
namespace lazy16 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I gc, lc; bool ok; };
struct F { bool put; I v; };
S leaf(I x) { return {abs(x), abs(x), true}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.ok) return b;
    if (!b.ok) return a;
    return {gcd(a.gc, b.gc), lcm(a.lc, b.lc), true};
}
S mapping(F f, S s) {
    if (!s.ok) return s;
    if (f.put) return leaf(f.v);
    return {s.gc * abs(f.v), s.lc * abs(f.v), true};
}
F composition(F f, F g) { return f.put ? f : F{g.put, f.v * g.v}; }
F id() { return {false, 1}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy16

// 17  アフィン変換 → 総和 mod 998244353   op など 5 関数の時間上界 O(1)
// x → ax+b の総和は aΣx+b n。新しい変換を左から合成する。Z は ACL の modint998244353。
// 整数で出力するときは s.sum.val()。F{0,c} は代入、F{1,c} は加算、F{c,0} は乗算。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{2, 3});   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy17 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z sum, n; };
struct F { Z a, b; };
S leaf(I x) { return {x, 1}; }
S op(S l, S r) { return {l.sum + r.sum, l.n + r.n}; }
S e() { return {}; }
S mapping(F f, S s) { return {f.a * s.sum + f.b * s.n, s.n}; }
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy17

// 18  アフィン変換 → 二乗和と分散の計算   op など 5 関数の時間上界 O(1)
// 更新後の二乗を展開する。二乗和を先に計算すれば、右辺に古い総和を使える。
// 取得例は二乗和。分散は (n × sq − sum²) / n²。剰余で割るには n が法の倍数でないことが必要。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{2, 3});   取得  auto s=seg.prod(l,r); auto ans=s.sq;
namespace lazy18 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z n, sum, sq; };
struct F { Z a, b; };
S leaf(Z x) { return {1, x, x * x}; }
S e() { return {}; }
S op(S l, S r) { return {l.n + r.n, l.sum + r.sum, l.sq + r.sq}; }
S mapping(F f, S s) {
    Z a = f.a, b = f.b;
    s.sq = a * a * s.sq + 2 * a * b * s.sum + b * b * s.n;
    s.sum = a * s.sum + b * s.n;
    return s;
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy18

// 19  アフィン変換 → 三乗和   op など 5 関数の時間上界 O(1)
// (ax+b)³ の展開には 0 次から 3 次のべき和が必要。s.p は 1 次、s.q は 2 次、s.c は 3 次。
// 同じ区間の二乗和も s.q から得られる。どの次数も更新前の値を参照する。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{2, 3});   取得  auto s=seg.prod(l,r); auto ans=s.c;
namespace lazy19 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z n, p, q, c; };
struct F { Z a, b; };
S leaf(Z x) { return {1, x, x * x, x * x * x}; }
S e() { return {}; }
S op(S l, S r) { return {l.n + r.n, l.p + r.p, l.q + r.q, l.c + r.c}; }
S mapping(F f, S s) {
    Z a = f.a, b = f.b;
    return {s.n, a * s.p + b * s.n,
            a * a * s.q + 2 * a * b * s.p + b * b * s.n,
            a * a * a * s.c + 3 * a * a * b * s.q + 3 * a * b * b * s.p +
                b * b * b * s.n};
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy19

// 20  2 列を別々にアフィン変換 → 内積 Σxy   op など 5 関数の時間上界 O(1)
// x → ax+b、y → cy+d。変換後の積を展開し、Σxy, Σx, Σy, n の線形結合にする。
// 片方だけ更新するなら、他方を恒等変換 (1,0) にする。両方に加算する場合も同じ式でよい。
// 葉  leaf(x[i], y[i])    更新  seg.apply(l,r,F{1, 3, 1, 0});   取得  auto s=seg.prod(l,r); auto ans=s.xy;
namespace lazy20 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z n, x, y, xy; };
struct F { Z a, b, c, d; };
S leaf(Z x, Z y) { return {1, x, y, x * y}; }
S e() { return {}; }
S op(S l, S r) { return {l.n + r.n, l.x + r.x, l.y + r.y, l.xy + r.xy}; }
S mapping(F f, S s) {
    auto [a, b, c, d] = f;
    return {s.n, a * s.x + b * s.n, c * s.y + d * s.n,
            a * c * s.xy + a * d * s.x + b * c * s.y + b * d * s.n};
}
F composition(F f, F g) {
    return {f.a * g.a, f.a * g.b + f.b, f.c * g.c, f.c * g.d + f.d};
}
F id() { return {1, 0, 1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy20

// 21  2 列の線形変換 → 各列の総和   op など 5 関数の時間上界 O(1)
// 縦ベクトル (x,y) に 2×2 行列を左から掛ける。同じ行列を区間のベクトル和に掛けてよい。
// F{0,1,1,0} で 2 列を交換。F{1,1,0,1} で x に y を加算。行列積は一般に非可換。
// 葉  leaf(x[i], y[i])    更新  seg.apply(l,r,F{1, 1, 0, 1});   取得  auto s=seg.prod(l,r); auto ans=s.x;
namespace lazy21 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z x, y; };
struct F { Z a, b, c, d; };
S leaf(Z x, Z y) { return {x, y}; }
S e() { return {}; }
S op(S l, S r) { return {l.x + r.x, l.y + r.y}; }
S mapping(F f, S s) {
    return {f.a * s.x + f.b * s.y, f.c * s.x + f.d * s.y};
}
F composition(F f, F g) {
    return {f.a * g.a + f.b * g.c, f.a * g.b + f.b * g.d,
            f.c * g.a + f.d * g.c, f.c * g.b + f.d * g.d};
}
F id() { return {1, 0, 0, 1}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy21

// 22  乗算・代入 → 区間積   op など 5 関数の時間上界 O(log n)
// 全項を c 倍すると積は c の区間長乗倍。全て c にした場合は c の区間長乗そのものになる。
// 空積は 1。逆元を使わないので 0 の代入も安全。pow があるため通常の操作は上界 O(log² n)。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{false, 2});   取得  auto s=seg.prod(l,r); auto ans=s.prod;
namespace lazy22 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z prod; int n; };
struct F { bool put; Z c; };
S leaf(Z x) { return {x, 1}; }
S e() { return {1, 0}; }
S op(S a, S b) { return {a.prod * b.prod, a.n + b.n}; }
S mapping(F f, S s) {
    return {(f.put ? Z(1) : s.prod) * f.c.pow(s.n), s.n};
}
F composition(F f, F g) { return f.put ? f : F{g.put, f.c * g.c}; }
F id() { return {false, 1}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy22

// 23  アフィン変換 → 異なる 2 項の積の和   op など 5 関数の時間上界 O(1)
// i < j の積を足す。左右をまたぐ積の和は左右の総和の積。変換後の一次項では各要素が n−1 回現れる。
// 全ての順序付きペアが必要なら 2 倍する。自分自身との積は含まない。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{2, 3});   取得  auto s=seg.prod(l,r); auto ans=s.pairSum;
namespace lazy23 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z n, sum, pairSum; };
struct F { Z a, b; };
S leaf(Z x) { return {1, x, 0}; }
S e() { return {}; }
S op(S l, S r) {
    return {l.n + r.n, l.sum + r.sum,
            l.pairSum + r.pairSum + l.sum * r.sum};
}
S mapping(F f, S s) {
    Z a = f.a, b = f.b, n = s.n;
    return {n, a * s.sum + b * n,
            a * a * s.pairSum + a * b * (n - 1) * s.sum +
                b * b * n * (n - 1) / 2};
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy23

// 24  アフィン変換 → 任意の K 次までのべき和   op など 5 関数の時間上界 O(K²)
// s[j] に j 乗和、s[0] に要素数を置く。二項定理を使い、全ての次数をまとめて変換する。
// K を変更して使う。1 回の結合は O(K)、作用は O(K²)。係数表は割り算なしで作れる。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{2, 3});   取得  auto s=seg.prod(l,r); auto ans=s[K];
namespace lazy24 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 5;
using S = array<Z, K + 1>;
struct F { Z a, b; };
S leaf(Z x) {
    S s{};
    s[0] = 1;
    for (int j = 1; j <= K; j++) s[j] = s[j - 1] * x;
    return s;
}
S e() { return {}; }
S op(S a, S b) {
    for (int j = 0; j <= K; j++) a[j] += b[j];
    return a;
}
S mapping(F f, S s) {
    S t{}, p{};
    p[0] = 1;
    for (int j = 0; j <= K; j++) {
        for (int k = 0; k <= j; k++) t[j] += p[k] * s[k];
        if (j < K) {
            for (int k = j + 1; k > 0; k--)
                p[k] = p[k] * f.b + p[k - 1] * f.a;
            p[0] *= f.b;
        }
    }
    return t;
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy24

// 25  等差数列を加算 → 総和   op など 5 関数の時間上界 O(1)
// 各位置に a i+b を加える。添字の総和 idx を葉から集約すれば、区間の境界を mapping に渡さずに済む。
// 左端 l で初項 c、公差 d にするタグは F{d,c−d*l}。積は long long で計算する。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,F{2, 1});   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy25 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I sum, idx, n; };
S leaf(I x, I i) { return {x, i, 1}; }
S e() { return {}; }
S op(S a, S b) { return {a.sum + b.sum, a.idx + b.idx, a.n + b.n}; }
struct F { I a, b; };
S mapping(F f, S s) {
    s.sum += f.a * s.idx + f.b * s.n;
    return s;
}
F composition(F f, F g) { return {g.a + f.a, g.b + f.b}; }
F id() { return {0, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy25

// 26  等差数列を代入 → 総和   op など 5 関数の時間上界 O(1)
// 各位置を a i+b に置き換える。添字と長さは更新しないので、何度上書きしても使える。
// F{true,0,0} は全て 0 にする代入。F{} は何もしない。区間ごとのローカル添字は定数項へ移す。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,F{true, 2, -1});   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy26 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I sum, idx, n; };
S leaf(I x, I i) { return {x, i, 1}; }
S e() { return {}; }
S op(S a, S b) { return {a.sum + b.sum, a.idx + b.idx, a.n + b.n}; }
struct F { bool put; I a, b; };
S mapping(F f, S s) {
    if (f.put) s.sum = f.a * s.idx + f.b * s.n;
    return s;
}
F composition(F f, F g) { return f.put ? f : g; }
F id() { return {}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy26

// 27  二次式を加算 → 総和   op など 5 関数の時間上界 O(1)
// a i²+b i+c を加える。Σi²、Σi、長さも加法で集約するため、多項式の次数を増やしても同じ設計になる。
// (i−l)² を加えるなら F{1,-2*Z(l),Z(l)*l}。積の計算前に Z へ変換しておく。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,F{1, -2, 1});   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy27 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z sum, i2, i1, n; };
struct F { Z a, b, c; };
S leaf(Z x, Z i) { return {x, i * i, i, 1}; }
S e() { return {}; }
S op(S a, S b) {
    return {a.sum + b.sum, a.i2 + b.i2, a.i1 + b.i1, a.n + b.n};
}
S mapping(F f, S s) {
    s.sum += f.a * s.i2 + f.b * s.i1 + f.c * s.n;
    return s;
}
F composition(F f, F g) { return {g.a + f.a, g.b + f.b, g.c + f.c}; }
F id() { return {}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy27

// 28  値と添字の一次式 → 総和と Σix   op など 5 関数の時間上界 O(1)
// 各値を a x + b i + c に変換する。さらに i を掛けて集約すると、Σix の計算に Σi² が必要になる。
// 区間内での 0 始まりの重み付き和は s.ix − l × s.sum。添字を掛けるのは更新前の x。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,F{2, 1, -3});   取得  auto s=seg.prod(l,r); auto ans=s.ix;
namespace lazy28 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z sum, ix, n, i1, i2; };
struct F { Z a, b, c; };
S leaf(Z x, Z i) { return {x, i * x, 1, i, i * i}; }
S e() { return {}; }
S op(S a, S b) {
    return {a.sum + b.sum, a.ix + b.ix, a.n + b.n, a.i1 + b.i1,
            a.i2 + b.i2};
}
S mapping(F f, S s) {
    s.ix = f.a * s.ix + f.b * s.i2 + f.c * s.i1;
    s.sum = f.a * s.sum + f.b * s.i1 + f.c * s.n;
    return s;
}
F composition(F f, F g) {
    return {f.a * g.a, f.a * g.b + f.b, f.a * g.c + f.c};
}
F id() { return {1, 0, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy28

// 29  加算 → 左端から 1,2,… の重み付き和   op など 5 関数の時間上界 O(1)
// 各部分列の先頭の係数を 1 にそろえる。右列を結合すると、右列全体の重みが左の長さだけ大きくなる。
// 取得は Σ(i−l+1)x[i]。問い合わせごとに原点が変わっても、絶対添字を保持する必要がない。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.w;
namespace lazy29 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I sum, w, n; };
using F = I;
S leaf(I x) { return {x, x, 1}; }
S e() { return {}; }
S op(S a, S b) {
    return {a.sum + b.sum, a.w + b.w + a.n * b.sum, a.n + b.n};
}
S mapping(F f, S s) {
    I n = s.n;
    return {s.sum + f * n, s.w + f * (n * (n + 1) / 2), n};
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy29

// 30  加算 → 左端が正の交代和   op など 5 関数の時間上界 O(1)
// 左が奇数長なら右の符号を全て反転して結合。一律加算の影響は偶数長なら打ち消し合う。
// x[l] − x[l+1] + x[l+2] − … を返す。全列で添字の符号を固定する場合、l が奇数なら答えを反転。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.alt;
namespace lazy30 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I alt; bool odd; };
using F = I;
S leaf(I x) { return {x, true}; }
S e() { return {}; }
S op(S a, S b) {
    return {a.alt + (a.odd ? -b.alt : b.alt), a.odd != b.odd};
}
S mapping(F f, S s) { return {s.alt + (s.odd ? f : 0), s.odd}; }
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy30

// 31  アフィン変換 → 固定重み付き和 Σxy   op など 5 関数の時間上界 O(1)
// 重み y は固定。長さの代わりに重みの和を保存する。座標圧縮した区間の幅を重みとしてもよい。
// x を更新しても y は変化しない。両方の列に更新がある場合は 20 番の内積を使う。
// 葉  leaf(x[i], y[i])    更新  seg.apply(l,r,F{-1, 2});   取得  auto s=seg.prod(l,r); auto ans=s.wx;
namespace lazy31 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I w, wx; };
struct F { I a, b; };
S leaf(I x, I y) { return {y, x * y}; }
S e() { return {}; }
S op(S l, S r) { return {l.w + r.w, l.wx + r.wx}; }
S mapping(F f, S s) { return {s.w, f.a * s.wx + f.b * s.w}; }
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy31

// 32  添字の剰余別に加算 → 総和   op など 5 関数の時間上界 O(K)
// i mod K ごとの要素数を固定情報として持つ。周期的な更新列と個数ベクトルの内積が総和の増分。
// 相対添字で係数 p を指定するなら f[j]=p[(j−l%K+K)%K]。K は小さい定数を想定する。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,F{1, 0, -1});   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy32 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 3;
using F = array<I, K>;
struct S { I sum; F n; };
S leaf(I x, int i) {
    S s{x, {}};
    s.n[i % K] = 1;
    return s;
}
S e() { return {}; }
S op(S a, S b) {
    a.sum += b.sum;
    for (int j = 0; j < K; j++) a.n[j] += b.n[j];
    return a;
}
S mapping(F f, S s) {
    for (int j = 0; j < K; j++) s.sum += f[j] * s.n[j];
    return s;
}
F composition(F f, F g) {
    for (int j = 0; j < K; j++) f[j] += g[j];
    return f;
}
F id() { return {}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy32

// 33  0/1 反転 → 1 の個数   op など 5 関数の時間上界 O(1)
// 1 の個数を区間長から引くと 0 の個数になる。反転を 2 回行うと初期状態に戻る。
// 0 の個数は s.n−s.one。1 の位置を探すときは max_right と組み合わせる。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.one;
namespace lazy33 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I one, n; };
using F = bool;
S leaf(I x) { return {x, 1}; }
S op(S a, S b) { return {a.one + b.one, a.n + b.n}; }
S e() { return {}; }
S mapping(F f, S s) {
    if (f) s.one = s.n - s.one;
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy33

// 34  0/1 代入・反転 → 1 の個数   op など 5 関数の時間上界 O(1)
// 更新を 0 の行き先 z と 1 の行き先 o で持つ。2 通りそれぞれについて、先に g を適用してから f を適用する。
// F{0,0} は全て 0、F{1,1} は全て 1、F{1,0} は反転。F{0,1} が恒等写像。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{1, 0});   取得  auto s=seg.prod(l,r); auto ans=s.one;
namespace lazy34 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct F { int z, o; };
int act(F f, int x) { return x ? f.o : f.z; }
F composition(F f, F g) { return {act(f, g.z), act(f, g.o)}; }
F id() { return {0, 1}; }
struct S { I one, n; };
S leaf(I x) { return {x, 1}; }
S e() { return {}; }
S op(S a, S b) { return {a.one + b.one, a.n + b.n}; }
S mapping(F f, S s) { return {f.z * (s.n - s.one) + f.o * s.one, s.n}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy34

// 35  各要素に XOR → 区間 XOR   op など 5 関数の時間上界 O(1)
// 同じマスクを偶数回 XOR すると消える。区間長の偶奇だけを残せばよい。
// 長さが偶数のノードも子に更新を渡す必要がある。親の集計値が変わらなくても apply は行う。
// 葉  leaf(x[i])    更新  seg.apply(l,r,11);   取得  auto s=seg.prod(l,r); auto ans=s.v;
namespace lazy35 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = U;
struct S { U v; bool odd; };
S leaf(U x) { return {x, true}; }
S e() { return {}; }
S op(S a, S b) { return {a.v ^ b.v, a.odd != b.odd}; }
S mapping(F f, S s) {
    if (s.odd) s.v ^= f;
    return s;
}
F composition(F f, F g) { return f ^ g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy35

// 36  各要素に XOR → 整数の総和   op など 5 関数の時間上界 O(K)
// 各ビットの 1 の個数 c を持つ。マスクが 1 の桁だけ c を n−c に交換し、桁の重みを掛けて足す。
// 値とマスクは 0 以上 2^K 未満。K を増やす際は総和の型とメモリ量を確認する。
// 葉  leaf(x[i])    更新  seg.apply(l,r,11);   取得  auto s=seg.prod(l,r); auto ans=value(s);
namespace lazy36 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 6;
struct S { I n, c[K]; };
S leaf(U x) {
    S s{1, {}};
    for (int j = 0; j < K; j++) s.c[j] = (x >> j) & 1;
    return s;
}
S e() { return {}; }
S op(S a, S b) {
    a.n += b.n;
    for (int j = 0; j < K; j++) a.c[j] += b.c[j];
    return a;
}
using F = U;
S mapping(F f, S s) {
    for (int j = 0; j < K; j++)
        if ((f >> j) & 1) s.c[j] = s.n - s.c[j];
    return s;
}
F composition(F f, F g) { return f ^ g; }
F id() { return 0; }
I value(S s) {
    I t = 0;
    for (int j = 0; j < K; j++) t += s.c[j] * (1LL << j);
    return t;
}
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy36

// 37  AND・OR → 区間 AND と OR   op など 5 関数の時間上界 O(1)
// 各桁を残すか、0 または 1 に固定する。更新後の値は (x & keep) | one。AND と OR の両方に同じ変換が効く。
// AND m は F{m,0}、OR m は F{~U(0),m}。非空区間で s.a ^ s.o は 0 と 1 が混在する桁のマスク。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{~U(0), 9});   取得  auto s=seg.prod(l,r); auto ans=s.a^s.o;
namespace lazy37 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { U a, o; bool valid; };
struct F { U keep, one; };
U act(F f, U x) { return (x & f.keep) | f.one; }
S leaf(U x) { return {x, x, true}; }
S e() { return {~U(0), 0, false}; }
S op(S a, S b) { return {a.a & b.a, a.o | b.o, a.valid || b.valid}; }
S mapping(F f, S s) {
    if (!s.valid) return s;
    return {act(f, s.a), act(f, s.o), true};
}
F composition(F f, F g) { return {g.keep & f.keep, act(f, g.one)}; }
F id() { return {~U(0), 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy37

// 38  AND・OR・XOR・代入 → 整数の総和   op など 5 関数の時間上界 O(K)
// 各ビットの真理値表を 2 個の整数に並べる。z は入力が 0 のときの出力、o は入力が 1 のときの出力。
// AND m は {0,m}、OR m は {m,~U(0)}、XOR m は {m,~m}、代入 m は {m,m}。下位 K ビットだけを扱う。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{7, ~U(7)});   取得  auto s=seg.prod(l,r); auto ans=value(s);
namespace lazy38 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 6;
struct S { I n, c[K]; };
S leaf(U x) {
    S s{1, {}};
    for (int j = 0; j < K; j++) s.c[j] = (x >> j) & 1;
    return s;
}
S e() { return {}; }
S op(S a, S b) {
    a.n += b.n;
    for (int j = 0; j < K; j++) a.c[j] += b.c[j];
    return a;
}
struct F { U z, o; };
U act(F f, U x) { return (~x & f.z) | (x & f.o); }
S mapping(F f, S s) {
    for (int j = 0; j < K; j++) {
        I c = s.c[j];
        s.c[j] = ((f.z >> j) & 1) * (s.n - c) + ((f.o >> j) & 1) * c;
    }
    return s;
}
F composition(F f, F g) { return {act(f, g.z), act(f, g.o)}; }
F id() { return {0, ~U(0)}; }
I value(S s) {
    I t = 0;
    for (int j = 0; j < K; j++) t += s.c[j] * (1LL << j);
    return t;
}
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy38

// 39  0/1 反転 → 転倒数   op など 5 関数の時間上界 O(1)
// 左にある 1 と右にある 0 の組が境界をまたぐ転倒。反転すると 10 と 01 が入れ替わる。
// 0 と 1 の全ペア数は z×o。転倒数は区間長の二乗に比例し得るので long long を使う。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.inv;
namespace lazy39 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I z, o, inv; };
using F = bool;
S leaf(I x) { return {1 - x, x, 0}; }
S e() { return {}; }
S op(S a, S b) { return {a.z + b.z, a.o + b.o, a.inv + b.inv + a.o * b.z}; }
S mapping(F f, S s) {
    if (f) s = {s.o, s.z, s.z * s.o - s.inv};
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy39

// 40  各要素に XOR → 部分集合 XOR の最大値   op など 5 関数の時間上界 O(K²)
// 代表値 p と、各要素との差 x XOR p の線形基底を持つ。一斉 XOR は差に影響せず、代表値だけが変わる。
// 値とマスクは 0 以上 2^K 未満。偶数個の XOR は差の張る空間、奇数個ならさらに p を XOR する。基底は同じ空間を表せば同一視する。
// 葉  leaf(x[i])    更新  seg.apply(l,r,11);   取得  auto s=seg.prod(l,r); auto ans=best(s);
namespace lazy40 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 6;
using F = U;
struct S { bool has; U p, b[K]; };
S e() { return {}; }
S leaf(U x) { return {true, x, {}}; }
void insert_vec(S& s, U x) {
    for (int j = K - 1; j >= 0; j--)
        if ((x >> j) & 1) {
            if (!s.b[j]) { s.b[j] = x; return; }
            x ^= s.b[j];
        }
}
S op(S a, S b) {
    if (!a.has) return b;
    if (!b.has) return a;
    insert_vec(a, a.p ^ b.p);
    for (U x : b.b) if (x) insert_vec(a, x);
    return a;
}
U best(S s) {
    U x = 0, y = s.p;
    for (int j = K - 1; j >= 0; j--) {
        x = max(x, x ^ s.b[j]);
        y = max(y, y ^ s.b[j]);
    }
    return max(x, y);
}
S mapping(F f, S s) {
    if (s.has) s.p ^= f;
    return s;
}
F composition(F f, F g) { return f ^ g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy40

// 41  0/1 反転 → 1 が連続する最大長   op など 5 関数の時間上界 O(1)
// 0 と 1 の両方について、先頭からの長さ、末尾までの長さ、区間内の最長を持つ。反転は 2 組の交換。
// 左右をつなぐ候補は左の末尾長＋右の先頭長。先頭長を伸ばせるのは左全体が同じ値のとき。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.a[1].best;
namespace lazy41 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = bool;
struct Run { int pre, suf, best; };
struct S { int n; Run a[2]; };
S leaf(I x) {
    S s{1, {}};
    s.a[x] = {1, 1, 1};
    return s;
}
S e() { return {}; }
S op(S a, S b) {
    S s{a.n + b.n, {}};
    for (int j = 0; j < 2; j++) {
        auto x = a.a[j], y = b.a[j];
        s.a[j] = {x.pre + (x.pre == a.n ? y.pre : 0),
                  y.suf + (y.suf == b.n ? x.suf : 0),
                  max({x.best, y.best, x.suf + y.pre})};
    }
    return s;
}
S mapping(F f, S s) {
    if (f) swap(s.a[0], s.a[1]);
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy41

// 42  代入 → 同じ値が連続する最大長   op など 5 関数の時間上界 O(1)
// 境界の 2 値が等しければ、左右の連続部分をつなげる。区間全体への代入では全長が答えになる。
// 文字列なら文字を整数に変換して渡す。値の種類数に依存しない。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{4});   取得  auto s=seg.prod(l,r); auto ans=s.best;
namespace lazy42 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { int n, pre, suf, best; I l, r; };
S leaf(I x) { return {1, 1, 1, 1, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    S s{a.n + b.n, a.pre, b.suf, max(a.best, b.best), a.l, b.r};
    if (a.r == b.l) {
        if (a.pre == a.n) s.pre += b.pre;
        if (b.suf == b.n) s.suf += a.suf;
        s.best = max(s.best, a.suf + b.pre);
    }
    return s;
}
using F = optional<I>;
S mapping(F f, S s) {
    if (f && s.n) return {s.n, s.n, s.n, s.n, *f, *f};
    return s;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy42

// 43  0/1 反転 → 交互列の最大長   op など 5 関数の時間上界 O(1)
// 区間内の隣接する 2 値の一致・不一致は一斉反転で変わらない。変わるのは外側との接続条件。
// 区間全体が交互列かを判定するなら s.best == s.n。1 要素は常に交互列。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.best;
namespace lazy43 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { int n, pre, suf, best; I l, r; };
S leaf(I x) { return {1, 1, 1, 1, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    S s{a.n + b.n, a.pre, b.suf, max(a.best, b.best), a.l, b.r};
    if (a.r != b.l) {
        if (a.pre == a.n) s.pre += b.pre;
        if (b.suf == b.n) s.suf += a.suf;
        s.best = max(s.best, a.suf + b.pre);
    }
    return s;
}
using F = bool;
S mapping(F f, S s) {
    if (f && s.n) {
        s.l ^= 1;
        s.r ^= 1;
    }
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy43

// 44  加算 → 隣り合う同値ペア数   op など 5 関数の時間上界 O(1)
// 同じ値を加えると区間内の等号が保存される。連結時に左右の境界の 1 ペアを調べればよい。
// 連続する同じ値をまとめたランの個数は s.n−s.eq。アルファベットの巡回シフトにも応用できる。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.eq;
namespace lazy44 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { int n, eq; I l, r; };
S leaf(I x) { return {1, 0, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    return {a.n + b.n, a.eq + b.eq + (a.r == b.l), a.l, b.r};
}
using F = I;
S mapping(F f, S s) {
    if (s.n) {
        s.l += f;
        s.r += f;
    }
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy44

// 45  0/1 代入・反転 → 単調非減少な最長連続区間   op など 5 関数の時間上界 O(1)
// 0 が続いてから 1 が続く部分と、その逆向きの両方を保持する。反転で大小関係が逆になる。
// 連続区間なので境界の接続判定が必要。途中の要素を飛ばせる問題は次の例を参照。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{1, 0});   取得  auto s=seg.prod(l,r); auto ans=s.up.best;
namespace lazy45 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct F { int z, o; };
int act(F f, int x) { return x ? f.o : f.z; }
F composition(F f, F g) { return {act(f, g.z), act(f, g.o)}; }
F id() { return {0, 1}; }
struct Run { int p, t, best; };
struct S { int n, l, r; Run up, dn; };
S leaf(int x) { return {1, x, x, {1, 1, 1}, {1, 1, 1}}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    auto join = [&](Run x, Run y, bool ok) {
        return Run{x.p + (ok && x.p == a.n ? y.p : 0),
                   y.t + (ok && y.t == b.n ? x.t : 0),
                   max({x.best, y.best, ok ? x.t + y.p : 0})};
    };
    return {a.n + b.n, a.l, b.r, join(a.up, b.up, a.r <= b.l),
            join(a.dn, b.dn, a.r >= b.l)};
}
S mapping(F f, S s) {
    if (!s.n) return s;
    if (f.z == f.o) s.up = s.dn = {s.n, s.n, s.n};
    else if (f.z) swap(s.up, s.dn);
    s.l = act(f, s.l);
    s.r = act(f, s.r);
    return s;
}
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy45

// 46  0/1 反転 → 単調非減少な最長部分列   op など 5 関数の時間上界 O(1)
// 0 を選ぶ側と 1 を選ぶ側の切れ目は左右いずれかにある。左で切るなら左の最適値に右の 1 を全て足す。
// 要素のスキップを許す。up は 0…01…1、dn は 1…10…0。片方の文字だけでもよい。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.up;
namespace lazy46 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = bool;
struct S { int z, o, up, dn; };
S leaf(int x) { return {1 - x, x, 1, 1}; }
S e() { return {}; }
S op(S a, S b) {
    return {a.z + b.z, a.o + b.o, max(a.up + b.o, a.z + b.up),
            max(a.dn + b.z, a.o + b.dn)};
}
S mapping(F f, S s) {
    if (f) {
        swap(s.z, s.o);
        swap(s.up, s.dn);
    }
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy46

// 47  文字を巡回シフト → 各文字の出現回数   op など 5 関数の時間上界 O(K)
// 文字 0,…,K−1 を個数の配列で持つ。シフトは配列の巡回移動になる。
// 英小文字なら K=26、葉には文字から a のコードを引いた値を入れる。負のシフトにも対応。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s[0];
namespace lazy47 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 4;
using S = array<int, K>;
using F = int;
S leaf(int x) {
    S s{};
    s[x] = 1;
    return s;
}
S e() { return {}; }
S op(S a, S b) {
    for (int j = 0; j < K; j++) a[j] += b[j];
    return a;
}
int norm_k(int x) { return (x % K + K) % K; }
S mapping(F f, S s) {
    S t{};
    for (int j = 0; j < K; j++) t[(j + norm_k(f)) % K] = s[j];
    return t;
}
F composition(F f, F g) { return (norm_k(f) + norm_k(g)) % K; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy47

// 48  文字を一括置換 → 隣接する 01 の個数   op など 5 関数の時間上界 O(K²)
// 有向の隣接ペア (i,j) の個数を表で持ち、置換後に (f[i],f[j]) へ集める。両端の文字も移す。
// F{1,1,2} は 0 だけを 1 に置換する。複数の文字が合流するので += を使う。K が大きいとメモリに注意。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{2, 0, 1});   取得  auto s=seg.prod(l,r); auto ans=s.c[0][1];
namespace lazy48 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 3;
using F = array<int, K>;
F id() {
    F f{};
    iota(f.begin(), f.end(), 0);
    return f;
}
F composition(F f, F g) {
    for (int& x : g) x = f[x];
    return g;
}
struct S { int n, l, r, c[K][K]; };
S leaf(int x) { return {1, x, x, {}}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    a.c[a.r][b.l]++;
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++) a.c[i][j] += b.c[i][j];
    a.r = b.r;
    a.n += b.n;
    return a;
}
S mapping(F f, S s) {
    if (!s.n) return s;
    S t{s.n, f[s.l], f[s.r], {}};
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++) t.c[f[i]][f[j]] += s.c[i][j];
    return t;
}
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy48

// 49  代入 → 最大部分区間和   op など 5 関数の時間上界 O(1)
// 総和・最大接頭和・最大接尾和・最大部分区間和の 4 値を持つ。境界をまたぐ候補は左の接尾和＋右の接頭和。
// 空区間を許すので全て負なら 0。区間が定数になると、全て選ぶか空にするかの 2 択になる。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{4});   取得  auto s=seg.prod(l,r); auto ans=s.v.best;
namespace lazy49 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct Part { I sum, pre, suf, best; };
Part flat(I t) {
    I v = max(0LL, t);
    return {t, v, v, v};
}
Part join(Part a, Part b) {
    return {a.sum + b.sum, max(a.pre, a.sum + b.pre),
            max(b.suf, b.sum + a.suf),
            max({a.best, b.best, a.suf + b.pre})};
}
using F = optional<I>;
struct S { Part v; I n; };
S leaf(I x) { return {flat(x), 1}; }
S e() { return {}; }
S op(S a, S b) { return {join(a.v, b.v), a.n + b.n}; }
S mapping(F f, S s) {
    if (f) s.v = flat(*f * s.n);
    return s;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy49

// 50  符号反転 → 最大部分区間和   op など 5 関数の時間上界 O(1)
// 元の列と全要素を符号反転した列について同じ集計を保持する。反転時には 2 組を交換する。
// 空区間を許す。最小部分区間和は −s.neg.best。最大絶対値は両方の best の最大値。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.pos.best;
namespace lazy50 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct Part { I sum, pre, suf, best; };
Part flat(I t) {
    I v = max(0LL, t);
    return {t, v, v, v};
}
Part join(Part a, Part b) {
    return {a.sum + b.sum, max(a.pre, a.sum + b.pre),
            max(b.suf, b.sum + a.suf),
            max({a.best, b.best, a.suf + b.pre})};
}
using F = bool;
struct S { Part pos, neg; };
S leaf(I x) { return {flat(x), flat(-x)}; }
S e() { return {}; }
S op(S a, S b) { return {join(a.pos, b.pos), join(a.neg, b.neg)}; }
S mapping(F f, S s) {
    if (f) swap(s.pos, s.neg);
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy50

// 51  代入 → 最大接頭和   op など 5 関数の時間上界 O(1)
// 先頭からの和が最大になる位置を左と右で場合分けする。右にあるときは左の総和を必ず通る。
// 負数が混ざっても接頭和の最大値は右端を伸ばすと非減少。正のしきい値に初めて達する位置を max_right で探せる。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{4});   取得  auto s=seg.prod(l,r); auto ans=s.pre;
namespace lazy51 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = optional<I>;
struct S { I sum, pre, n; };
S leaf(I x) { return {x, max(x, 0LL), 1}; }
S e() { return {}; }
S op(S a, S b) {
    return {a.sum + b.sum, max(a.pre, a.sum + b.pre), a.n + b.n};
}
S mapping(F f, S s) {
    if (f) {
        s.sum = *f * s.n;
        s.pre = max(0LL, s.sum);
    }
    return s;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy51

// 52  加算 → 単調非減少な最長連続区間   op など 5 関数の時間上界 O(1)
// 一様な加算は区間内の大小関係を保つ。左右の境界だけを比較し、つながれば末尾と先頭を連結する。
// 狭義増加なら a.r < b.l に変更する。左右のどちらかが空の場合は境界値を参照しない。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.best;
namespace lazy52 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { int n, pre, suf, best; I l, r; };
S leaf(I x) { return {1, 1, 1, 1, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    S s{a.n + b.n, a.pre, b.suf, max(a.best, b.best), a.l, b.r};
    if (a.r <= b.l) {
        if (a.pre == a.n) s.pre += b.pre;
        if (b.suf == b.n) s.suf += a.suf;
        s.best = max(s.best, a.suf + b.pre);
    }
    return s;
}
using F = I;
S mapping(F f, S s) {
    if (s.n) {
        s.l += f;
        s.r += f;
    }
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy52

// 53  符号付きアフィン → 上昇・下降する隣接ペア数   op など 5 関数の時間上界 O(1)
// 正の傾きでは大小関係が保存され、負なら上昇・下降を交換する。傾き 0 なら全て等しい。
// 上昇は x[i] < x[i+1]。非空区間で等しいペア数は s.n−1−s.up−s.dn。係数と値の積の桁数に注意。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{-1, 2});   取得  auto s=seg.prod(l,r); auto ans=s.up;
namespace lazy53 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { int n, up, dn; I l, r; };
struct F { I a, b; };
S leaf(I x) { return {1, 0, 0, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    return {a.n + b.n, a.up + b.up + (a.r < b.l), a.dn + b.dn + (a.r > b.l),
            a.l, b.r};
}
S mapping(F f, S s) {
    if (!s.n) return s;
    if (f.a < 0) swap(s.up, s.dn);
    if (!f.a) s.up = s.dn = 0;
    s.l = f.a * s.l + f.b;
    s.r = f.a * s.r + f.b;
    return s;
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy53

// 54  加算 → 公差 1 の最長連続区間   op など 5 関数の時間上界 O(1)
// 差が 1 の隣接ペアをつないだ長さを持つ。区間の内側の差は一様な加算で変わらない。
// 固定公差 d なら条件を b.l−a.r == d に差し替える。差の計算はオーバーフローに注意。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.best;
namespace lazy54 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { int n, pre, suf, best; I l, r; };
S leaf(I x) { return {1, 1, 1, 1, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    S s{a.n + b.n, a.pre, b.suf, max(a.best, b.best), a.l, b.r};
    if (b.l - a.r == 1) {
        if (a.pre == a.n) s.pre += b.pre;
        if (b.suf == b.n) s.suf += a.suf;
        s.best = max(s.best, a.suf + b.pre);
    }
    return s;
}
using F = I;
S mapping(F f, S s) {
    if (s.n) {
        s.l += f;
        s.r += f;
    }
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy54

// 55  加算 → 隣接差の絶対値の総和   op など 5 関数の時間上界 O(1)
// 区間内は平行移動で変化しない。連結時に右の先頭と左の末尾の間の移動距離を 1 回だけ足す。
// 全体の答えだけなら差分配列も使える。任意の部分区間を頻繁に読む場合はこの形が便利。
// 葉  leaf(x[i])    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.tv;
namespace lazy55 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I n, tv, l, r; };
S leaf(I x) { return {1, 0, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    return {a.n + b.n, a.tv + b.tv + abs(b.l - a.r), a.l, b.r};
}
using F = I;
S mapping(F f, S s) {
    if (s.n) {
        s.l += f;
        s.r += f;
    }
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy55

// 56  代入 → 全要素が等しい部分区間数   op など 5 関数の時間上界 O(1)
// 左右の境界が一致すれば、左の連続する末尾と右の連続する先頭から 1 点ずつ選ぶ全組が寄与する。
// 長さ 1 以上の区間を数える。長さ n の定数列には n(n+1)/2 個の部分区間がある。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{4});   取得  auto s=seg.prod(l,r); auto ans=s.cnt;
namespace lazy56 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I n, pre, suf, cnt, l, r; };
using F = optional<I>;
S leaf(I x) { return {1, 1, 1, 1, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    S s{a.n + b.n, a.pre, b.suf, a.cnt + b.cnt, a.l, b.r};
    if (a.r == b.l) {
        s.cnt += a.suf * b.pre;
        if (a.pre == a.n) s.pre += b.pre;
        if (b.suf == b.n) s.suf += a.suf;
    }
    return s;
}
S mapping(F f, S s) {
    I n = s.n;
    if (f && n) return {n, n, n, n * (n + 1) / 2, *f, *f};
    return s;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy56

// 57  十進数字を代入 → 桁列が表す整数値   op など 5 関数の時間上界 O(1)
// p に 10 の区間長乗、w に 11…1 を持つ。連結は左の値を右の桁数だけずらして足す。
// 値は mod 998244353。先頭の 0 も桁数に含める。0 の代入と更新なしを optional で区別する。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{8});   取得  auto s=seg.prod(l,r); auto ans=s.val;
namespace lazy57 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = optional<I>;
struct S { Z val, p, w; };
S leaf(I x) { return {x, 10, 1}; }
S e() { return {0, 1, 0}; }
S op(S a, S b) { return {a.val * b.p + b.val, a.p * b.p, a.w * b.p + b.w}; }
S mapping(F f, S s) {
    if (f) s.val = s.w * (*f);
    return s;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy57

// 58  0/1 反転 → 二進列が表す整数値   op など 5 関数の時間上界 O(1)
// 長さ n の全ビットが 1 なら値は 2^n−1。そこから元の値を引くと全桁を反転した値が得られる。
// 最上位ビットが左端。mod 998244353 で演算する。e の p は 2 の 0 乗なので 1。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.val;
namespace lazy58 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = bool;
struct S { Z val, p; };
S leaf(I x) { return {x, 2}; }
S e() { return {0, 1}; }
S op(S a, S b) { return {a.val * b.p + b.val, a.p * b.p}; }
S mapping(F f, S s) {
    if (f) s.val = s.p - 1 - s.val;
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy58

// 59  文字を代入 → ローリングハッシュ   op など 5 関数の時間上界 O(1)
// 左が高次の多項式ハッシュを使う。p は基数の区間長乗、w は全係数を 1 にした多項式の値。
// 文字列比較では長さも比較する。単一の固定基数・法には衝突がある。必要に応じて基数の乱択や二重化を行う。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{8});   取得  auto s=seg.prod(l,r); auto ans=s.val;
namespace lazy59 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int Base = 911382323;
using F = optional<I>;
struct S { Z val, p, w; };
S leaf(I x) { return {x, Base, 1}; }
S e() { return {0, 1, 0}; }
S op(S a, S b) { return {a.val * b.p + b.val, a.p * b.p, a.w * b.p + b.w}; }
S mapping(F f, S s) {
    if (f) s.val = s.w * (*f);
    return s;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy59

// 60  文字コードをアフィン変換 → 回文判定用の双方向ハッシュ   op など 5 関数の時間上界 O(1)
// 順方向と逆方向を同時に集計する。文字コードを ax+b に変えるとハッシュは a 倍して b×w を足した値になる。
// 文字コードは法 998244353 上で扱う。両方向の一致には衝突の可能性がある。確定判定が必要なら実列も確認する。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{2, 3});   取得  auto s=seg.prod(l,r); auto ans=s.fw==s.bw;
namespace lazy60 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int Base = 911382323;
struct S { Z fw, bw, p, w; };
struct F { Z a, b; };
S leaf(Z x) { return {x, x, Base, 1}; }
S e() { return {0, 0, 1, 0}; }
S op(S a, S b) {
    return {a.fw * b.p + b.fw, b.bw * a.p + a.bw, a.p * b.p,
            a.w * b.p + b.w};
}
S mapping(F f, S s) {
    s.fw = f.a * s.fw + f.b * s.w;
    s.bw = f.a * s.bw + f.b * s.w;
    return s;
}
F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy60

// 61  十進数字を一括置換 → 桁列が表す整数値   op など 5 関数の時間上界 O(K)
// 数字 j が現れる位置の桁の重みを w[j] に足し込む。各重みを置換先に移せば数値を再構成できる。
// 例は 1 と 2 の交換。数字 a だけを b に変えるには id() の a 番目を b にする。値は mod 998244353。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{0, 2, 1, 3, 4, 5, 6, 7, 8, 9});   取得  auto s=seg.prod(l,r); auto ans=value(s);
namespace lazy61 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 10;
using F = array<int, K>;
F id() {
    F f{};
    iota(f.begin(), f.end(), 0);
    return f;
}
F composition(F f, F g) {
    for (int& x : g) x = f[x];
    return g;
}
struct S { Z p, w[K]; };
S e() { return {1, {}}; }
S leaf(int x) {
    S s{10, {}};
    s.w[x] = 1;
    return s;
}
S op(S a, S b) {
    for (int j = 0; j < K; j++) a.w[j] = a.w[j] * b.p + b.w[j];
    a.p *= b.p;
    return a;
}
S mapping(F f, S s) {
    S t{s.p, {}};
    for (int j = 0; j < K; j++) t.w[f[j]] += s.w[j];
    return t;
}
Z value(S s) {
    Z a = 0;
    for (int j = 0; j < K; j++) a += j * s.w[j];
    return a;
}
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy61

// 62  一次関数を代入 → 左から順に関数合成   op など 5 関数の時間上界 O(log n)
// 位置 i に関数 x[i]×t+y[i] を置く。左の関数を先に使うので、連結は右の関数を左の出力に適用する。
// 区間全体を同じ関数にするときは区間長回の合成を二分累乗で作る。取得例は初期入力 3。
// 葉  leaf(T{x[i], y[i]})    更新  seg.apply(l,r,F{T{2, 1}});   取得  auto s=seg.prod(l,r); auto ans=eval_at(s.t, 3);
namespace lazy62 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct T { Z a, b; };
T join(T u, T v) { return {v.a * u.a, v.a * u.b + v.b}; }
Z eval_at(T t, Z x) { return t.a * x + t.b; }
using F = optional<T>;
struct S { T t; int n; };
S leaf(T t) { return {t, 1}; }
S e() { return {{1, 0}, 0}; }
S op(S a, S b) { return {join(a.t, b.t), a.n + b.n}; }
S mapping(F f, S s) {
    if (!f) return s;
    S t = e(), p = leaf(*f);
    for (int n = s.n; n; n >>= 1) {
        if (n & 1) t = op(t, p);
        if (n > 1) p = op(p, p);
    }
    return t;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy62

// 63  一次関数を共役変換 → 左から順に関数合成   op など 5 関数の時間上界 O(1)
// 各関数 t を h ∘ t ∘ h⁻¹ で置き換える。隣り合う h⁻¹ と h が消え、区間全体の合成にも同じ変換が効く。
// h(u)=a×u+b の a は法の下で非零とする。join の引数順は適用順。更新の合成では g を先に渡す。
// 葉  leaf(x[i], y[i])    更新  seg.apply(l,r,F{2, 1});   取得  auto s=seg.prod(l,r); auto ans=eval_at(s, 3);
namespace lazy63 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct T { Z a, b; };
T join(T u, T v) { return {v.a * u.a, v.a * u.b + v.b}; }
Z eval_at(T t, Z x) { return t.a * x + t.b; }
using S = T;
using F = T;
S leaf(Z a, Z b) { return {a, b}; }
S e() { return {1, 0}; }
S op(S a, S b) { return join(a, b); }
S mapping(F h, S t) { return {t.a, h.a * t.b + h.b * (1 - t.a)}; }
F composition(F f, F g) { return join(g, f); }
F id() { return {1, 0}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy63

// 64  十進数字を代入 → 7 の倍数になる接頭辞数   op など 5 関数の時間上界 O(K log n)
// 開始余り j ごとに、全桁を読んだ後の余りと、途中で余り 0 になる回数を持つ。右の開始状態を左の出力で決める。
// 空の接頭辞は数えない。先頭の 0 は許す。K を変えると別の法でも使える。定数列の構築には二分累乗を使う。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{8});   取得  auto s=seg.prod(l,r); auto ans=s.c[0];
namespace lazy64 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 7;
using F = optional<int>;
struct S { int n, to[K], c[K]; };
S e() {
    S s{};
    iota(s.to, s.to + K, 0);
    return s;
}
S leaf(int x) {
    S s{};
    s.n = 1;
    for (int j = 0; j < K; j++) {
        s.to[j] = (10 * j + x) % K;
        s.c[j] = (s.to[j] == 0);
    }
    return s;
}
S op(S a, S b) {
    for (int j = 0; j < K; j++) {
        a.c[j] += b.c[a.to[j]];
        a.to[j] = b.to[a.to[j]];
    }
    a.n += b.n;
    return a;
}
S mapping(F f, S s) {
    if (!f) return s;
    S t = e(), p = leaf(*f);
    for (int n = s.n; n; n >>= 1) {
        if (n & 1) t = op(t, p);
        if (n > 1) p = op(p, p);
    }
    return t;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy64

// 65  被覆数を加減算 → 被覆の和集合の長さ   op など 5 関数の時間上界 O(1)
// 座標圧縮後の隣接区間を 1 葉とし、長さを y に入れる。最小被覆数 v が 0 のとき、その場所の総延長 w が未被覆長。
// 被覆数を非負に保つ。矩形の和集合面積は、各掃引位置での被覆長に次の位置までの距離を掛けて足す。
// 葉  leaf(x[i], y[i])    更新  seg.apply(l,r,1);   取得  auto s=seg.prod(l,r); auto ans=s.len-(s.v==0?s.w:0);
namespace lazy65 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I v, w, len; };
using F = I;
S leaf(I x, I width) { return {x, width, width}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.len) return b;
    if (!b.len) return a;
    I t = min(a.v, b.v);
    return {t, (a.v == t ? a.w : 0) + (b.v == t ? b.w : 0), a.len + b.len};
}
S mapping(F f, S s) {
    if (s.len) s.v += f;
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy65

// 66  被覆の偶奇を反転 → 奇数回覆われた長さ   op など 5 関数の時間上界 O(1)
// 区間長を重みとする 0/1 反転。奇数回覆われた部分と偶数回覆われた部分の長さが交換される。
// y[i] は座標の差で正の値。追加でも削除でも偶奇は反転する。複数の区間の対称差を扱える。
// 葉  leaf(x[i], y[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.on;
namespace lazy66 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = bool;
struct S { I on, len; };
S leaf(I x, I y) { return {(x & 1) * y, y}; }
S e() { return {}; }
S op(S a, S b) { return {a.on + b.on, a.len + b.len}; }
S mapping(F f, S s) {
    if (f) s.on = s.len - s.on;
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy66

// 67  被覆数を加減算 → 最大重複度とその総延長   op など 5 関数の時間上界 O(1)
// 最大被覆数 v の場所にだけ重みを残す。左右の最大値が同じなら、該当する長さを両方足す。
// 最大重複度は s.v。全域が未被覆なら v=0、w は全長になる。座標圧縮後も実際の幅を葉に渡す。
// 葉  leaf(x[i], y[i])    更新  seg.apply(l,r,1);   取得  auto s=seg.prod(l,r); auto ans=s.w;
namespace lazy67 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I v, w, len; };
using F = I;
S leaf(I x, I width) { return {x, width, width}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.len) return b;
    if (!b.len) return a;
    I t = max(a.v, b.v);
    return {t, (a.v == t ? a.w : 0) + (b.v == t ? b.w : 0), a.len + b.len};
}
S mapping(F f, S s) {
    if (s.len) s.v += f;
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy67

// 68  被覆数を加減算 → 被覆の連結成分数   op など 5 関数の時間上界 O(1)
// 区間最小値が連続する塊の個数 k と、両端が最小かを持つ。最小が 0 なら、その塊の隙間が被覆部分になる。
// 被覆数を非負に保つ。葉は隙間なく並べ、接する区間を連結とみなす。全域を覆えば 1、全て 0 なら 0。
// 葉  leaf(x[i])    更新  seg.apply(l,r,1);   取得  auto s=seg.prod(l,r); auto ans=count_runs(s);
namespace lazy68 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I mn; int k; bool left, right; };
using F = I;
S leaf(I x) { return {x, 1, true, true}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.k) return b;
    if (!b.k) return a;
    I m = min(a.mn, b.mn);
    bool x = a.mn == m, y = b.mn == m;
    int k = x * a.k + y * b.k - (x && y && a.right && b.left);
    return {m, k, x && a.left, y && b.right};
}
int count_runs(S s) {
    if (!s.k) return 0;
    return s.mn > 0 ? 1 : s.k + 1 - s.left - s.right;
}
S mapping(F f, S s) {
    if (s.k) s.mn += f;
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy68

// 69  色を代入 → 出現する色の種類数   op など 5 関数の時間上界 O(1)
// 各色を 1 ビットで表し、区間に登場する色の集合を OR で統合する。代入後は集合が 1 要素になる。
// 色は 0 から 63。マスクが 0 なのは空区間だけ。GNU C++17 の popcount を使用。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{3});   取得  auto s=seg.prod(l,r); auto ans=__builtin_popcountll(s);
namespace lazy69 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using S = U;
using F = optional<int>;
S leaf(int x) { return U(1) << x; }
S e() { return 0; }
S op(S a, S b) { return a | b; }
S mapping(F f, S s) { return f && s ? leaf(*f) : s; }
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy69

// 70  0/1 反転 → 被覆部分の境界点数   op など 5 関数の時間上界 O(1)
// 内部の変化点数 ch は一斉反転で変わらない。区間の外側を 0 とみなし、両端の 1 も境界として加える。
// 被覆の連結成分数は境界点数の半分。長さの異なる隣接区間でも使える。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.ch+s.l+s.r;
namespace lazy70 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { int n, ch, l, r; };
using F = bool;
S leaf(int x) { return {1, 0, x, x}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    return {a.n + b.n, a.ch + b.ch + (a.r != b.l), a.l, b.r};
}
S mapping(F f, S s) {
    if (f && s.n) {
        s.l ^= 1;
        s.r ^= 1;
    }
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy70

// 71  加算 → 距離を含む最小ペア費用   op など 5 関数の時間上界 O(1)
// i < j に対する x[i]+x[j]+(j−i) の最小値。境界をまたぐときは左の x[i]−i と右の x[j]+j を別々に最小化できる。
// 2 点を両方更新すると費用は 2f 増える。長さ 2 未満では答えを B とする。全ての有限値の絶対値を B 未満に保つ。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,3);   取得  auto s=seg.prod(l,r); auto ans=s.best;
namespace lazy71 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr I B = 1LL << 60;
struct S { I minus_i, plus_i, best; int n; };
using F = I;
S leaf(I x, int i) { return {x - i, x + i, B, 1}; }
S e() { return {B, B, B, 0}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    return {min(a.minus_i, b.minus_i), min(a.plus_i, b.plus_i),
            min({a.best, b.best, a.minus_i + b.plus_i}), a.n + b.n};
}
S mapping(F f, S s) {
    if (s.n) {
        s.minus_i += f;
        s.plus_i += f;
    }
    if (s.n >= 2) s.best += 2 * f;
    return s;
}
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy71

// 72  点を平行移動 → マンハッタン距離の最大値   op など 5 関数の時間上界 O(1)
// 各点を u=x+y, v=x−y に変換する。2 点のマンハッタン距離は u と v の差の絶対値の大きい方。
// 更新は添字区間に含まれる点の平行移動。各軸の最小と最大を同時にずらす。座標の和・差が I に収まること。
// 葉  leaf(x[i], y[i])    更新  seg.apply(l,r,F{3, -1});   取得  auto s=seg.prod(l,r); auto ans=max(s.b-s.a, s.d-s.c);
namespace lazy72 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { I a, b, c, d; int n; };
struct F { I x, y; };
S leaf(I x, I y) { return {x + y, x + y, x - y, x - y, 1}; }
S e() { return {}; }
S op(S a, S b) {
    if (!a.n) return b;
    if (!b.n) return a;
    return {min(a.a, b.a), max(a.b, b.b), min(a.c, b.c), max(a.d, b.d),
            a.n + b.n};
}
S mapping(F f, S s) {
    if (s.n) {
        s.a += f.x + f.y;
        s.b += f.x + f.y;
        s.c += f.x - f.y;
        s.d += f.x - f.y;
    }
    return s;
}
F composition(F f, F g) { return {f.x + g.x, f.y + g.y}; }
F id() { return {}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy72

// 73  括弧を各位置で反転 → 正しい括弧列の判定   op など 5 関数の時間上界 O(1)
// 開き括弧は 1、閉じ括弧は 0 と入力し、寄与を +1 と −1 に変換する。反転すると接頭和の最小・最大は符号を変えて入れ替わる。
// 空の接頭辞を含める。合計が 0 で、途中までの和が常に非負なら正しい。長さが奇数のこの例では必ず偽になる。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.sum==0 && s.mn>=0;
namespace lazy73 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { int n, sum, mn, mx; };
S leaf(int x) {
    int t = x ? 1 : -1;
    return {1, t, min(0, t), max(0, t)};
}
S e() { return {}; }
S op(S a, S b) {
    return {a.n + b.n, a.sum + b.sum, min(a.mn, a.sum + b.mn),
            max(a.mx, a.sum + b.mx)};
}
using F = bool;
S mapping(F f, S s) {
    if (f) s = {s.n, -s.sum, -s.mx, -s.mn};
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy73

// 74  括弧の代入・反転 → 正しい括弧部分列の最大長   op など 5 関数の時間上界 O(1)
// 開き括弧 1、閉じ括弧 0。左から貪欲に対応付けると、余った閉じ括弧は −mn 個、余った開き括弧は sum−mn 個になる。
// 対応のつかない括弧を取り除く。途中の文字を飛ばせる。F{1,1} は開き括弧、F{0,0} は閉じ括弧への代入。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{1, 0});   取得  auto s=seg.prod(l,r); auto ans=s.n-s.sum+2*s.mn;
namespace lazy74 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct F { int z, o; };
int act(F f, int x) { return x ? f.o : f.z; }
F composition(F f, F g) { return {act(f, g.z), act(f, g.o)}; }
F id() { return {0, 1}; }
struct S { int n, sum, mn, mx; };
S leaf(int x) {
    int t = x ? 1 : -1;
    return {1, t, min(0, t), max(0, t)};
}
S e() { return {}; }
S op(S a, S b) {
    return {a.n + b.n, a.sum + b.sum, min(a.mn, a.sum + b.mn),
            max(a.mx, a.sum + b.mx)};
}
S mapping(F f, S s) {
    if (f.z == f.o) {
        int t = f.z ? s.n : -s.n;
        return {s.n, t, min(t, 0), max(t, 0)};
    }
    if (f.z) s = {s.n, -s.sum, -s.mx, -s.mn};
    return s;
}
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy74

// 75  0/1 反転 → XOR が 1 の部分区間数   op など 5 関数の時間上界 O(1)
// 空を除く接頭辞を長さの偶奇と XOR 値で分類する。反転で XOR が変わるのは長さが奇数の接頭辞だけ。
// 答えは値が異なる接頭 XOR の組数。数えるときに空の接頭辞を 0 側へ 1 個加える。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=ones(s)*(s.n+1-ones(s));
namespace lazy75 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = bool;
struct S { I n, x, c[2][2]; };
S e() { return {}; }
S leaf(I x) {
    S s{1, x, {}};
    s.c[1][x] = 1;
    return s;
}
S op(S a, S b) {
    for (int p = 0; p < 2; p++)
        for (int j = 0; j < 2; j++)
            a.c[p ^ (a.n & 1)][j ^ a.x] += b.c[p][j];
    a.n += b.n;
    a.x ^= b.x;
    return a;
}
I ones(S s) { return s.c[0][1] + s.c[1][1]; }
S mapping(F f, S s) {
    if (f) {
        s.x ^= (s.n & 1);
        swap(s.c[1][0], s.c[1][1]);
    }
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy75

// 76  各要素に XOR → 全ペアの XOR の和   op など 5 関数の時間上界 O(K)
// 各ビットで 0 と 1 の組数は c×(n−c)。そのビットの重みを掛けて足すと i < j の XOR の総和になる。
// 値と更新マスクは 0 以上 2^K 未満。要素数が多いと n²×2^K が大きくなるので、必要なら積の前に型を拡張する。
// 葉  leaf(x[i])    更新  seg.apply(l,r,11);   取得  auto s=seg.prod(l,r); auto ans=value(s);
namespace lazy76 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr int K = 6;
struct S { I n, c[K]; };
S leaf(U x) {
    S s{1, {}};
    for (int j = 0; j < K; j++) s.c[j] = (x >> j) & 1;
    return s;
}
S e() { return {}; }
S op(S a, S b) {
    a.n += b.n;
    for (int j = 0; j < K; j++) a.c[j] += b.c[j];
    return a;
}
using F = U;
S mapping(F f, S s) {
    for (int j = 0; j < K; j++)
        if ((f >> j) & 1) s.c[j] = s.n - s.c[j];
    return s;
}
F composition(F f, F g) { return f ^ g; }
F id() { return 0; }
I value(S s) {
    I a = 0;
    for (int j = 0; j < K; j++) a += s.c[j] * (s.n - s.c[j]) * (1LL << j);
    return a;
}
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy76

// 77  0/1 反転 → 101 となる部分列数   op など 5 関数の時間上界 O(1)
// 長さ 1,2,3 の交互部分列を開始ビット別に持つ。3 文字を左右に分割する方法は、左 1 文字か左 2 文字。
// i < j < k の組を数える。s.t[0] は 010 の個数。二項係数 nC3 が long long に収まる範囲で使う。
// 葉  leaf(x[i])    更新  seg.apply(l,r,true);   取得  auto s=seg.prod(l,r); auto ans=s.t[1];
namespace lazy77 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
using F = bool;
struct S { I c[2], p[2], t[2]; };
S e() { return {}; }
S leaf(I x) {
    S s{};
    s.c[x] = 1;
    return s;
}
S op(S a, S b) {
    S s{};
    for (int j = 0; j < 2; j++) {
        s.c[j] = a.c[j] + b.c[j];
        s.p[j] = a.p[j] + b.p[j] + a.c[j] * b.c[1 - j];
        s.t[j] = a.t[j] + b.t[j] + a.c[j] * b.p[1 - j] + a.p[j] * b.c[j];
    }
    return s;
}
S mapping(F f, S s) {
    if (f) {
        swap(s.c[0], s.c[1]);
        swap(s.p[0], s.p[1]);
        swap(s.t[0], s.t[1]);
    }
    return s;
}
F composition(F f, F g) { return f != g; }
F id() { return false; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy77

// 78  フィボナッチ列を加算 → 総和   op など 5 関数の時間上界 O(1)
// F₀=0、F₁=1。係数 p,q を使って pFᵢ+qFᵢ₊₁ を加える。各葉の基底値は添字だけで決まる。
// 葉の構築は O(log n)。l から 1,1,2,… を足す係数は (0,1) から (p,q)←(q−p,p) を l 回適用する。全 l 分を前計算できる。
// 葉  leaf(x[i], i)    更新  seg.apply(l,r,F{0, 1});   取得  auto s=seg.prod(l,r); auto ans=s.sum;
namespace lazy78 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z sum, u, v; };
struct F { Z p, q; };
pair<Z, Z> fib(int i) {
    if (!i) return {0, 1};
    auto [a, b] = fib(i / 2);
    Z c = a * (2 * b - a), d = a * a + b * b;
    if (i % 2) return {d, c + d};
    return {c, d};
}
S leaf(Z x, int i) {
    auto [a, b] = fib(i);
    return {x, a, b};
}
S e() { return {}; }
S op(S a, S b) { return {a.sum + b.sum, a.u + b.u, a.v + b.v}; }
S mapping(F f, S s) {
    s.sum += f.p * s.u + f.q * s.v;
    return s;
}
F composition(F f, F g) { return {g.p + f.p, g.q + f.q}; }
F id() { return {}; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy78

// 79  各 x に d を加算 → フィボナッチ数 F(x) の総和   op など 5 関数の時間上界 O(1)
// 各要素が指す項 F(x) と次項 F(x+1) を持つ。x を d 増やす操作は、両者への同じ 2 行 2 列の行列の作用になる。
// F(0)=0、F(1)=1。x と加算量 d は非負。shift(d) を作る時間 O(log(d+1)) が別途必要。全て法 998244353 で計算。
// 葉  leaf(x[i])    更新  seg.apply(l,r,shift(3));   取得  auto s=seg.prod(l,r); auto ans=s.a;
namespace lazy79 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
struct S { Z a, b; };
struct F { Z a, b, c, d; };
S e() { return {}; }
S op(S a, S b) { return {a.a + b.a, a.b + b.b}; }
S mapping(F f, S s) {
    return {f.a * s.a + f.b * s.b, f.c * s.a + f.d * s.b};
}
F composition(F f, F g) {
    return {f.a * g.a + f.b * g.c, f.a * g.b + f.b * g.d,
            f.c * g.a + f.d * g.c, f.c * g.b + f.d * g.d};
}
F id() { return {1, 0, 0, 1}; }
F shift(I d) {
    F a = id(), b{0, 1, 1, 1};
    for (; d; d >>= 1) {
        if (d & 1) a = composition(b, a);
        b = composition(b, b);
    }
    return a;
}
S leaf(I x) { return mapping(shift(x), {0, 1}); }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy79

// 80  代入 → 隣り合わない選択の最大和   op など 5 関数の時間上界 O(log n)
// 直前を選んだかを 0/1 の状態にする。行を開始状態、列を終了状態とし、遷移の最大得点を max-plus 積でつなぐ。
// 区間外の直前は未選択とする。何も選ばなくてもよい。到達不能の N を足さず、有限の得点は N より大きく保つ。
// 葉  leaf(x[i])    更新  seg.apply(l,r,F{4});   取得  auto s=seg.prod(l,r); auto ans=max(s.v[0][0], s.v[0][1]);
namespace lazy80 {
using namespace std;
using I = long long;
using U = uint64_t;
using Z = atcoder::modint998244353;
constexpr I N = -(1LL << 60);
struct S { int n; I v[2][2]; };
using F = optional<I>;
S leaf(I x) { return {1, {{0, x}, {0, N}}}; }
S e() { return {0, {{0, N}, {N, 0}}}; }
S op(S a, S b) {
    S t{a.n + b.n, {{N, N}, {N, N}}};
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            for (int k = 0; k < 2; k++) {
                I p = a.v[i][k], q = b.v[k][j];
                if (p != N && q != N) t.v[i][j] = max(t.v[i][j], p + q);
            }
    return t;
}
S mapping(F f, S s) {
    if (!f) return s;
    S t = e(), p = leaf(*f);
    for (int n = s.n; n; n >>= 1) {
        if (n & 1) t = op(t, p);
        if (n > 1) p = op(p, p);
    }
    return t;
}
F composition(F f, F g) { return f ? f : g; }
F id() { return nullopt; }
using Seg = atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>;
} // namespace lazy80
