/*
  <Monotone CHT | 傾きが単調な直線集合の最小値・最大値>
    直線 y = ax + b を傾き a の広義昇順または広義降順で追加する．向きは自動判定．
    x は事前登録不要．追加と問い合わせを交互に行える．同値なら最小の ID を返す．

    [使い方] C++17 以上（GCC / Clang）．
      MonotoneCHT<long long> cht;         // 最小値
      MonotoneCHT<long long, false> mx;   // 最大値
      cht.add_line(a,b,id)  直線を追加し ID を返す．省略時の ID は 0 始まりの追加順．
      cht.query(x)          {最適値, ID} を返す．x が広義昇順または広義降順のときに使う．
      cht.get(x)            query(x) の値のみを返す．
      cht.query_any(x)      任意順の x で {最適値, ID} を返す．query の走査位置は変化しない．
      cht.get_any(x)        query_any(x) の値のみを返す．
      cht.empty()           空判定．空のときの問い合わせは不可．
      cht.size()            保持している候補直線の本数．
      cht.clear()           傾きの向き・追加順も含めて初期化する．

    [計算量] 追加回数を N として空間 O(N)．
      add_line は償却 O(1)．query と get を合わせた x が単調なら，追加を含め 1 操作償却 O(1)．
      傾きと x の向きは独立に選べる．x が行き来すると query は 1 回 O(N) になることがある．
      query_any と get_any は O(log N)．どの問い合わせでも候補直線を捨てないので併用できる．

    [数値の範囲]
      係数と x は 64 bit 以下の符号付き整数．計算には __int128 を使う．
      最適値の型は既定で係数と同じ．大きな値を返す場合は第 3 引数で指定する．
      MonotoneCHT<long long, true, __int128> wide;
      追加回数は int に収める．線分追加や指定した直線の削除には対応しない．

    [使用例] dp[i] = min_{j<i} (dp[j] + (h[i]-h[j])^2 + C)，h が昇順の場合．
      MonotoneCHT<long long> cht;
      cht.add_line(-2*h[0], h[0]*h[0], 0);  // dp[0] = 0，h の要素は long long
      for (int i = 1; i < n; ++i) {
          auto [v, j] = cht.query(h[i]);
          dp[i] = v + h[i]*h[i] + C;
          prev[i] = j;
          cht.add_line(-2*h[i], dp[i] + h[i]*h[i], i);
      }

    [仕組み] x または -x を z とし，z が増えるほど後の直線が有利な向きに揃える．
      各直線が初めて最適となる整数 z を昇順で持つ．新しい直線の開始位置が
      末尾の開始位置以下なら，末尾の直線は最適になれない．各直線は高々 1 回削除される．
    [ローカル検証] tests/monotone-cht-test.cpp，tests/dp-z-cht.cpp，tests/abc289-g.cpp
*/
#ifndef KATU2OU_MONOTONE_CHT_CPP
#define KATU2OU_MONOTONE_CHT_CPP

#include <cassert>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

template <class T = long long, bool Minimize = true, class Value = T>
class MonotoneCHT {
    using Wide = __int128;
    static_assert(std::numeric_limits<T>::is_integer && std::numeric_limits<T>::is_signed
                  && sizeof(T) <= 8);
    static_assert(std::numeric_limits<Value>::is_integer && std::numeric_limits<Value>::is_signed);
    struct Line {
        T a, b;
        int id;
        Wide first;
    };
    std::vector<Line> hull_;
    int direction_ = 0, added_ = 0, pos_ = 0;

    Wide coordinate(T x) const {
        return direction_ == (Minimize ? 1 : -1) ? -Wide(x) : Wide(x);
    }

    // 新しい直線が勝つ条件は d*z > p．同値で ID が小さいときだけ等号を含める．
    // 整数の除算は 0 方向への丸めなので，負の余りでは商をそのまま使う．
    static Wide first_win(const Line& old, const Line& next) {
        Wide d = Wide(next.a) - old.a;
        if (d < 0) d = -d;
        const Wide p = Minimize ? Wide(next.b) - old.b : Wide(old.b) - next.b;
        const Wide rem = p % d;
        return p / d + (rem > 0 || (rem == 0 && old.id <= next.id));
    }

    std::pair<Value, int> result(int i, T x) const {
        const Line& l = hull_[i];
        const Wide v = Wide(l.a) * x + l.b;
        assert(std::numeric_limits<Value>::lowest() <= v && v <= std::numeric_limits<Value>::max());
        return {Value(v), l.id};
    }

public:
    bool empty() const { return hull_.empty(); }
    int size() const { return int(hull_.size()); }
    void clear() {
        hull_.clear();
        direction_ = added_ = pos_ = 0;
    }

    int add_line(T a, T b, std::optional<int> id = std::nullopt) {
        Line next{a, b, id.value_or(added_), std::numeric_limits<Wide>::lowest()};
        ++added_;
        if (!empty() && a != hull_.back().a) {
            const int dir = a > hull_.back().a ? 1 : -1;
            if (direction_ == 0) direction_ = dir;
            assert(direction_ == dir);
        }
        if (!empty() && a == hull_.back().a) {
            const Line& old = hull_.back();
            if (b == old.b ? old.id <= next.id : (Minimize ? old.b < b : old.b > b))
                return next.id;
            hull_.pop_back();
        }
        while (!empty()) {
            next.first = first_win(hull_.back(), next);
            if (hull_.back().first < next.first) break;
            hull_.pop_back();
        }
        hull_.push_back(next);
        if (pos_ >= size()) pos_ = size() - 1;
        return next.id;
    }

    std::pair<Value, int> query(T x) {
        assert(!empty());
        const Wide z = coordinate(x);
        while (pos_ > 0 && hull_[pos_].first > z) --pos_;
        while (pos_ + 1 < size() && hull_[pos_+1].first <= z) ++pos_;
        return result(pos_, x);
    }
    Value get(T x) { return query(x).first; }

    std::pair<Value, int> query_any(T x) const {
        assert(!empty());
        const Wide z = coordinate(x);
        int l = 0, r = size();
        while (r - l > 1) {
            const int mid = l + (r - l) / 2;
            if (hull_[mid].first <= z) l = mid;
            else r = mid;
        }
        return result(l, x);
    }
    Value get_any(T x) const { return query_any(x).first; }
};

#endif
