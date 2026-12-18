/*
  <Common Interval Decomposition Tree>
    順列の連続区間のうち値の集合も連続するものを，共通区間分解木で表す．

    [利用方法]
    PermutationTree の各節点を DFS で番号付けし，親と区間，節点の種類を出力する．

    [移植元]
    依存ヘッダを展開し，単一ファイルで使えるように構成した．
    https://github.com/suisen-cp/cp-library-cpp/blob/c49e847ae29ed11510ad9cd7713f5ec77ddf20b1/test/src/datastructure/permutation_tree/common_interval_decomposition_tree.test.cpp (CC0-1.0)
    https://judge.yosupo.jp/problem/common_interval_decomposition_tree

    [関数の引数と返り値]
      main() → int  共通区間分解木の各節点の親・区間・種類を出力する．正常終了時は 0．
      solve(vector<int> p) → void  順列 p の共通区間分解木を作り，各節点の親・区間・種類を出力する．
      dfs(auto dfs, const suisen::PermutationTree& cur, int par)（solve 内） → void
        親番号 par を伴って節点 cur をたどり，出力する節点情報を記録する．

    suisen::PermutationTree
      PermutationTree()  既定の初期状態を作る．
      PermutationTree(const vector<int>& p)  順列または指定された区間から分解木の節点を作る．
      length() → int  区間の長さ．
      begin_index() → int  区間内の最小添字．
      end_index() → int  区間の右端（含まない）．
      min_index() → int  区間内の最小添字．
      max_index() → int  区間内の最大添字．
      get_index_range() → pair<int, int>  添字の半開区間．
      get_index_range_closed() → pair<int, int>  添字の閉区間．
      begin_value() → int  区間内の最小値．
      end_value() → int  区間の最大値に 1 を足した値．
      min_value() → int  区間内の最小値．
      max_value() → int  区間内の最大値．
      get_value_range() → pair<int, int>  値の半開区間．
      get_value_range_closed() → pair<int, int>  値の閉区間．
      is_join_node() → bool  隣接する子の連結も共通区間になる節点か．
      dfs(auto dfs, const PermutationTree& u, size_t d)（operator<< 内） → void  u 以下を再帰的に処理する．
      PermutationTree(int len, int il, int vl)  順列または指定された区間から分解木の節点を作る．
      left_strong_intervals(const vector<int>& p) → vector<vector<int>>  順列 p の強区間の境界候補を端点別に集めた表．
      erase(list_node_pointer node)（left_strong_intervals 内） → list_node_pointer  node を連結リストから外す．
      pop_tail()（left_strong_intervals 内） → void  末尾の候補を外す．
      rec_update(auto rec_update, minmax_stack& vals, list_node_pointer nr, auto comp)（left_strong_intervals 内） → bool
        候補の境界と分割点を再帰的に更新する．
      splitter_num(list_node_pointer node)（left_strong_intervals 内） → auto  node の分割点の数．
      right_strong_intervals(vector<int> p) → vector<vector<int>>  順列 p の強区間の境界候補を端点別に集めた表．
      connectable(const pair<int, int>& p, const pair<int, int>& q) → bool  隣り合う区間 p,q を結合できるか．
      build(const vector<int>& p) → PermutationTree  順列 p に対応する共通区間分解木．
      operator<<(ostream& out, const PermutationTree& t) → ostream&  値を出力して出力ストリームを返す．

    suisen::PermutationTree::DoublyLinkedList
      DoublyLinkedList(int idx)  添字 idx を持つリスト節点を作る．
*/

#include <bits/stdc++.h>

#include <iostream>
#include <tuple>

// suisen/library/datastructure/permutation_tree.hpp
#ifndef SUISEN_PERMUTATION_TREE
#define SUISEN_PERMUTATION_TREE

#include <algorithm>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

namespace suisen {
    struct PermutationTree : std::vector<PermutationTree> {
        using base_type = std::vector<PermutationTree>;

        PermutationTree() : PermutationTree(0, 0, 0) {}

        PermutationTree(const std::vector<int>& p) : PermutationTree(build(p)) {}

        int length() const { return len; }

        int begin_index() const { return il; }
        int end_index() const { return il + len; }
        int min_index() const { return begin_index(); }
        int max_index() const { return end_index() - 1; }
        std::pair<int, int> get_index_range() const { return { begin_index(), end_index() }; }
        std::pair<int, int> get_index_range_closed() const { return { min_index(), max_index() }; }

