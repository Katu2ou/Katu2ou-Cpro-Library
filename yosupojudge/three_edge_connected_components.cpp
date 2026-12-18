/*
  <Three-Edge-Connected Components>
    無向グラフを 3 辺連結成分に分解する．
    DFS で後退辺を追跡し，同じ成分に属すると分かった頂点を併合する．

    [利用方法]
    three_edge_connected_component_decomposition(g) は各成分の頂点番号を配列の配列で返す．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/graph/three_edge_connected_components/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/three_edge_connected_components

    [関数の引数と返り値]
      main() → int  三辺連結成分ごとの頂点列を出力する．正常終了時は 0．
      three_edge_connected_component_decomposition(const vector<vector<usize>> g) → vector<vector<usize>>
        無向グラフ g の三辺連結成分ごとの頂点列．
      absorb(const usize v, const usize w)（three_edge_connected_component_decomposition 内） → void
        w 側を v に吸収し成分をまとめる．
      dfs(const usize v, usize p)（three_edge_connected_component_decomposition 内） → void
        親 p から v を訪問し後退辺と成分の情報を更新する．

    union_enumerate
      union_enumerate()  既定の初期状態を作る．
      union_enumerate(const usize size)  指定した個数の要素をそれぞれ独立な集合にする．
      size() → usize  要素数．
      enumerate(const usize x) → vector<usize>  x と同じ集合の要素列．
      get_all() → vector<vector<usize>>  集合ごとにまとめた要素列．
      unite(const usize x, const usize y) → void  x,y の属する集合を統合する．
*/

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdio>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

using usize = std::size_t;

class union_enumerate {
    std::vector<usize> next;

   public:
    union_enumerate() = default;
    union_enumerate(const usize size) : next(size) {
        std::iota(next.begin(), next.end(), static_cast<usize>(0));
    }

    usize size() const { return next.size(); }

    std::vector<usize> enumerate(const usize x) const {
        assert(x < size());

        std::vector<usize> ret;
        usize y = x;
        do {
            ret.push_back(y);
            y = next[y];
        } while (y != x);
        return ret;
    }

    std::vector<std::vector<usize>> get_all() const {
        const usize n = size();
        std::vector<std::vector<usize>> res;
        std::vector<bool> visited(n, false);
        for (usize i = 0; i != n; i += 1) {
            if (!visited[i]) {
                const std::vector<usize> list = enumerate(i);
                for (const usize j : list) visited[j] = true;
                res.push_back(list);
            }
        }
        return res;
    }

    void unite(const usize x, const usize y) {
        assert(x < size());
        assert(y < size());

        std::swap(next[x], next[y]);
    }
};

std::vector<std::vector<usize>> three_edge_connected_component_decomposition(
    const std::vector<std::vector<usize>> g) {
    const usize n = g.size();
    std::vector<usize> in(n);
    std::vector<usize> out(n);
    std::vector<usize> low(n, n);
    std::vector<usize> deg(n, 0);
    std::vector<usize> path(n, n);
    std::vector<bool> visited(n, false);
    union_enumerate tcc(n);

    const auto absorb = [&](const usize v, const usize w) -> void {
        tcc.unite(v, w);
        deg[v] += deg[w];
    };

    usize count = 0;

    const std::function<void(usize, usize)> dfs = [&](const usize v, usize p) -> void {
        visited[v] = true;
        in[v] = count;
        count += 1;

        for (usize w : g[v]) {
            if (w == v) continue;
            if (w == p) {
                p = n;
                continue;
            }
            if (visited[w]) {
                if (in[w] < in[v]) {
                    deg[v] += 1;
                    low[v] = std::min(low[v], in[w]);
                } else {
                    deg[v] -= 1;
                    usize u = path[v];
                    while (u != n && in[u] <= in[w] && in[w] < out[u]) {
                        absorb(v, u);
                        u = path[u];
                    }
                    path[v] = u;
                }
                continue;
            }
            dfs(w, v);
            if (path[w] == n && deg[w] <= 1) {
                deg[v] += deg[w];
                low[v] = std::min(low[v], low[w]);
                continue;
            } else if (deg[w] == 0) {
                w = path[w];
            }
            if (low[w] < low[v]) {
                low[v] = low[w];
                std::swap(w, path[v]);
            }
            while (w != n) {
                absorb(v, w);
                w = path[w];
            }
        }

        out[v] = count;
    };

    for (usize i = 0; i != n; i += 1) {
        if (!visited[i]) dfs(i, n);
    }

    return tcc.get_all();
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    std::vector<std::vector<usize>> g(n);
    for (int i = 0; i != m; i += 1) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    const auto ans = three_edge_connected_component_decomposition(g);
    printf("%d\n", static_cast<int>(ans.size()));
    for (const auto &l : ans) {
        printf("%d", static_cast<int>(l.size()));
        for (const auto e : l) printf(" %d", static_cast<int>(e));
        printf("\n");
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
