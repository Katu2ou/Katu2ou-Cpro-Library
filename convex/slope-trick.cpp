/*
  <Slope Trick | 重み付き区分線形凸関数>
    整数座標上の f(x) を管理する．初期値は全域で 0．C++17 以上（GCC / Clang）．
    SlopeTrick<long long> f;  // 負の座標も可．単独で使用できる．
    T は符号付き整数型．重み w は非負整数で，省略時は 1．
    座標・重み・返り値は T に，内部の積・総和・座標差は符号付き __int128 に収める．
    答えが 64 bit を超える場合は SlopeTrick<__int128> を使う．

    [基本操作] n は左右を合わせた折れ点の個数．同じ折れ点の重みは一括管理する．
      f.add_all(c)          f(x) += c                                    O(1)
      f.add_a_minus_x(a,w)  f(x) += w * max(a-x,0)                       期待 O(log n)
      f.add_x_minus_a(a,w)  f(x) += w * max(x-a,0)                       期待 O(log n)
      f.add_abs(a,w)        f(x) += w * |x-a|                            期待 O(log n)
      f.eval(x) または f(x)  関数を変更せずに f(x) を返す                 期待 O(log n)
      f.get_min()           最小値を返す                                 O(1)
      f.argmin()            最小区間の両端を pair<optional<T>,optional<T>> で返す．
                            左の nullopt は -∞，右の nullopt は +∞        O(1)
      f.minimizer(hint)     最小区間のうち hint（省略時 0）に最も近い点    O(1)

    [DP の遷移] 更新前を F とする．返り値の Step は復元が不要なら捨ててよい．
      f.shift(d)            f(x) = F(x-d)                                O(1)
      f.shift(a,b)          f(x) = min_{x-b <= y <= x-a} F(y)  (a <= b)  O(1)
      f.clear_right()       f(x) = min_{y <= x} F(y)                     右の折れ点数に比例
      f.clear_left()        f(x) = min_{y >= x} F(y)                     左の折れ点数に比例
      各 Step は previous(x) で遷移先 x に対する最適な遷移元 y を O(1) で返す．
      f.restore(steps) は終点を f.minimizer() にして逆算し，始点から終点までを返す．
      f.restore(steps, x) なら終点を x に固定．計 k 回の遷移で時間・追加空間 O(k)．
      加算は座標を変えないので記録不要．畳み込みの分岐では下記 optimal_split を使う．

    [2 関数の演算] g の折れ点数を m とする．
      f.merge(g)                 f(x) += g(x)．g は保存．コピー O(m) を含む．
      f.merge(std::move(g))      g を消費して小さい側から加算．期待 O(min(n,m) log(n+m+2))．
      auto h = min_plus_convolution(f, g);  // f.min_plus_convolution(g) も可
        h(x) = min_{y+z=x} (f(y)+g(z))．f,g は保存．時間・空間 O(n+m)．
      auto [y,z] = f.optimal_split(g,x);    // 上の最小値を与える 1 組を返す
        x を固定して凸関数の右差分を二分探索．D = |f.minimizer()+g.minimizer()-x| として
        期待 O(log(D+2) log(n+m+2))．y,z が両方とも T に収まる最適解が必要．
        畳み込み前の 2 関数を保持しておき，復元した y,z からそれぞれの履歴をたどる．

    [使用例] 2|x0-3| + |x1-8| を |x1-x0| <= 2 のもとで最小化
      SlopeTrick<long long> f;
      std::vector<SlopeTrick<long long>::Step> steps;
      f.add_abs(3, 2);
      steps.push_back(f.shift(-2, 2));
      f.add_abs(8);
      auto xs = f.restore(steps);  // {3, 5}，f.get_min() == 3

    [仕組み]
      f(x) = 最小値 + Σ_{p∈L} w_p max(p-x,0) + Σ_{p∈R} w_p max(x-p,0)．
      max L <= min R を保ち，左右を部分木の重みと加重和を持つ乱択平衡二分探索木で管理する．
      重み w を w 個のノードに展開しない．本体の空間は O(n)．
      https://maspypy.com/slope-trick-1-解説編
    [ローカル検証] tests/slope-trick-test.cpp，tests/abc127-f.cpp，tests/abc217-h.cpp
*/
#ifndef KATU2OU_SLOPE_TRICK_CPP
#define KATU2OU_SLOPE_TRICK_CPP

