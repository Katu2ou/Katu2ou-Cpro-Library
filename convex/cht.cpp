/*
  <CHT | 座標圧縮 Li Chao Tree，線分追加，削除，最適な直線の ID>
    y = ax+b の最小値（最大値）とそれを与える ID を求める．傾きも x も任意順でよい．
    C++17 以上（GCC / Clang）．係数と座標は 64 bit 以下の符号付き整数．
    比較は __int128 で行い，最適値だけを Value 型に変換する．同値では小さい ID を優先．

    [使い方] その場で答えが必要なら CHT を使う．
      CHT<long long> cht(xs);                  // 最小値．問い合わせる x をすべて渡す
      CHT<long long, false> mx(xs);            // 最大値
      CHT<long long, true, __int128> big(xs);  // 最適値が long long を超える場合
      int id = cht.add_line(a,b);              // 全域で有効．追加した ID を返す
      int s = cht.add_segment(l,r,a,b);        // 半開区間 [l,r)．端点の事前登録は不要
      auto ans = cht.query(x);                 // optional<pair<Value,int>>．候補なしは nullopt
      auto val = cht.get(x);                   // optional<Value>．値だけを取得
      cht.erase(id);                           // 指定 ID の直線または線分を削除．なければ false
      cht.undo();                              // 最後の有効な追加を取り消す．空なら false
      int t = cht.snapshot();                  // 有効な追加の本数を記録
      cht.rollback(t);                         // 末尾から t 本になるまで取り消す
      cht.size(), cht.empty()                  // 有効な追加の本数，空判定
      座標は内部でソート・重複除去する．問い合わせる x は登録必須．
      ID は削除後も再利用しない 0 始まりの追加順．末尾の引数で明示指定もできる．
      同一 ID が複数あれば erase は最後の 1 本を消す．削除を使うなら ID を一意にするとよい．
      空の線分も 1 回の追加．snapshot は先頭 t 本が変わらない間のみ有効．erase の逆操作は行わない．

    [計算量] X は登録座標の種類数，L = log(X+2)．配列の伸長は償却計算量．
      座標を K 個渡すと構築は O(K log(K+2))，昇順なら O(K)．
      直線追加 O(L)，線分追加 O(L^2)，query / get O(L)，snapshot O(1)．
      undo はその追加で変更したノード数 + O(1)．rollback は取り消した分の合計．
      erase は削除対象以降を巻き戻して後続の追加をやり直す．対象を含む末尾が
      直線 A 本，線分 B 本なら O(1 + A L + B L^2)．存在しない ID の検索は O(size())．
      空間は O(X + 有効な追加数 + 変更履歴の長さ)（vector の確保容量はピーク時分）．

    [削除が多く，クエリを先読みできる場合] OfflineCHT を使う．
      OfflineCHT<long long> q;                 // 座標は q.query から自動収集
      int u = q.add_line(1,0);                 // ID 0，y = x
      int v = q.add_segment(0,5,-1,4);         // ID 1，y = -x+4
      int i = q.query(2);                      // 問い合わせ番号を返す
      q.erase(u);
      int j = q.query(2);
      auto ans = q.solve();                    // *ans[i] = {2,0}，*ans[j] = {2,1}
      ID は自動採番．登録は償却 O(1)．Q 回の問い合わせの時間軸で有効期間を区間分解する．
      solve は座標のソート O(Q log(Q+2)) に加え，直線 1 本 O(L log(Q+2))，
      線分 1 本 O(L^2 log(Q+2))，問い合わせ 1 回 O(L)．登録順で結果を返す．

    [ローカル検証] tests/cht-test.cpp，tests/line_add_get_min.cpp，tests/segment_add_get_min.cpp
*/
#ifndef KATU2OU_CHT_CPP
#define KATU2OU_CHT_CPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

template <class T = long long, bool Minimize = true, class Value = T>
class CHT {
    using Wide = __int128;
    static_assert(std::numeric_limits<T>::is_integer && std::numeric_limits<T>::is_signed
                  && sizeof(T) <= 8);
    static_assert(std::numeric_limits<Value>::is_integer && std::numeric_limits<Value>::is_signed);
    struct Line {
        T a, b;
        int l, r, id;
        std::size_t start;
        Wide eval(T x) const { return Wide(a) * x + b; }
    };
    std::vector<T> xs_;
    std::vector<int> tree_;  // lines_ 内の添字．-1 は空．外部 ID とは区別する
    std::vector<Line> lines_;
    std::vector<std::pair<int, int>> history_;
    int added_ = 0;

    int index(T x) const {
        return int(std::lower_bound(xs_.begin(), xs_.end(), x) - xs_.begin());
    }
    static bool wins(Wide a, int id_a, Wide b, int id_b) {
        if (a == b) return id_a < id_b;
        return Minimize ? a < b : a > b;
    }
    bool better(int i, int j, T x) const {
        if (j == -1) return true;
        return wins(lines_[i].eval(x), lines_[i].id, lines_[j].eval(x), lines_[j].id);
    }

