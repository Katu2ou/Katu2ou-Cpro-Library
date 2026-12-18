/*
  <Dynamic Sequence Range Affine Range Sum>
    暗黙 Treap による動的な列．既存の RBST の split と merge を基に，区間反転と遅延伝播を追加した．
    insert(i,x)，erase(i)，reverse(l,r)，apply(l,r,b,c)，prod(l,r) を備える．
    0 始まりの半開区間 [l,r) に作用し，apply は x を bx+c に変換する．prod は区間和を返す．
    各操作は期待 O(log N) 時間．初期長 N と操作数 Q に対し領域 O(N+Q)．

    [利用方法]
    末尾の main() に入出力と呼び出し方を示す．
    使用ライブラリ  data-structure/rbst.cpp, fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum

    [関数の引数と返り値]
      main() → int  列の挿入・削除・反転・一次変換を処理し，質問区間の和を出力する．正常終了時は 0．

    RBST::NODE
      NODE(VAL v, unsigned p)  初期値 v と優先度 p を持つ節点を作る．
      apply(VAL scale, VAL shift) → void  各値を scale 倍して shift を加え，和と遅延情報を更新する．
      reverse() → void  左右を入れ替えて反転フラグを切り替える．

    RBST
      RBST()  既定の初期状態を作る．
      RBST(const RBST&)  この操作は禁止．
      size(NODE* x) → int  部分木 x または列全体の要素数．
      size() → int  部分木 x または列全体の要素数．
      sum(NODE* x) → VAL  部分木 x または列全体の和．
      sum() → VAL  部分木 x または列全体の和．
      update(NODE* x) → NODE*  x のサイズと和を再計算して x を返す．
      push(NODE* x) → void  x の反転と一次変換を子に伝える．
      merge(NODE* left, NODE* right) → NODE*  left の後に right を連結した根．
      split(NODE* node, int k) → pair<NODE*, NODE*>  先頭 k 要素と残りに分けた 2 根．
      insert(int i, VAL v) → void  位置 i に v を挿入する．
      erase(int i) → void  位置 i の要素を削除する．
      reverse(int l, int r) → void  [l,r) の要素順を反転する．
      apply(int l, int r, VAL a, VAL b) → void  [l,r) の値 v を av+b に変更する．
      apply(NODE* x, int l, int r, VAL a, VAL b) → void  [l,r) の値 v を av+b に変更する．
      prod(int l, int r) → VAL  [l,r) の総和．
      prod(NODE* x, int l, int r) → VAL  [l,r) の総和．
      operator=(const RBST&) → RBST&  使用不可．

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
template <class VAL>
struct RBST {
    struct NODE {
        NODE *left = nullptr, *right = nullptr;
        VAL val, sum, a = 1, b = 0;
        int size = 1;
        unsigned priority;
        bool reversed = false;
        NODE(VAL v, unsigned p) : val(v), sum(v), priority(p) {}
        void apply(VAL scale, VAL shift) {
            val = scale * val + shift;
            sum = scale * sum + shift * size;
            a = scale * a;
            b = scale * b + shift;
        }
        void reverse() {
            swap(left, right);
            reversed ^= true;
        }
    };
    deque<NODE> pool;
    NODE* root = nullptr;
    mt19937 rng{unsigned(chrono::steady_clock::now().time_since_epoch().count())};
    RBST() = default;
    RBST(const RBST&) = delete;
    RBST& operator=(const RBST&) = delete;
    static int size(NODE* x) { return x ? x->size : 0; }
    int size() const { return size(root); }
    static VAL sum(NODE* x) { return x ? x->sum : VAL(0); }
    VAL sum() const { return sum(root); }
    static NODE* update(NODE* x) {
        x->size = 1 + size(x->left) + size(x->right);
        x->sum = x->val + sum(x->left) + sum(x->right);
        return x;
    }
    static void push(NODE* x) {
        if (x->reversed) {
            if (x->left) x->left->reverse();
            if (x->right) x->right->reverse();
            x->reversed = false;
        }
        if (x->a != VAL(1) || x->b != VAL(0)) {
            if (x->left) x->left->apply(x->a, x->b);
            if (x->right) x->right->apply(x->a, x->b);
            x->a = 1;
            x->b = 0;
        }
    }
    NODE* merge(NODE* left, NODE* right) {
        if (!left) return right;
        if (!right) return left;
        if (left->priority > right->priority) {
            push(left);
            left->right = merge(left->right, right);
            return update(left);
        }
        push(right);
        right->left = merge(left, right->left);
        return update(right);
    }
    pair<NODE*, NODE*> split(NODE* node, int k) {
        // [0,k), [k,n)
        if (!node) return {nullptr, nullptr};
        push(node);

        if (k <= size(node->left)) {
            auto sub = split(node->left, k);
            node->left = sub.second;
            return {sub.first, update(node)};
        } else {
            auto sub = split(node->right, k - size(node->left) - 1);
            node->right = sub.first;
            return {update(node), sub.second};
        }
    }

    void insert(int i, VAL v) {
        auto [a, b] = split(root, i);
        pool.emplace_back(v, rng());
        root = merge(merge(a, &pool.back()), b);
    }
    void erase(int i) {
        auto [a, b] = split(root, i);
        root = merge(a, split(b, 1).second);
    }
    void reverse(int l, int r) {
        if (l >= r) return;
        auto [a, bc] = split(root, l);
        auto [b, c] = split(bc, r - l);
        b->reverse();
        root = merge(merge(a, b), c);
    }
    // 区間の位置を変えない操作では split せず，両端への経路をたどる．
    void apply(int l, int r, VAL a, VAL b) { apply(root, l, r, a, b); }
    void apply(NODE* x, int l, int r, VAL a, VAL b) {
        if (!x || l >= r || l >= x->size || r <= 0) return;
        if (l <= 0 && x->size <= r) {
            x->apply(a, b);
            return;
        }
        push(x);
        int m = size(x->left);
        if (l < m) apply(x->left, l, r, a, b);
        if (l <= m && m < r) x->val = a * x->val + b;
        if (m + 1 < r) apply(x->right, l - m - 1, r - m - 1, a, b);
        update(x);
    }
    VAL prod(int l, int r) { return prod(root, l, r); }
    VAL prod(NODE* x, int l, int r) {
        if (!x || l >= r || l >= x->size || r <= 0) return 0;
        if (l <= 0 && x->size <= r) return x->sum;
        push(x);
        int m = size(x->left);
        VAL ret = l <= m && m < r ? x->val : VAL(0);
        if (l < m) ret += prod(x->left, l, r);
        if (m + 1 < r) ret += prod(x->right, l - m - 1, r - m - 1);
        return ret;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    RBST<mint> seq;
    for (int i = 0; i < n; i++) {
        mint v;
        cin >> v;
        seq.insert(i, v);
    }
    while (q--) {
        int t, l, r;
        cin >> t >> l;
        if (t == 0) {
            mint x;
            cin >> x;
            seq.insert(l, x);
        } else if (t == 1)
            seq.erase(l);
        else {
            cin >> r;
            if (t == 2) seq.reverse(l, r);
            if (t == 3) {
                mint b, c;
                cin >> b >> c;
                seq.apply(l, r, b, c);
            }
            if (t == 4) cout << seq.prod(l, r) << '\n';
        }
    }
}
