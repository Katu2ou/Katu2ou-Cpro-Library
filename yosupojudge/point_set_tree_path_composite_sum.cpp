/*
  <Point Set Tree Path Composite Sum>
    頂点の値と辺のアフィン写像を更新し，任意の根へ集めた写像の値の総和を求める．
    辺も頂点として Top Tree に載せ，パスの写像と部分木の寄与をまとめて管理する．

    [利用方法]
    DynamicRerooting の set_info で値を更新し，query(r).s で根 r の答えを得る．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    定数法の演算に katu2ou の LazyMontgomeryModInt を使用する．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/tree/point_set_tree_path_composite_sum/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum

    [関数の引数と返り値]
      main() → int  更新後の指定根への経路の合成値の総和を出力する．正常終了時は 0．
      vertex(const Info& i) → Path  頂点 i 単独のパス情報．
      compress(const Path& p, const Path& c) → Path  親側 p と子側 c を縦につないだパス情報．
      rake(const Point& a, const Point& b) → Point  独立した枝 a,b を横にまとめた情報．
      add_edge(const Path& a) → Point  パス a を親から見た枝の情報に変換したもの．
      add_vertex(const Point& a, const Info& i) → Path  枝の集約値 a と頂点情報 i から作るパス情報．

    DynamicRerootingImpl::SplayTreeforDashedEdge::Node
      Node(const Point& _key)  引数を節点の初期データにし，子のない状態から始める．

    DynamicRerootingImpl::SplayTreeforDashedEdge
      SplayTreeforDashedEdge()  既定の初期状態を作る．
      rotr(NP t) → void  節点 t を右回転する．
      rotl(NP t) → void  節点 t を左回転する．
      update(NP t) → void  t の子から集約値を再計算する．
      get_right(NP t) → NP  t 以下の最も右の節点．
      alloc(const Point& v) → NP  指定された初期情報から作った新しい節点．
      splay(NP t) → void  t を補助木の根にする．
      insert(NP t, const Point& v) → NP  t に値 v を挿入した木の根．
      erase(NP t) → NP  t を除いた木の根．

    DynamicRerootingImpl::TopTree::Node
      is_root() → bool  補助木の根かどうか．
      Node(const Info _info)  引数を節点の初期データにし，子のない状態から始める．

    DynamicRerootingImpl::TopTree
      toggle(NP t) → void  t の向きを反転する．
      rotr(NP t) → void  節点 t を右回転する．
      rotl(NP t) → void  節点 t を左回転する．
      TopTree()  既定の初期状態を作る．
      push(NP t) → void  t の反転情報を子に伝える．
      push_rev(NP t) → void  t の反転情報を子に伝える．
      update(NP t) → void  t の子から集約値を再計算する．
      splay(NP t) → void  t を補助木の根にする．
      expose(NP t) → NP  根から指定節点までを優先パスにし，最後に処理した節点を返す．
      link(NP child, NP parent) → void  第 1 引数の木を第 2 引数の節点の下につなぐ．
      cut(NP child) → void  指定した辺を切る．1 引数ならその節点と親を切り離す．
      evert(NP t) → void  指定節点を木の根にする．
      alloc(const Info& info) → NP  指定された初期情報から作った新しい節点．
      is_connected(NP u, NP v) → bool  2 頂点が同じ木に属するか．
      lca(NP u, NP v) → NP  2 頂点の最近共通祖先．
      set_key(NP t, const Info& v) → void  t の情報を v に更新する．
      query(NP u) → Path  u を根とした木全体の DP 結果．
      query_subtree(NP root, NP u) → Path  root を根としたときの u 以下の部分木の DP 結果．

    DynamicRerootingImpl::DynamicRerooting
      DynamicRerooting(int _n, const vector<Info>& info)  _n 個の頂点と初期情報 info で動的な木を初期化する．
      add_edge(int u, int v) → void  別の木の u,v を結ぶ．
      del_edge(int u, int v) → void  辺 (u,v) を削除する．
      get_info(int u) → Info  頂点 u の現在の情報．
      set_info(int u, const Info& info) → void  頂点 u の情報を info に更新する．
      query(int u) → Path  u を根とした木全体の DP 結果．
      query_subtree(int root, int u) → Path  root を根としたときの u 以下の部分木の DP 結果．

    fastio::Pre
      Pre()  既定の初期状態を作る．

    fastio
      load() → void  入力バッファを補充する．
      flush() → void  出力バッファを標準出力に書き出す．
      skip_space() → void  次の空白以外の文字まで進める．
      single_read(char& c) → void  1 要素を読み参照先に格納する．
      single_read(string& S) → void  1 要素を読み参照先に格納する．
      single_read(T& x) → void  1 要素を読み参照先に格納する．
      rd() → void  引数の変数に順番に入力する．引数なしで再帰を終える．
      rd(Head& head, Tail &...tail) → void  引数の変数に順番に入力する．引数なしで再帰を終える．
      single_write(const char& c) → void  1 要素を出力バッファに書く．
      single_write(const bool& b) → void  1 要素を出力バッファに書く．
      single_write(const string& S) → void  1 要素を出力バッファに書く．
      single_write(const char* p) → void  1 要素を出力バッファに書く．
      single_write(const T& _x) → void  1 要素を出力バッファに書く．
      wt() → void  各引数を順に出力する．引数なしで再帰を終える．
      wt(const Head& head, const Tail &...tail) → void  各引数を順に出力する．引数なしで再帰を終える．
      wtn(const Args &...x) → void  引数を順に出力し最後に改行する．

    fastio::Dummy
      Dummy()  既定の初期状態を作る．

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

/**
 * date   : 2024-04-29 15:27:21
 * author : Nyaan
 */