        int begin_value() const { return vl; }
        int end_value() const { return vl + len; }
        int min_value() const { return begin_value(); }
        int max_value() const { return end_value() - 1; }
        std::pair<int, int> get_value_range() const { return { begin_value(), end_value() }; }
        std::pair<int, int> get_value_range_closed() const { return { min_value(), max_value() }; }

        bool is_join_node() const { return _is_join_node; }

        friend std::ostream& operator<<(std::ostream& out, const PermutationTree& t) {
            std::vector<std::string> lines;
            auto dfs = [&](auto dfs, const PermutationTree& u, std::size_t d) -> void {
                if (d >= lines.size()) lines.emplace_back(t.length(), ' ');
                if (u.length() == 1) {
                    lines[d][u.min_index()] = '|';
                } else {
                    if (u.is_join_node()) {
                        lines[d][u.min_index()] = '[';
                        lines[d][u.max_index()] = ']';
                    } else {
                        lines[d][u.min_index()] = '{';
                        lines[d][u.max_index()] = '}';
                    }
                }
                for (const auto& ch : u) dfs(dfs, ch, d + 1);
            };
            dfs(dfs, t, 0);
            for (const auto& line : lines) out << line << '\n';
            return out;
        }

    private:
        int len;
        int il, vl;
        bool _is_join_node;

        PermutationTree(int len, int il, int vl) : base_type(), len(len), il(il), vl(vl), _is_join_node(true) {}

        static std::vector<std::vector<int>> left_strong_intervals(const std::vector<int>& p) {
            const int n = p.size();

            struct DoublyLinkedList {
                using list_node_pointer = DoublyLinkedList*;
                int idx, delta, max_idx, min_idx;
                list_node_pointer prv = nullptr, nxt = nullptr;
                DoublyLinkedList(int idx) : idx(idx) {}
            };
            using list_node_pointer = DoublyLinkedList::list_node_pointer;
            list_node_pointer tail = nullptr;

            using minmax_stack = std::vector<std::pair<int, list_node_pointer>>;
            minmax_stack max_val, min_val;

            auto erase = [&](list_node_pointer node) -> list_node_pointer {
                list_node_pointer nxt = node->nxt, prv = node->prv;
                if (list_node_pointer& nl = max_val[node->max_idx].second; node == nl) nl = nxt and nxt->max_idx == node->max_idx ? nxt : nullptr;
                if (list_node_pointer& nl = min_val[node->min_idx].second; node == nl) nl = nxt and nxt->min_idx == node->min_idx ? nxt : nullptr;
                if (nxt) nxt->prv = prv, nxt->delta += node->delta;
                if (prv) prv->nxt = nxt;
                delete node;
                return nxt;
            };
            auto pop_tail = [&] { erase(std::exchange(tail, tail->prv)); };

            std::vector<std::vector<int>> select(n);
            for (int i = 0, pl = n; i < n; ++i) {
                while (tail and tail->idx > pl) pop_tail();
                list_node_pointer new_node = new DoublyLinkedList(i);
                auto rec_update = [&](auto rec_update, minmax_stack& vals, list_node_pointer nr, auto comp) -> bool {
                    if (vals.empty()) return false;
                    auto [val, nl] = vals.back();
                    if (comp(val, p[i])) return false;
                    vals.pop_back();
                    if (not nl) nl = nr;
                    if (not rec_update(rec_update, vals, nl, comp)) {
                        list_node_pointer new_tail = nullptr;
                        if (nl) {
                            new_tail = nl->prv;
                            nl->delta -= std::abs(val - p[i]);
                            while (nl != nr and nl->delta < 0) nl = erase(nl);
                            if (nl == nr) {
                                nl = new_node;
                            } else {
                                new_tail = nr ? nr->prv : tail;
                            }
                        } else {
                            nl = new_node;
                            new_tail = nr ? nr->prv : tail;
                        }
                        for (list_node_pointer cur = nr; cur;) cur = erase(cur);
                        vals.emplace_back(p[i], nl);
                        tail = new_tail;
                    }
                    return true;
                };
                if (not rec_update(rec_update, max_val, nullptr, std::greater<int>())) max_val.emplace_back(p[i], new_node);
                if (not rec_update(rec_update, min_val, nullptr, std::less<int>()))    min_val.emplace_back(p[i], new_node);
                new_node->max_idx = max_val.size() - 1;
                new_node->min_idx = min_val.size() - 1;

                auto splitter_num = [&](list_node_pointer node) {
                    return (max_val[node->max_idx].first - min_val[node->min_idx].first) - (i - node->idx);
                };

                if (tail) {
                    new_node->prv = tail;
                    tail->nxt = new_node;
                    new_node->delta = splitter_num(tail);
                } else {
                    new_node->delta = std::numeric_limits<int>::max() / 2;
                }
                tail = new_node;
                if (list_node_pointer& nl = min_val.back().second; not nl) nl = tail;
                if (list_node_pointer& nl = max_val.back().second; not nl) nl = tail;

                for (list_node_pointer cur = tail; cur and splitter_num(cur) == 0; cur = cur->prv) {
                    select[i].push_back(cur->idx);
                }
                pl = select[i].back();
            }
            while (tail) pop_tail();

            return select;
        }