    // 中点で勝つ直線を残す．もう一方が勝つ可能性のある側は高々片方．
    void insert_node(int k, int l, int r, int i) {
        const int m = l + (r-l)/2;
        if (better(i, tree_[k], xs_[m])) {
            history_.emplace_back(k, tree_[k]);
            std::swap(i, tree_[k]);
        }
        if (i == -1 || r-l == 1) return;
        if (better(i, tree_[k], xs_[l])) insert_node(2*k, l, m, i);
        else if (better(i, tree_[k], xs_[r-1])) insert_node(2*k+1, m, r, i);
    }
    void insert_range(int k, int l, int r, int i) {
        const auto& f = lines_[i];
        if (f.l <= l && r <= f.r) {
            insert_node(k, l, r, i);
            return;
        }
        const int m = l + (r-l)/2;
        if (f.l < m) insert_range(2*k, l, m, i);
        if (m < f.r) insert_range(2*k+1, m, r, i);
    }
    void apply(int i) {
        lines_[i].start = history_.size();
        if (lines_[i].l < lines_[i].r) insert_range(1, 0, int(xs_.size()), i);
    }
    int add(int l, int r, T a, T b, std::optional<int> id) {
        const int key = id.value_or(added_);
        ++added_;
        lines_.push_back({a, b, l, r, key, 0});
        apply(size()-1);
        return key;
    }
    void rewind_to(std::size_t start) {
        while (history_.size() > start) {
            auto [k, old] = history_.back();
            history_.pop_back();
            tree_[k] = old;
        }
    }

public:
    using Answer = std::optional<std::pair<Value, int>>;

    explicit CHT(std::vector<T> xs) {
        if (!std::is_sorted(xs.begin(), xs.end())) std::sort(xs.begin(), xs.end());
        xs_.assign(xs.begin(), std::unique(xs.begin(), xs.end()));
        tree_.assign(4 * xs_.size(), -1);
    }
    int size() const { return int(lines_.size()); }
    bool empty() const { return lines_.empty(); }
    int add_line(T a, T b, std::optional<int> id = std::nullopt) {
        return add(0, int(xs_.size()), a, b, id);
    }
    int add_segment(T l, T r, T a, T b, std::optional<int> id = std::nullopt) {
        assert(l <= r);
        return add(index(l), index(r), a, b, id);
    }
    Answer query(T x) const {
        const int p = index(x);
        assert(p < int(xs_.size()) && xs_[p] == x);
        Wide v = 0;
        bool found = false;
        int id = 0, k = 1, l = 0, r = int(xs_.size());
        while (l < r) {
            if (tree_[k] != -1) {
                const auto& f = lines_[tree_[k]];
                const Wide y = f.eval(x);
                if (!found || wins(y, f.id, v, id)) {
                    v = y;
                    id = f.id;
                    found = true;
                }
            }
            if (r-l == 1) break;
            const int m = l + (r-l)/2;
            if (p < m) {
                k = 2*k;
                r = m;
            } else {
                k = 2*k+1;
                l = m;
            }
        }
        if (!found) return std::nullopt;
        assert(std::numeric_limits<Value>::lowest() <= v && v <= std::numeric_limits<Value>::max());
        return std::make_pair(Value(v), id);
    }
    std::optional<Value> get(T x) const {
        const auto answer = query(x);
        if (!answer) return std::nullopt;
        return answer->first;
    }

    int snapshot() const { return size(); }
    bool undo() {
        if (empty()) return false;
        rewind_to(lines_.back().start);
        lines_.pop_back();
        return true;
    }
    void rollback(int t) {
        assert(0 <= t && t <= size());
        while (size() > t) undo();
    }
    bool erase(int id) {
        int i = size()-1;
        while (i >= 0 && lines_[i].id != id) --i;
        if (i < 0) return false;
        // 削除前に捨てられていた直線も候補に戻り得るので，後続を追加順に再処理する．
        rewind_to(lines_[i].start);
        lines_.erase(lines_.begin()+i);
        for (; i < size(); ++i) apply(i);
        return true;
    }
};

// 問い合わせ番号を時刻として使う．追加・削除の間に質問がなければ区間は空になる．
template <class T = long long, bool Minimize = true, class Value = T>
class OfflineCHT {
    using Tree = CHT<T, Minimize, Value>;
    struct Life {
        T a, b, l, r;
        bool segment;
        int start, end;
    };
    std::vector<Life> lines_;
    std::vector<T> queries_;

public:
    using Answer = typename Tree::Answer;
    int add_line(T a, T b) {
        lines_.push_back({a, b, T(0), T(0), false, int(queries_.size()), -1});
        return int(lines_.size())-1;
    }
    int add_segment(T l, T r, T a, T b) {
        assert(l <= r);
        lines_.push_back({a, b, l, r, true, int(queries_.size()), -1});
        return int(lines_.size())-1;
    }
    bool erase(int id) {
        if (id < 0 || id >= int(lines_.size()) || lines_[id].end != -1) return false;
        lines_[id].end = int(queries_.size());
        return true;
    }
    int query(T x) {
        queries_.push_back(x);
        return int(queries_.size())-1;
    }
    std::vector<Answer> solve() const {
        const int q = int(queries_.size());
        if (q == 0) return {};
        int base = 1;
        while (base < q) base *= 2;
        std::vector<std::vector<int>> bucket(2*base);
        for (int id = 0; id < int(lines_.size()); ++id) {
            const auto& f = lines_[id];
            int l = f.start + base, r = (f.end == -1 ? q : f.end) + base;
            while (l < r) {
                if (l & 1) bucket[l++].push_back(id);
                if (r & 1) bucket[--r].push_back(id);
                l /= 2;
                r /= 2;
            }
        }

        Tree tree(queries_);
        std::vector<Answer> answers(q);
        auto dfs = [&](auto&& self, int k) -> void {
            const int checkpoint = tree.snapshot();
            for (int id : bucket[k]) {
                const auto& f = lines_[id];
                if (f.segment) tree.add_segment(f.l, f.r, f.a, f.b, id);
                else tree.add_line(f.a, f.b, id);
            }
            if (k < base) {
                self(self, 2*k);
                self(self, 2*k+1);
            } else if (k-base < q) {
                answers[k-base] = tree.query(queries_[k-base]);
            }
            tree.rollback(checkpoint);
        };
        dfs(dfs, 1);
        return answers;
    }
};

#endif