#define NDEBUG

#include <algorithm>

#include <array>

#include <bitset>

#include <cassert>

#include <cctype>

#include <cfenv>

#include <cfloat>

#include <chrono>

#include <cinttypes>

#include <climits>

#include <cmath>

#include <complex>

#include <cstdarg>

#include <cstddef>

#include <cstdint>

#include <cstdio>

#include <cstdlib>

#include <cstring>

#include <deque>

#include <fstream>

#include <functional>

#include <initializer_list>

#include <iomanip>

#include <ios>

#include <iostream>

#include <istream>

#include <iterator>

#include <limits>

#include <list>

#include <map>

#include <memory>

#include <new>

#include <numeric>

#include <ostream>

#include <queue>

#include <random>

#include <set>

#include <sstream>

#include <stack>

#include <streambuf>

#include <string>

#include <tuple>

#include <type_traits>

#include <typeinfo>

#include <unordered_map>

#include <unordered_set>

#include <utility>

#include <vector>

using namespace std;

using namespace std;

using namespace std;

namespace internal {
template <typename T>
using is_broadly_integral = typename conditional_t<is_integral_v<T> || is_same_v<T, __int128_t> ||
                                                       is_same_v<T, __uint128_t>,
                                                   true_type, false_type>::type;

template <typename T>
using is_broadly_signed =
    typename conditional_t<is_signed_v<T> || is_same_v<T, __int128_t>, true_type, false_type>::type;

template <typename T>
using is_broadly_unsigned = typename conditional_t<is_unsigned_v<T> || is_same_v<T, __uint128_t>,
                                                   true_type, false_type>::type;

#define ENABLE_VALUE(x)   \
    template <typename T> \
    constexpr bool x##_v = x<T>::value;

ENABLE_VALUE(is_broadly_integral);
ENABLE_VALUE(is_broadly_signed);
ENABLE_VALUE(is_broadly_unsigned);
#undef ENABLE_VALUE

#define ENABLE_HAS_TYPE(var)                                     \
    template <class, class = void>                               \
    struct has_##var : false_type {};                            \
    template <class T>                                           \
    struct has_##var<T, void_t<typename T::var>> : true_type {}; \
    template <class T>                                           \
    constexpr auto has_##var##_v = has_##var<T>::value;

#define ENABLE_HAS_VAR(var)                                       \
    template <class, class = void>                                \
    struct has_##var : false_type {};                             \
    template <class T>                                            \
    struct has_##var<T, void_t<decltype(T::var)>> : true_type {}; \
    template <class T>                                            \
    constexpr auto has_##var##_v = has_##var<T>::value;

}  // namespace internal

