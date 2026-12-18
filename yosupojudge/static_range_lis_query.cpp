/*
  <Static Range LIS Query>
    順列の半開区間における最長増加部分列の長さを求める．
    単位 Monge 行列の積を分割統治で構築し，ウェーブレット行列で点の個数を数える．

    [利用方法]
    noshi91::range_lis_query rlq(p) で構築し，rlq.query(l,r) で [l,r) の長さを返す．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/data_structure/static_range_lis_query/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/static_range_lis_query

    [関数の引数と返り値]
      main() → int  各区間の最長増加部分列の長さを出力する．正常終了時は 0．

    noshi91::range_lis_query_impl::wavelet_matrix_impl
      popcount(uint x) → int  x の 1 ビットの個数．

    noshi91::range_lis_query_impl::wavelet_matrix_impl::bit_vector::node_type
      node_type()  既定の初期状態を作る．

    noshi91::range_lis_query_impl::wavelet_matrix_impl::bit_vector
      bit_vector(const uint n)  指定したビット数の零列を作る．
      set(const uint i) → void  i 番目を 1 にする．
      build() → void  各ワードの累積個数を作る．
      rank(const uint i) → int  [0,i) の 1 の個数．
      one() → int  1 の総数．

    noshi91::range_lis_query_impl::wavelet_matrix_impl::wavelet_matrix
      test(const I x, const int k) → bool  x の第 k ビットが 1 か．
      wavelet_matrix(const int bit_length, vector<I> a)  列 a を bit_length ビットで表して値域ごとの検索表を作る．
      count_less_than(int l, int r, const ll key) → int  区間 [l,r) で key 未満の個数．

    noshi91::range_lis_query_impl
      inverse(const vi& p) → vi  順列 p の逆順列．
      unit_monge_dmul(const int n, iter stack, const iter a, const iter b) → void
        順列 a,b で表した単位 Monge 行列の積を作業領域 stack で求める．
      map(const int len, const auto f, const auto g)（unit_monge_dmul 内） → void
        対応表 f,g に沿って長さ len の添字を写す．
      split(const iter v, iter v_h, iter v_m)（unit_monge_dmul 内） → void  順列を部分問題の範囲へ分割する．
      right(d_itr& it)（unit_monge_dmul 内） → void  走査位置 it を指定方向に進める．
      up(d_itr& it)（unit_monge_dmul 内） → void  走査位置 it を指定方向に進める．
      subunit_monge_dmul(vi a, vi b) → vi  部分順列 a,b の表す行列積の部分順列．
      seaweed_doubling(const vi& p) → vi  順列 p の区間 LIS 長を数えるための対応列．
      is_permutation(const vi& p) → bool  p が順列か．
      convert(const vi& p) → wavelet_matrix  重複を考慮して列を順列へ変換したもの．

    noshi91::range_lis_query_impl::d_itr
      d_itr()  既定の初期状態を作る．

    noshi91::range_lis_query_impl::range_lis_query
      range_lis_query()  既定の初期状態を作る．
      range_lis_query(const vector<int>& p)  列 p の各区間の LIS 長を求めるための表を構築する．
      query(const int left, const int right) → int  [left,right) の最長増加部分列の長さ．
*/

/*

References

[1]   Tiskin, A. (2008).Semi-local string comparison: Algorithmic techniques
      and applications. Mathematics in Computer Science, 1(4), 571-603.

[2]   Claude, F., Navarro, G., & Ordónez, A. (2015). The wavelet matrix: An
      efficient wavelet tree for large alphabets. Information Systems, 47,
      15-32.

*/

// #pragma GCC target("popcnt")

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <utility>
#include <vector>

namespace noshi91 {

namespace range_lis_query_impl {

namespace wavelet_matrix_impl {

using uint = unsigned int;
using ll = long long;

static constexpr int w = CHAR_BIT * sizeof(uint);

int popcount(uint x) {
#ifdef __GNUC__
    return __builtin_popcount(x);
#else
    static_assert(w == 32, "");
    x -= x >> 1 & 0x55555555;
    x = (x & 0x33333333) + (x >> 2 & 0x33333333);
    x = x + (x >> 4) & 0x0F0F0F0F;
    return x * 0x01010101 >> 24 & 0x3F;
#endif
}

class bit_vector {
    class node_type {
       public:
        uint bit;
        int sum;

        node_type() : bit(0), sum(0) {}
    };

    std::vector<node_type> v;

   public:
    bit_vector(const uint n) : v(n / w + 1) {}