#include <algorithm>
#include <cassert>
#include <limits>
#include <memory>
#include <optional>
#include <random>
#include <utility>
#include <vector>

template <class T = long long>
class SlopeTrick {
    static_assert(std::numeric_limits<T>::is_signed && std::numeric_limits<T>::is_integer);
    using I = __int128;
    static T narrow(I x) {
        assert(std::numeric_limits<T>::min() <= x && x <= std::numeric_limits<T>::max());
        return static_cast<T>(x);
    }

    struct Node;
    using Ptr = std::unique_ptr<Node>;
    struct Node {
        Ptr l, r;
        I x, w, mass, sum, lo, hi, lazy = 0;
        int size = 1;
        Node(I pos, I weight) : x(pos), w(weight), mass(w), sum(x*w), lo(x), hi(x) {}

        void apply(I d) {
            x += d;
            lo += d;
            hi += d;
            sum += d * mass;
            lazy += d;
        }
        void push() {
            if (!lazy) return;
            if (l) l->apply(lazy);
            if (r) r->apply(lazy);
            lazy = 0;
        }
        void pull() {
            size = 1 + count(l) + count(r);
            mass = w + weight(l) + weight(r);
            sum = x*w + total(l) + total(r);
            lo = l ? l->lo : x;
            hi = r ? r->hi : x;
        }
    };
    Ptr left_, right_;
    I minimum_ = 0;

    static int count(const Ptr& p) { return p ? p->size : 0; }
    static I weight(const Ptr& p) { return p ? p->mass : 0; }
    static I total(const Ptr& p) { return p ? p->sum : 0; }
    static int random_index(int n) {
        static thread_local std::mt19937_64 engine(0x2f431cd8ULL);
        return int(engine() % n);
    }

    // 座標の異なる 2 本の木を順に連結する．
    static Ptr join(Ptr a, Ptr b) {
        if (!a) return b;
        if (!b) return a;
        assert(a->hi < b->lo);
        if (random_index(a->size + b->size) < a->size) {
            a->push();
            a->r = join(std::move(a->r), std::move(b));
            a->pull();
            return a;
        }
        b->push();
        b->l = join(std::move(a), std::move(b->l));
        b->pull();
        return b;
    }
    struct Parts { Ptr lower; I w; Ptr higher; };
    static Parts partition(Ptr p, I x) {
        if (!p) return {nullptr, 0, nullptr};
        p->push();
        if (x == p->x) return {std::move(p->l), p->w, std::move(p->r)};
        if (x < p->x) {
            auto q = partition(std::move(p->l), x);
            p->l = std::move(q.higher);
            p->pull();
            q.higher = std::move(p);
            return q;
        }
        auto q = partition(std::move(p->r), x);
        p->r = std::move(q.lower);
        p->pull();
        q.lower = std::move(p);
        return q;
    }
    static Ptr insert(Ptr p, I x, I w) {
        auto q = partition(std::move(p), x);
        auto mid = std::make_unique<Node>(x, q.w + w);
        return join(join(std::move(q.lower), std::move(mid)), std::move(q.higher));
    }

    // 境界の座標が左右で重なるときはまとめてから連結する．
    static Ptr concat(Ptr l, Ptr r) {
        if (l && r && l->hi == r->lo) {
            const I x = l->hi;
            auto q = partition(std::move(l), x);
            l = std::move(q.lower);
            r = insert(std::move(r), x, q.w);
        }
        return join(std::move(l), std::move(r));
    }
    // 重みを左から k だけ切り出す．境界上の 1 点だけ重みを分けることがある．
    static std::pair<Ptr, Ptr> cut(Ptr p, I k) {
        if (k == 0) return {nullptr, std::move(p)};
        if (k == weight(p)) return {std::move(p), nullptr};
        p->push();
        const I a = weight(p->l);
        if (k < a) {
            auto q = cut(std::move(p->l), k);
            p->l = std::move(q.second);
            p->pull();
            q.second = std::move(p);
            return q;
        }
        if (k > a + p->w) {
            auto q = cut(std::move(p->r), k - a - p->w);
            p->r = std::move(q.first);
            p->pull();
            q.first = std::move(p);
            return q;
        }
        if (k == a) {
            auto l = std::move(p->l);
            p->pull();
            return {std::move(l), std::move(p)};
        }
        auto r = std::move(p->r);
        if (k < a + p->w) {
            auto mid = std::make_unique<Node>(p->x, a + p->w - k);
            mid->r = std::move(r);
            mid->pull();
            r = std::move(mid);
            p->w = k - a;
        }
        p->pull();
        return {std::move(p), std::move(r)};
    }