namespace fastio {
static constexpr int SZ = 1 << 17;
static constexpr int offset = 64;
char inbuf[SZ], outbuf[SZ];
int in_left = 0, in_right = 0, out_right = 0;

struct Pre {
    char num[40000];
    constexpr Pre() : num() {
        for (int i = 0; i < 10000; i++) {
            int n = i;
            for (int j = 3; j >= 0; j--) {
                num[i * 4 + j] = n % 10 + '0';
                n /= 10;
            }
        }
    }
} constexpr pre;

void load() {
    int len = in_right - in_left;
    memmove(inbuf, inbuf + in_left, len);
    in_right = len + fread(inbuf + len, 1, SZ - len, stdin);
    in_left = 0;
}
void flush() {
    fwrite(outbuf, 1, out_right, stdout);
    out_right = 0;
}
void skip_space() {
    if (in_left + offset > in_right) load();
    while (inbuf[in_left] <= ' ') in_left++;
}

void single_read(char &c) {
    if (in_left + offset > in_right) load();
    skip_space();
    c = inbuf[in_left++];
}
void single_read(string &S) {
    skip_space();
    while (true) {
        if (in_left == in_right) load();
        int i = in_left;
        for (; i != in_right; i++) {
            if (inbuf[i] <= ' ') break;
        }
        copy(inbuf + in_left, inbuf + i, back_inserter(S));
        in_left = i;
        if (i != in_right) break;
    }
}
template <typename T, enable_if_t<internal::is_broadly_integral_v<T>> * = nullptr>
void single_read(T &x) {
    if (in_left + offset > in_right) load();
    skip_space();
    char c = inbuf[in_left++];
    [[maybe_unused]] bool minus = false;
    if constexpr (internal::is_broadly_signed_v<T>) {
        if (c == '-') minus = true, c = inbuf[in_left++];
    }
    x = 0;
    while (c >= '0') {
        x = x * 10 + (c & 15);
        c = inbuf[in_left++];
    }
    if constexpr (internal::is_broadly_signed_v<T>) {
        if (minus) x = -x;
    }
}
void rd() {}
template <typename Head, typename... Tail>
void rd(Head &head, Tail &...tail) {
    single_read(head);
    rd(tail...);
}

void single_write(const char &c) {
    if (out_right > SZ - offset) flush();
    outbuf[out_right++] = c;
}
void single_write(const bool &b) {
    if (out_right > SZ - offset) flush();
    outbuf[out_right++] = b ? '1' : '0';
}
void single_write(const string &S) {
    flush(), fwrite(S.data(), 1, S.size(), stdout);
}
void single_write(const char *p) {
    flush(), fwrite(p, 1, strlen(p), stdout);
}
template <typename T, enable_if_t<internal::is_broadly_integral_v<T>> * = nullptr>
void single_write(const T &_x) {
    if (out_right > SZ - offset) flush();
    if (_x == 0) {
        outbuf[out_right++] = '0';
        return;
    }
    T x = _x;
    if constexpr (internal::is_broadly_signed_v<T>) {
        if (x < 0) outbuf[out_right++] = '-', x = -x;
    }
    constexpr int buffer_size = sizeof(T) * 10 / 4;
    char buf[buffer_size];
    int i = buffer_size;
    while (x >= 10000) {
        i -= 4;
        memcpy(buf + i, pre.num + (x % 10000) * 4, 4);
        x /= 10000;
    }
    if (x < 100) {
        if (x < 10) {
            outbuf[out_right] = '0' + x;
            ++out_right;
        } else {
            uint32_t q = (uint32_t(x) * 205) >> 11;
            uint32_t r = uint32_t(x) - q * 10;
            outbuf[out_right] = '0' + q;
            outbuf[out_right + 1] = '0' + r;
            out_right += 2;
        }
    } else {
        if (x < 1000) {
            memcpy(outbuf + out_right, pre.num + (x << 2) + 1, 3);
            out_right += 3;
        } else {
            memcpy(outbuf + out_right, pre.num + (x << 2), 4);
            out_right += 4;
        }
    }
    memcpy(outbuf + out_right, buf + i, buffer_size - i);
    out_right += buffer_size - i;
}
void wt() {}
template <typename Head, typename... Tail>
void wt(const Head &head, const Tail &...tail) {
    single_write(head);
    wt(std::forward<const Tail>(tail)...);
}
template <typename... Args>
void wtn(const Args &...x) {
    wt(std::forward<const Args>(x)...);
    wt('\n');
}

struct Dummy {
    Dummy() { atexit(flush); }
} dummy;

}  // namespace fastio
using fastio::rd;
using fastio::skip_space;
using fastio::wt;
using fastio::wtn;

