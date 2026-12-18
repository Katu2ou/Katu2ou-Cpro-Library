/*
  <汎用 Segment Tree Beats | 作用が失敗し得る遅延セグ木>
    ACL 形式の遅延セグ木に，集計値だけで更新できない場合に子へ降りる処理を加えたもの．
    具体的な区間 chmin・chmax と総和の実装例は同じフォルダの segment-tree-beats-2.cpp も参照．

    [使い方]
      lazy_segtree<S,op,e,F,mapping,composition,id> seg(v);  v は各葉を並べた vector<S>．
      このファイルの型はグローバル名前空間にある．S は公開メンバ bool fail を持つ．
      op(S,S) と e() は集約と単位元．どちらも fail が false の S を返す．
      mapping(F f,S x) は区間への更新を計算する．集計値から定まらない場合だけ fail を true にする．
        その場合は子へ更新を伝えて op で再構築する．葉での失敗は禁止．
      composition(F f,F g) は g の後に f を適用する更新，id() は何もしない更新を返す．
      seg.set(i,x) は 1 点を上書きし，seg.get(i) はその S を返す．
      seg.apply(i,f) は 1 点，seg.apply(l,r,f) は [l,r) を更新する．添字は 0 始まり．
      seg.prod(l,r) は [l,r) の集約，seg.all_prod() は全体の集約を S で返す．
      max_right(l,g) と min_left(r,g) は単調な条件 g を満たす最大右端と最小左端．g(e()) は true．

    [使用例]
      // 区間 chmin と総和の例．型と関数は main の外に置く
      struct S { int lo, hi, len; long long sum; bool fail = false; };
      using F = int;
      S op(S a, S b) {
          return {min(a.lo,b.lo), max(a.hi,b.hi), a.len+b.len, a.sum+b.sum};
      }
      S e() { return {INT_MAX, INT_MIN, 0, 0}; }
      S mapping(F f, S x) {
          if (x.hi <= f) return x;  // 全て上限以下
          if (x.lo >= f) return {f, f, x.len, 1LL*f*x.len};  // 全て f にそろう
          x.fail = true;  // 上限を超える要素の個数が分からないので子へ降りる
          return x;
      }
      F composition(F f, F g) { return min(f,g); }
      F id() { return INT_MAX; }

      // main 内
      vector<S> v;
      for (int x : {5, 1, 4}) v.push_back({x, x, 1, x});
      lazy_segtree<S, op, e, F, mapping, composition, id> seg(v);
      seg.apply(0, 3, 3);               // {3, 1, 3}
      long long sum = seg.prod(1, 3).sum;  // 4

    [計算量・制約]
      各関数が定数時間なら構築・空間 O(n)，全体取得 O(1)．通常の区間操作 O(log n) に，
      失敗で子へ降りた回数に比例する時間が加わる．償却計算量は S と F の設計ごとに証明する．
      上の使用例は失敗時の動作を示すための簡易版で，1 回の更新に O(n) かかる場合がある．

    [参照] https://rsm9.hatenablog.com/entry/2021/02/01/220408
*/


// atcoder::lazy_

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
        if (k < size) 
        {
            lz[k] = composition(f, lz[k]);
            //これを追加
            if (d[k].fail) push(k), update(k);
        }
    }
    void push(int k) {
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = id();
    }
};
