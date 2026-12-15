/*
  <Persistent Range Affine Range Sum>
    永続遅延セグメント木．各版を根の番号で保持し，変更のない部分木を版の間で共有する．
    apply でアフィン変換，copy_range で別の版から区間を複製し，新しい根を返す．
    prod は区間和を返す．区間は [l,r) で，各操作 O(log N) 時間，初期構築 O(N)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/persistent_range_affine_range_sum
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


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
struct Affine {
    mint a = 1, b = 0;
    mint eval(mint x, int len) const { return a * x + b * len; }
    Affine compose(Affine g) const { return {a * g.a, a * g.b + b}; }
};
struct PersistentAffine {
    struct Node {
        int left, right;
        mint sum;
        Affine lazy;
    };
    deque<Node> pool;
    int n, initial;
    explicit PersistentAffine(const vector<mint> &a) : n(a.size()), initial(build(a, 0, n)) {}
    int save(Node x) {
        pool.push_back(x);
        return (int)pool.size() - 1;
    }
    int join(int u, int v) { return save({u, v, pool[u].sum + pool[v].sum, {}}); }
    int build(const vector<mint> &a, int l, int r) {
        if (r - l == 1) return save({-1, -1, a[l], {}});
        int m = (l + r) / 2;
        return join(build(a, l, m), build(a, m, r));
    }
    int act(int v, int len, Affine f) {
        if (f.a == mint(1) && f.b == mint(0)) return v;
        Node x = pool[v];
        x.sum = f.eval(x.sum, len);
        x.lazy = f.compose(x.lazy);
        return save(x);
    }
    // 範囲内は src，範囲外は dst を参照し，両経路に残る遅延作用を引き継ぐ．
    int splice(int dst, int src, int l, int r, int a, int b, Affine f, Affine g) {
        if (r <= a || b <= l) return act(dst, r - l, f);
        if (a <= l && r <= b) return act(src, r - l, g);
        const auto &x = pool[dst], &y = pool[src];
        f = f.compose(x.lazy);
        g = g.compose(y.lazy);
        int m = (l + r) / 2;
        return join(splice(x.left, y.left, l, m, a, b, f, g),
                    splice(x.right, y.right, m, r, a, b, f, g));
    }
    int apply(int root, int l, int r, Affine f) { return splice(root, root, 0, n, l, r, {}, f); }
    int copy_range(int dst, int src, int l, int r) { return splice(dst, src, 0, n, l, r, {}, {}); }
    mint prod(int root, int a, int b) const { return query(root, 0, n, a, b, {}); }
    mint query(int v, int l, int r, int a, int b, Affine f) const {
        if (b <= l || r <= a) return 0;
        const auto &x = pool[v];
        if (a <= l && r <= b) return f.eval(x.sum, r - l);
        f = f.compose(x.lazy);
        int m = (l + r) / 2;
        return query(x.left, l, m, a, b, f) + query(x.right, m, r, a, b, f);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<mint> a(n);
    for (auto &x : a) cin >> x;
    PersistentAffine tree(a);
    vector<int> root(q + 1);
    root[0] = tree.initial;
    for (int i = 1; i <= q; i++) {
        int t, k, l, r;
        cin >> t >> k;
        ++k;
        if (t == 0) {
            mint b, c;
            cin >> l >> r >> b >> c;
            root[i] = tree.apply(root[k], l, r, {b, c});
        } else if (t == 1) {
            int s;
            cin >> s >> l >> r;
            root[i] = tree.copy_range(root[k], root[s + 1], l, r);
        } else {
            cin >> l >> r;
            cout << tree.prod(root[k], l, r) << '\n';
        }
    }
}