//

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

//

namespace DynamicRerootingImpl {
template <typename Point, Point (*rake)(const Point &, const Point &)>
struct SplayTreeforDashedEdge {
    struct Node {
        Node *l, *r, *p;
        Point key, sum;

        explicit Node(const Point &_key)
            : l(nullptr), r(nullptr), p(nullptr), key(_key), sum(_key) {}
    };

    SplayTreeforDashedEdge() {}

    using NP = Node *;

    void rotr(NP t) {
        NP x = t->p, y = x->p;
        if ((x->l = t->r)) t->r->p = x;
        t->r = x, x->p = t;
        update(x), update(t);
        if ((t->p = y)) {
            if (y->l == x) y->l = t;
            if (y->r == x) y->r = t;
        }
    }

    void rotl(NP t) {
        NP x = t->p, y = x->p;
        if ((x->r = t->l)) t->l->p = x;
        t->l = x, x->p = t;
        update(x), update(t);
        if ((t->p = y)) {
            if (y->l == x) y->l = t;
            if (y->r == x) y->r = t;
        }
    }

    void update(NP t) {
        t->sum = t->key;
        if (t->l) t->sum = rake(t->sum, t->l->sum);
        if (t->r) t->sum = rake(t->sum, t->r->sum);
    }

    NP get_right(NP t) {
        while (t->r) t = t->r;
        return t;
    }

    NP alloc(const Point &v) {
        auto t = new Node(v);
        update(t);
        return t;
    }

    void splay(NP t) {
        while (t->p) {
            NP q = t->p;
            if (!q->p) {
                if (q->l == t)
                    rotr(t);
                else
                    rotl(t);
            } else {
                NP r = q->p;
                if (r->l == q) {
                    if (q->l == t)
                        rotr(q), rotr(t);
                    else
                        rotl(t), rotr(t);
                } else {
                    if (q->r == t)
                        rotl(q), rotl(t);
                    else
                        rotr(t), rotl(t);
                }
            }
        }
    }

    NP insert(NP t, const Point &v) {
        if (not t) {
            t = alloc(v);
            return t;
        } else {
            NP cur = get_right(t), z = alloc(v);
            splay(cur);
            z->p = cur;
            cur->r = z;
            update(cur);
            splay(z);
            return z;
        }
    }

    NP erase(NP t) {
        splay(t);
        NP x = t->l, y = t->r;
        delete t;
        if (not x) {
            t = y;
            if (t) t->p = nullptr;
        } else if (not y) {
            t = x;
            t->p = nullptr;
        } else {
            x->p = nullptr;
            t = get_right(x);
            splay(t);
            t->r = y;
            y->p = t;
            update(t);
        }
        return t;
    }
};

template <typename Path, typename Point, typename Info, Path (*vertex)(const Info &),
          Path (*compress)(const Path &, const Path &), Point (*rake)(const Point &, const Point &),
          Point (*add_edge)(const Path &), Path (*add_vertex)(const Point &, const Info &)>
struct TopTree {
   private:
    struct Node {
        Node *l, *r, *p;
        Info info;
        Path key, sum, mus;
        typename SplayTreeforDashedEdge<Point, rake>::Node *light, *belong;
        bool rev;

        bool is_root() const { return not p or (p->l != this and p->r != this); }

        explicit Node(const Info _info)
            : l(nullptr),
              r(nullptr),
              p(nullptr),
              info(_info),
              light(nullptr),
              belong(nullptr),
              rev(false) {}
    };

   public:
    using NP = Node *;
    SplayTreeforDashedEdge<Point, rake> splay_tree;

   private:
    void toggle(NP t) {
        swap(t->l, t->r);
        swap(t->sum, t->mus);
        t->rev ^= true;
    }