    void set(const uint i) {
        v[i / w].bit |= uint(1) << i;
        v[i / w].sum += 1;
    }

    void build() {
        for (int i = 1; i < int(v.size()); i++) {
            v[i].sum += v[i - 1].sum;
        }
    }

    int rank(const uint i) const {
        return v[i / w].sum - popcount(v[i / w].bit & ~uint(0) << i % w);
    }

    int one() const { return v.back().sum; }
};

class wavelet_matrix {
   private:
    template <class I>
    static bool test(const I x, const int k) {
        return (x & I(1) << k) != I(0);
    }

    std::vector<bit_vector> mat;

   public:
    template <class I>
    wavelet_matrix(const int bit_length, std::vector<I> a) : mat(bit_length, bit_vector(a.size())) {
        const int n = a.size();
        std::vector<I> a0;
        a0.reserve(n);
        for (int p = bit_length - 1; p >= 0; p--) {
            bit_vector &v = mat[p];
            auto itr = a.begin();
            for (int i = 0; i < n; i++) {
                if (test(a[i], p)) {
                    v.set(i);
                    *itr = a[i];
                    itr++;
                } else {
                    a0.push_back(a[i]);
                }
            }
            v.build();
            std::copy(a0.begin(), a0.end(), itr);
            a0.clear();
        }
    }