        static std::vector<std::vector<int>> right_strong_intervals(std::vector<int> p) {
            const int n = p.size();
            std::reverse(p.begin(), p.end());
            std::vector<std::vector<int>> res(n);
            auto tmp = left_strong_intervals(p);
            for (int r = 0; r < n; ++r) for (int l : tmp[r]) res[n - l - 1].push_back(n - r - 1);
            return res;
        }

        static bool connectable(const std::pair<int, int>& p, const std::pair<int, int>& q) {
            return std::max(p.second, q.second) - std::min(p.first, q.first) == (p.second - p.first) + (q.second - q.first);
        }

        static PermutationTree build(const std::vector<int>& p) {
            const int n = p.size();
            std::vector<std::vector<int>> sel_l = left_strong_intervals(p);
            std::vector<std::vector<int>> sel_r = right_strong_intervals(p);

            std::vector<PermutationTree> ch;
            ch.reserve(n);

            // strong intervals are enumerated in post order of dfs.
            for (int r = 0; r < n; ++r) {
                // iterate on the intersection of sel_l[r] and sel_r[r]
                for (auto it1 = sel_l[r].cbegin(), end1 = sel_l[r].cend(), it2 = sel_r[r].cbegin(), end2 = sel_r[r].cend(); ; ++it1, ++it2) {
                    while (it1 != end1 and it2 != end2 and *it1 != *it2) ++(*it1 > *it2 ? it1 : it2);
                    if (it1 == end1 or it2 == end2) break;
                    const int l = *it1;
                    if (l == r) { // leaf
                        ch.push_back(PermutationTree(1, l, p[l]));
                        continue;
                    }
                    int vl = std::numeric_limits<int>::max();
                    auto it = ch.end();
                    while ((--it)->il != l) vl = std::min(vl, it->vl);
                    PermutationTree t(r - l + 1, l, std::min(vl, it->vl));
                    t.resize(ch.end() - it);
                    std::move(it, ch.end(), t.begin());
                    t._is_join_node = connectable(t[0].get_value_range(), t[1].get_value_range());
                    ch.erase(it, ch.end());
                    ch.push_back(std::move(t));
                }
            }
            return std::move(ch.back());
        }
    };
} // namespace suisen

#endif // SUISEN_PERMUTATION_TREE

void solve(std::vector<int> p) {
    std::vector<std::tuple<int, int, int, bool>> nodes;
    auto dfs = [&](auto dfs, const suisen::PermutationTree& cur, int par) -> void {
        auto [l, r] = cur.get_index_range_closed();
        const int new_node = nodes.size();
        nodes.emplace_back(par, l, r, cur.is_join_node());
        for (const suisen::PermutationTree& ch : cur) {
            dfs(dfs, ch, new_node);
        }
    };
    suisen::PermutationTree t{ p };
    dfs(dfs, t, -1);

    std::cout << nodes.size() << '\n';
    for (const auto& [par, l, r, is_join_node] : nodes) {
        std::cout << par << ' ' << l << ' ' << r << ' ' << (is_join_node ? "linear" : "prime") << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<int> p(n);
    for (auto& e : p) std::cin >> e;

    solve(p);
    return 0;
}