    void rotr(NP t) {
        NP x = t->p, y = x->p;
        push(x), push(t);
        if ((x->l = t->r)) t->r->p = x;
        t->r = x, x->p = t;
        update(x), update(t);
        if ((t->p = y)) {
            if (y->l == x) y->l = t;
            if (y->r == x) y->r = t;
        }
    }

    void rotl(NP t) {
        NP x = t->p, y = x->p;
        push(x), push(t);
        if ((x->r = t->l)) t->l->p = x;
        t->l = x, x->p = t;
        update(x), update(t);
        if ((t->p = y)) {
            if (y->l == x) y->l = t;
            if (y->r == x) y->r = t;
        }
    }

   public:
    TopTree() : splay_tree{} {}

    void push(NP t) {
        if (t->rev) {
            if (t->l) toggle(t->l);
            if (t->r) toggle(t->r);
            t->rev = false;
        }
    }

    void push_rev(NP t) {
        if (t->rev) {
            if (t->l) toggle(t->l);
            if (t->r) toggle(t->r);
            t->rev = false;
        }
    }

    void update(NP t) {
        Path key = t->light ? add_vertex(t->light->sum, t->info) : vertex(t->info);
        Path sum = key, mus = key;
        if (t->l) sum = compress(t->l->sum, sum), mus = compress(mus, t->l->mus);
        if (t->r) sum = compress(sum, t->r->sum), mus = compress(t->r->mus, mus);
        t->key = key, t->sum = sum, t->mus = mus;
    }

    void splay(NP t) {
        push(t);
        {
            NP rot = t;
            while (not rot->is_root()) rot = rot->p;
            t->belong = rot->belong;
            if (t != rot) rot->belong = nullptr;
        }
        while (not t->is_root()) {
            NP q = t->p;
            if (q->is_root()) {
                push_rev(q), push_rev(t);
                if (q->l == t)
                    rotr(t);
                else
                    rotl(t);
            } else {
                NP r = q->p;
                push_rev(r), push_rev(q), push_rev(t);
                if (r->l == q) {
                    if (q->l == t)
                        rotr(q), rotr(t);
                    else
                        rotl(t), rotr(t);
                } else {
                    if (q->r == t)
                        rotl(q), rotl(t);
                    else
                        rotr(t), rotl(t);
                }
            }
        }
    }

    NP expose(NP t) {
        NP rp = nullptr;
        for (NP cur = t; cur; cur = cur->p) {
            splay(cur);
            if (cur->r) {
                cur->light = splay_tree.insert(cur->light, add_edge(cur->r->sum));
                cur->r->belong = cur->light;
            }
            cur->r = rp;
            if (cur->r) {
                splay_tree.splay(cur->r->belong);
                push(cur->r);
                cur->light = splay_tree.erase(cur->r->belong);
            }
            update(cur);
            rp = cur;
        }
        splay(t);
        return rp;
    }

    void link(NP child, NP parent) {
        expose(parent);
        expose(child);
        child->p = parent;
        parent->r = child;
        update(parent);
    }

    void cut(NP child) {
        expose(child);
        NP parent = child->l;
        child->l = nullptr;
        parent->p = nullptr;
        update(child);
    }

    void evert(NP t) {
        expose(t);
        toggle(t);
        push(t);
    }

    NP alloc(const Info &info) {
        NP t = new Node(info);
        update(t);
        return t;
    }

    bool is_connected(NP u, NP v) {
        expose(u), expose(v);
        return u == v or u->p;
    }

    NP lca(NP u, NP v) {
        if (not is_connected(u, v)) return nullptr;
        expose(u);
        return expose(v);
    }

    void set_key(NP t, const Info &v) {
        expose(t);
        t->info = v;
        update(t);
    }

    // u を根とする sum
    Path query(NP u) {
        evert(u);
        return u->sum;
    }