    int count_less_than(int l, int r, const ll key) const {
        int ret = r - l;
        for (int p = mat.size() - 1; p >= 0; p--) {
            const bit_vector &v = mat[p];
            const int rank_l = v.rank(l);
            const int rank_r = v.rank(r);
            if (test(key, p)) {
                l = rank_l;
                r = rank_r;
            } else {
                ret -= rank_r - rank_l;
                const int o = v.one();
                l += o - rank_l;
                r += o - rank_r;
            }
        }
        return ret - (r - l);
    }
};

}  // namespace wavelet_matrix_impl

using wavelet_matrix_impl::wavelet_matrix;

using vi = std::vector<int>;
using iter = typename vi::iterator;

static constexpr int none = -1;

vi inverse(const vi &p) {
    const int n = p.size();
    vi q(n, none);
    for (int i = 0; i < n; i++) {
        if (p[i] != none) {
            q[p[i]] = i;
        }
    }
    return q;
}

void unit_monge_dmul(const int n, iter stack, const iter a, const iter b) {
    if (n == 1) {
        stack[0] = 0;
        return;
    }
    const iter c_row = stack;
    stack += n;
    const iter c_col = stack;
    stack += n;

    const auto map = [=](const int len, const auto f, const auto g) {
        const iter a_h = stack + 0 * len;
        const iter a_m = stack + 1 * len;
        const iter b_h = stack + 2 * len;
        const iter b_m = stack + 3 * len;
        const auto split = [=](const iter v, iter v_h, iter v_m) {
            for (int i = 0; i < n; i++) {
                if (f(v[i])) {
                    *v_h = g(v[i]);
                    ++v_h;
                    *v_m = i;
                    ++v_m;
                }
            }
        };
        split(a, a_h, a_m);
        split(b, b_h, b_m);
        const iter c = stack + 4 * len;
        unit_monge_dmul(len, c, a_h, b_h);
        for (int i = 0; i < len; i++) {
            const int row = a_m[i];
            const int col = b_m[c[i]];
            c_row[row] = col;
            c_col[col] = row;
        }
    };
    const int mid = n / 2;
    map(mid, [mid](const int x) { return x < mid; }, [](const int x) { return x; });
    map(n - mid, [mid](const int x) { return x >= mid; }, [mid](const int x) { return x - mid; });

    class d_itr {
       public:
        int delta;
        int col;
        d_itr() : delta(0), col(0) {}
    };
    int row = n;
    const auto right = [&](d_itr &it) {
        if (b[it.col] < mid) {
            if (c_col[it.col] >= row) {
                it.delta += 1;
            }
        } else {
            if (c_col[it.col] < row) {
                it.delta += 1;
            }
        }
        it.col += 1;
    };
    const auto up = [&](d_itr &it) {
        if (a[row] < mid) {
            if (c_row[row] >= it.col) {
                it.delta -= 1;
            }
        } else {
            if (c_row[row] < it.col) {
                it.delta -= 1;
            }
        }
    };
    d_itr neg, pos;
    while (row != 0) {
        while (pos.col != n) {
            d_itr temp = pos;
            right(temp);
            if (temp.delta == 0) {
                pos = temp;
            } else {
                break;
            }
        }
        row -= 1;
        up(neg);
        up(pos);
        while (neg.delta != 0) {
            right(neg);
        }
        if (neg.col > pos.col) {
            c_row[row] = pos.col;
        }
    }
}

vi subunit_monge_dmul(vi a, vi b) {
    const int n = a.size();
    vi a_inv = inverse(a);
    vi b_inv = inverse(b);
    std::swap(b, b_inv);
    vi a_map, b_map;
    for (int i = n - 1; i >= 0; i--) {
        if (a[i] != none) {
            a_map.push_back(i);
            a[n - a_map.size()] = a[i];
        }
    }
    std::reverse(a_map.begin(), a_map.end());
    {
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (a_inv[i] == none) {
                a[cnt] = i;
                cnt += 1;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (b[i] != none) {
            b[b_map.size()] = b[i];
            b_map.push_back(i);
        }
    }
    {
        int cnt = b_map.size();
        for (int i = 0; i < n; i++) {
            if (b_inv[i] == none) {
                b[cnt] = i;
                cnt += 1;
            }
        }
    }
    vi c([](int n) {
        int ret = 0;
        while (n > 1) {
            ret += 2 * n;
            n = (n + 1) / 2;
            ret += 4 * n;
        }
        ret += 1;
        return ret;
    }(n));
    unit_monge_dmul(n, c.begin(), a.begin(), b.begin());

    vi c_pad(n, none);
    for (int i = 0; i < int(a_map.size()); i++) {
        const int t = c[n - a_map.size() + i];
        if (t < int(b_map.size())) {
            c_pad[a_map[i]] = b_map[t];
        }
    }
    return c_pad;
}

vi seaweed_doubling(const vi &p) {
    const int n = p.size();
    if (n == 1) {
        return vi({none});
    }
    const int mid = n / 2;
    vi lo, hi;
    vi lo_map, hi_map;
    for (int i = 0; i < n; i++) {
        const int e = p[i];
        if (e < mid) {
            lo.push_back(e);
            lo_map.push_back(i);
        } else {
            hi.push_back(e - mid);
            hi_map.push_back(i);
        }
    }
    lo = seaweed_doubling(lo);
    hi = seaweed_doubling(hi);
    vi lo_pad(n), hi_pad(n);
    std::iota(lo_pad.begin(), lo_pad.end(), 0);
    std::iota(hi_pad.begin(), hi_pad.end(), 0);
    for (int i = 0; i < mid; i++) {
        if (lo[i] == none) {
            lo_pad[lo_map[i]] = none;
        } else {
            lo_pad[lo_map[i]] = lo_map[lo[i]];
        }
    }
    for (int i = 0; mid + i < n; i++) {
        if (hi[i] == none) {
            hi_pad[hi_map[i]] = none;
        } else {
            hi_pad[hi_map[i]] = hi_map[hi[i]];
        }
    }
    return subunit_monge_dmul(std::move(lo_pad), std::move(hi_pad));
}

bool is_permutation(const vi &p) {
    const int n = p.size();
    std::vector<bool> used(n, false);
    for (const int e : p) {
        if (e < 0 || n <= e || used[e]) {
            return false;
        }
        used[e] = true;
    }
    return true;
}

wavelet_matrix convert(const vi &p) {
    assert(is_permutation(p));
    int n = p.size();
    vi row;
    if (n != 0) {
        row = seaweed_doubling(vi(p.begin(), p.end()));
    }
    for (int &e : row) {
        if (e == none) {
            e = n;
        }
    }
    int bit_length = 0;
    while (n > 0) {
        bit_length += 1;
        n /= 2;
    }
    return wavelet_matrix(bit_length, std::move(row));
}

class range_lis_query {
    int n;
    wavelet_matrix wm;

   public:
    range_lis_query() : range_lis_query(std::vector<int>()) {}
    explicit range_lis_query(const std::vector<int> &p) : n(p.size()), wm(convert(p)) {}

    int query(const int left, const int right) const {
        assert(0 <= left && left <= right && right <= n);
        return (right - left) - wm.count_less_than(left, n, right);
    }
};

}  // namespace range_lis_query_impl

using range_lis_query_impl::range_lis_query;

}  // namespace noshi91

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, Q;
    std::cin >> N >> Q;
    std::vector<int> P(N);
    for (int &p : P) {
        std::cin >> p;
    }

    const noshi91::range_lis_query rlq(P);

    for (int i = 0; i < Q; i++) {
        int l, r;
        std::cin >> l >> r;
        std::cout << rlq.query(l, r) << "\n";
    }

    return 0;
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