    // x 未満（inclusive なら x 以下）の重みと加重和．遅延分は読み取り中に加味する．
    static std::pair<I, I> prefix(const Ptr& root, I x, bool inclusive) {
        I w = 0, sum = 0, d = 0;
        const Node* p = root.get();
        while (p) {
            const I pos = p->x + d;
            d += p->lazy;
            if (pos < x || (inclusive && pos == x)) {
                w += weight(p->l) + p->w;
                sum += total(p->l) + d * weight(p->l) + pos * p->w;
                p = p->r.get();
            } else {
                p = p->l.get();
            }
        }
        return {w, sum};
    }
    I slope(I x, bool right) const {
        return prefix(left_, x, right).first + prefix(right_, x, right).first - weight(left_);
    }

    // (p-x)_+ = (x-p)_+ + p-x．左側の総重量を決めてから境界を引き直す．
    void add(I x, I wl, I wr) {
        assert(wl >= 0 && wr >= 0);
        if (!wl && !wr) return;
        if ((!wl || !right_ || x <= right_->lo) && (!wr || !left_ || x >= left_->hi)) {
            if (wl) left_ = insert(std::move(left_), x, wl);
            if (wr) right_ = insert(std::move(right_), x, wr);
            return;
        }
        const I k = weight(left_) + wl, bias = total(left_) + x * wl;
        auto tree = concat(std::move(left_), std::move(right_));
        auto q = cut(insert(std::move(tree), x, wl + wr), k);
        left_ = std::move(q.first);
        right_ = std::move(q.second);
        minimum_ += bias - total(left_);
    }

    template <class F>
    static void visit(const Ptr& p, F&& fn, I d = 0) {
        if (!p) return;
        visit(p->l, fn, d + p->lazy);
        fn(p->x + d, p->w);
        visit(p->r, fn, d + p->lazy);
    }
    static Ptr copy_tree(const Ptr& p, I d = 0) {
        if (!p) return {};
        auto q = std::make_unique<Node>(p->x + d, p->w);
        q->l = copy_tree(p->l, d + p->lazy);
        q->r = copy_tree(p->r, d + p->lazy);
        q->pull();
        return q;
    }
    using Points = std::vector<std::pair<I, I>>;
    static Ptr build(const Points& v, int l, int r) {
        if (l == r) return {};
        const int i = l + random_index(r - l);
        auto p = std::make_unique<Node>(v[i].first, v[i].second);
        p->l = build(v, l, i);
        p->r = build(v, i+1, r);
        p->pull();
        return p;
    }
    // 最小区間から外向きに，傾きの絶対値が同じ段階の折れ点座標を足す．
    // 片方が尽きると，以降の移動はその関数の最後の傾きだけを使う．
    static Ptr convolve_side(const Ptr& a, const Ptr& b, bool left) {
        if (!a || !b) return {};
        auto points = [left](const Ptr& p) {
            Points v;
            v.reserve(p->size);
            visit(p, [&](I x, I w) { v.emplace_back(x, w); });
            if (left) std::reverse(v.begin(), v.end());
            return v;
        };
        auto u = points(a), v = points(b);
        Points out;
        out.reserve(u.size() + v.size());
        std::size_t i = 0, j = 0;
        while (i < u.size() && j < v.size()) {
            const I w = std::min(u[i].second, v[j].second);
            out.emplace_back(u[i].first + v[j].first, w);
            if ((u[i].second -= w) == 0) ++i;
            if ((v[j].second -= w) == 0) ++j;
        }
        if (left) std::reverse(out.begin(), out.end());
        return build(out, 0, int(out.size()));
    }

public:
    SlopeTrick() = default;
    SlopeTrick(const SlopeTrick& f)
        : left_(copy_tree(f.left_)), right_(copy_tree(f.right_)), minimum_(f.minimum_) {}
    SlopeTrick(SlopeTrick&&) noexcept = default;
    SlopeTrick& operator=(SlopeTrick&&) noexcept = default;
    SlopeTrick& operator=(const SlopeTrick& f) {
        if (this != &f) *this = SlopeTrick(f);
        return *this;
    }