    // root を根, u を部分木の根とする sum
    Path query_subtree(NP root, NP u) {
        evert(root);
        expose(u);
        NP l = u->l;
        u->l = nullptr;
        update(u);
        auto ret = u->sum;
        u->l = l;
        update(u);
        return ret;
    }
};

template <typename Path, typename Point, typename Info, Path (*vertex)(const Info &),
          Path (*compress)(const Path &, const Path &), Point (*rake)(const Point &, const Point &),
          Point (*Add_edge)(const Path &), Path (*add_vertex)(const Point &, const Info &)>
struct DynamicRerooting {
    int n;
    TopTree<Path, Point, Info, vertex, compress, rake, Add_edge, add_vertex> tt;
    using NP = typename decltype(tt)::NP;
    vector<NP> vs;

    DynamicRerooting(int _n, const vector<Info> &info) : n(_n), vs(n) {
        for (int i = 0; i < n; i++) vs[i] = tt.alloc(info[i]);
    }
    // u-v 間に辺を追加
    void add_edge(int u, int v) {
        tt.evert(vs[u]);
        tt.link(vs[u], vs[v]);
    }
    // u-v 間の辺を削除
    void del_edge(int u, int v) {
        tt.evert(vs[u]);
        tt.cut(vs[v]);
    }
    // 頂点 u の情報を取得
    Info get_info(int u) { return vs[u]->info; }
    // 頂点 u の情報を設定
    void set_info(int u, const Info &info) { tt.set_key(vs[u], info); }
    // 頂点 u を根とするクエリ
    Path query(int u) { return tt.query(vs[u]); }
    // 頂点 root を根, 頂点 u を部分木の根とするクエリ
    Path query_subtree(int root, int u) { return tt.query_subtree(vs[root], vs[u]); }
};

}  // namespace DynamicRerootingImpl

using DynamicRerootingImpl::DynamicRerooting;
using DynamicRerootingImpl::TopTree;

/*
struct Path {

};
struct Point {

};
struct Info {

};
Path vertex(const Info &i) {

}
Path compress(const Path &p, const Path &c) {

}
Point rake(const Point &a, const Point &b) {

}
Point add_edge(const Path &a) {

}
Path add_vertex(const Point &a, const Info &i) {

}

using DR = DynamicRerooting<Path, Point, Info, vertex, compress, rake, add_edge,
                            add_vertex>;
*/

//
using mint = LazyMontgomeryModInt<998244353>;

struct Path {
    mint a, b, s, x;
};
struct Point {
    mint s, x;
};
struct Info {
    bool vertex;
    mint x, y;
};
Path vertex(const Info &i) {
    if (i.vertex) return {1, 0, i.x, 1};
    return {i.x, i.y, 0, 0};
}
Path compress(const Path &p, const Path &c) {
    return {p.a * c.a, p.a * c.b + p.b, p.s + p.a * c.s + p.b * c.x, p.x + c.x};
}
Point rake(const Point &a, const Point &b) {
    return {a.s + b.s, a.x + b.x};
}
Point add_edge(const Path &a) {
    return {a.s, a.x};
}
Path add_vertex(const Point &a, const Info &i) {
    if (i.vertex) return {1, 0, a.s + i.x, a.x + 1};
    return {i.x, i.y, a.s * i.x + a.x * i.y, a.x};
}

using DR = DynamicRerooting<Path, Point, Info, vertex, compress, rake, add_edge, add_vertex>;

int main() {
    int N, Q;
    rd(N, Q);
    vector<int> A(N);
    for (auto &x : A) rd(x);
    vector<int> U(N - 1), V(N - 1), B(N - 1), C(N - 1);
    for (int i = 0; i < N - 1; i++) rd(U[i], V[i], B[i], C[i]);

    vector<Info> info(2 * N - 1);
    for (int i = 0; i < N; i++) info[i] = {true, A[i], 0};
    for (int i = 0; i < N - 1; i++) info[N + i] = {false, B[i], C[i]};

    DR dr{2 * N - 1, info};
    for (int i = 0; i < N - 1; i++) {
        dr.add_edge(N + i, U[i]), dr.add_edge(N + i, V[i]);
    }

    while (Q--) {
        int cmd, i, x;
        rd(cmd, i, x);
        if (cmd == 0) {
            dr.set_info(i, {true, x, 0});
        } else {
            int y;
            rd(y);
            dr.set_info(N + i, {false, x, y});
        }
        int r;
        rd(r);
        wtn(dr.query(r).s.get());
    }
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
