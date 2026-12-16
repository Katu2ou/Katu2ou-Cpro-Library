/*
  <動的最大流（辺の追加・削除・容量変更）>
    始点 s と終点 t を固定し，更新前のフローを再利用して最大流を求める．
    C++17 以上と AtCoder Library を使用．有向辺，非負整数容量．自己ループ・多重辺も可．

    [使い方]
      DynamicMaxFlow<Cap> g(n, s, t);  // 0-indexed，Cap は int または long long
      g.add_edge(u, v, cap) は追加した辺の番号を返す．
      g.change_capacity(i, cap) は辺 i の容量を cap に変更する．
      g.remove_edge(i) は容量を 0 にする．番号は変わらず，容量を戻せば再利用できる．
      g.flow() は更新後の最大流量の総量を返す．差分ではない．
      g.get_edge(i)，g.edges() は最大流での辺の情報 {from, to, cap, flow} を返す．
      g.min_cut() は最小カットの s 側を示す vector<bool> を返す．
      上のどの問い合わせでも必要なら先に増流する．まとめて辺を追加してもよい．

    [使用例]
      DynamicMaxFlow<int> g(3, 0, 2);
      int id = g.add_edge(0, 1, 5);
      g.add_edge(1, 2, 4);
      g.add_edge(0, 2, 1);
      int a = g.flow();             // 5
      g.change_capacity(id, 2);
      int b = g.flow();             // 3
      g.remove_edge(id);
      int c = g.flow();             // 1

    [仕組み・計算量]
      容量を現在の流量より小さくするとき，超過分だけ残余グラフで迂回させる．
      迂回路がなければ補助辺を使って総流量を減らす．次の問い合わせで再び最大化する．
      追加はならし O(1)．容量変更時と問い合わせ時にそれぞれ高々 1 回 ACL の最大流を呼ぶ．
      1 回の最悪計算量は O(V^2 E)．更新のない flow は O(1)．空間 O(V+E)．
      最大流量の総量を Cap に収める．
      https://atcoder.github.io/ac-library/production/document_ja/maxflow.html

    [ローカル検証] tests/dynamic-maxflow-test.cpp，tests/bipartitematching.cpp
*/

#ifndef KATU2OU_DYNAMIC_MAXFLOW_CPP
#define KATU2OU_DYNAMIC_MAXFLOW_CPP

#include <atcoder/maxflow>
#include <cassert>
#include <limits>
#include <vector>

template <class Cap = long long>
struct DynamicMaxFlow {
    using edge = typename atcoder::mf_graph<Cap>::edge;

    DynamicMaxFlow(int n, int s, int t) : g_(n), s_(s), t_(t) {
        assert(0 <= s && s < n && 0 <= t && t < n && s != t);
        g_.add_edge(t, s, 0);  // 内部の辺 0 は補助辺専用
    }

    int add_edge(int u, int v, Cap cap) {
        if (cap > 0) dirty_ = true;
        return g_.add_edge(u, v, cap) - 1;
    }

    void change_capacity(int i, Cap cap) {
        assert(i >= 0 && cap >= 0);
        auto e = g_.get_edge(i + 1);
        if (cap >= e.flow) {
            if (cap > e.cap) dirty_ = true;
            g_.change_edge(i + 1, cap, e.flow);
            return;
        }
        // t -> s に現在の総流量を流すと循環になる．u -> v の超過分を消しても，
        // その辺を含む循環を逆にたどれば u から v に必ず同量を流し直せる．
        Cap excess = e.flow - cap;
        g_.change_edge(i + 1, cap, cap);
        g_.change_edge(0, value_, value_);
        [[maybe_unused]] Cap sent = g_.flow(e.from, e.to, excess);
        assert(sent == excess);
        Cap remaining = g_.get_edge(0).flow;
        g_.change_edge(0, 0, 0);
        if (remaining < value_) dirty_ = true;
        value_ = remaining;
    }

    void remove_edge(int i) { change_capacity(i, 0); }

    Cap flow() {
        if (dirty_) {
            value_ += g_.flow(s_, t_, std::numeric_limits<Cap>::max() - value_);
            dirty_ = false;
        }
        return value_;
    }

    edge get_edge(int i) {
        assert(i >= 0);
        flow();
        return g_.get_edge(i + 1);
    }

    std::vector<edge> edges() {
        flow();
        auto result = g_.edges();
        result.erase(result.begin());
        return result;
    }

    std::vector<bool> min_cut() {
        flow();
        return g_.min_cut(s_);
    }

  private:
    atcoder::mf_graph<Cap> g_;
    int s_, t_;
    Cap value_ = 0;
    bool dirty_ = false;
};

#endif