    int size() const { return count(left_) + count(right_); }
    void add_all(T c) { minimum_ += c; }
    void add_a_minus_x(T a, T w = 1) { add(a, w, 0); }
    void add_x_minus_a(T a, T w = 1) { add(a, 0, w); }
    void add_abs(T a, T w = 1) { add(a, w, w); }
    T get_min() const { return narrow(minimum_); }
    std::pair<std::optional<T>, std::optional<T>> argmin() const {
        std::optional<T> l, r;
        if (left_) l = narrow(left_->hi);
        if (right_) r = narrow(right_->lo);
        return {l, r};
    }
    T minimizer(T hint = 0) const {
        if (left_ && hint < left_->hi) return narrow(left_->hi);
        if (right_ && hint > right_->lo) return narrow(right_->lo);
        return hint;
    }
    T eval(T x) const {
        auto [lw, ls] = prefix(left_, x, true);
        auto [rw, rs] = prefix(right_, x, false);
        return narrow(minimum_ + (total(left_) - ls) - (weight(left_) - lw) * x + rw * x - rs);
    }
    T operator()(T x) const { return eval(x); }

    struct Step {
        T anchor;
        std::optional<T> lower, upper;  // lower <= x-y <= upper
        T previous(T x) const {
            I y = anchor;
            if (lower) y = std::min(y, I(x) - *lower);
            if (upper) y = std::max(y, I(x) - *upper);
            return narrow(y);
        }
    };
    Step shift(T a, T b) {
        assert(a <= b);
        Step step{minimizer(), a, b};
        if (left_) left_->apply(a);
        if (right_) right_->apply(b);
        return step;
    }
    Step shift(T d) { return shift(d, d); }
    Step clear_right() {
        Step step{minimizer(), T(0), std::nullopt};
        right_.reset();
        return step;
    }
    Step clear_left() {
        Step step{minimizer(), std::nullopt, T(0)};
        left_.reset();
        return step;
    }
    std::vector<T> restore(const std::vector<Step>& steps,
                           std::optional<T> terminal = std::nullopt) const {
        std::vector<T> xs(steps.size() + 1);
        xs.back() = terminal ? *terminal : minimizer();
        for (std::size_t i = steps.size(); i > 0; --i) xs[i-1] = steps[i-1].previous(xs[i]);
        return xs;
    }

    void merge(SlopeTrick other) {
        if (size() < other.size()) std::swap(*this, other);
        minimum_ += other.minimum_;
        visit(other.left_, [&](I x, I w) { add(x, w, 0); });
        visit(other.right_, [&](I x, I w) { add(x, 0, w); });
    }
    SlopeTrick min_plus_convolution(const SlopeTrick& g) const {
        SlopeTrick h;
        h.minimum_ = minimum_ + g.minimum_;
        h.left_ = convolve_side(left_, g.left_, true);
        h.right_ = convolve_side(right_, g.right_, false);
        return h;
    }
    std::pair<T, T> optimal_split(const SlopeTrick& g, T x) const {
        // f(y) + g(x-y) の最小点は各項の最小点の間に存在する．
        // y と x-y の両方が T に収まる区間に，それぞれの最小点を制限する．
        const I low = std::numeric_limits<T>::min(), high = std::numeric_limits<T>::max();
        const I lo = x < 0 ? low : I(x) - high;
        const I hi = x < 0 ? I(x) - low : high;
        I l = std::clamp<I>(minimizer(), lo, hi);
        I r = I(x) - std::clamp<I>(g.minimizer(), lo, hi);
        if (l > r) std::swap(l, r);
        while (l < r) {
            using U = unsigned __int128;
            const I y = l + I((U(r) - U(l)) / 2);
            if (slope(y, true) >= g.slope(I(x) - y, false)) r = y;
            else l = y + 1;
        }
        assert(l != lo || slope(l, false) <= g.slope(I(x) - l, true));
        assert(l != hi || slope(l, true) >= g.slope(I(x) - l, false));
        return {narrow(l), narrow(I(x) - l)};
    }
};

template <class T>
SlopeTrick<T> min_plus_convolution(const SlopeTrick<T>& f, const SlopeTrick<T>& g) {
    return f.min_plus_convolution(g);
}

#endif
