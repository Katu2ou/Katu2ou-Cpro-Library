/*
  <Minimum Diameter Spanning Tree>
    非負重み付き無向グラフの全域木のうち，直径が最小のものを求める．
    各頂点からの距離を計算し，辺上の点を含めて中心を探索した後に木を復元する．

    [利用方法]
    mdst(n,g) は最小直径と端点対の配列を返す．並行辺は最小重みの辺番号へ対応付ける．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/graph/minimum_diameter_spanning_tree/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree

    [関数の引数と返り値]
      main() → signed  最小直径とそれを達成する全域木の辺番号を出力する．正常終了時は 0．
      sssp(u32 n, u32 s, const vec<vec<edge>>& g) → vec<pair<u64, u32>>
        頂点 s からの最短距離と復元情報を各頂点について並べた列．
      apsp(u32 n, const vec<vec<edge>>& g) → vec<vec<u64>>  グラフ g の全頂点対の最短距離行列．
      mdst(u32 n, vec<vec<edge>> g) → pair<u64, vec<edge>>  (最小の直径, それを達成する全域木の辺列)．

    SSSPNode
      SSSPNode(u32 _x, u32 _y, u64 _d)  最短路の候補の端点と距離を保持する．
      operator<(const SSSPNode& t) → bool  左右の値を比較した真偽値．
*/

#include <iostream>
#include <cstdio>
#include <vector>
#include <cstring>
#include <algorithm>
#include <queue>
#include <map>
using namespace std;

using i32 = int;
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;

template <typename T>
using vec = vector<T>;
using edge = pair<u32, u32>;

struct SSSPNode {
    u32 x, y;
    u64 d;
    SSSPNode(u32 _x, u32 _y, u64 _d) : x(_x), y(_y), d(_d) {}
    bool operator<(const SSSPNode &t) const {
        // To maintain stability.
        if (d == t.d) return x == t.x ? y < t.y : x < t.x;
        return d > t.d;
    }
};

vec<pair<u64, u32>> sssp(u32 n, u32 s, const vec<vec<edge>> &g) {
    vec<pair<u64, u32>> res(n, {1e18, s});
    vec<bool> vis(n);
    static priority_queue<SSSPNode> pq;
    pq.emplace(s, s, 0);
    while (!pq.empty()) {
        auto [x, y, d] = pq.top();
        pq.pop();
        if (vis[x]) continue;
        vis[x] = true;
        res[x] = {d, y};
        for (auto [v, w] : g[x])
            if (!vis[v]) {
                pq.emplace(v, x, d + w);
            }
    }
    return res;
}

vec<vec<u64>> apsp(u32 n, const vec<vec<edge>> &g) {
    vec<vec<u64>> res(n, vec<u64>(n));
    for (u32 i = 0; i < n; i++) {
        auto dis(sssp(n, i, g));
        for (u32 j = 0; j < n; j++) res[i][j] = dis[j].first;
    }
    return res;
}

pair<u64, vec<edge>> mdst(u32 n, vec<vec<edge>> g) {
    for (u32 i = 0; i < n; i++) {
        for (auto &[_, w] : g[i]) w *= 2;
    }
    auto dis(apsp(n, g));
    vec<vec<u32>> rnk(n, vec<u32>(n));
    u64 ansp = 1e18;
    u32 srcp = 0;
    for (u32 i = 0; i < n; i++) {
        for (u32 j = 0; j < n; j++) rnk[i][j] = j;
        // Use stable sort to avoid different performance in different platform
        // or it will cause different hash value.
        stable_sort(rnk[i].begin(), rnk[i].end(),
                    [i, &dis](u32 a, u32 b) { return dis[i][a] > dis[i][b]; });
        u64 vi = dis[i][rnk[i][0]] * 2;
        if (ansp > vi) {
            ansp = vi;
            srcp = i;
        }
    }
    u64 anse = 1e18;
    u32 srcu = 0, srcv = 0, disu = 0, disv = 0;
    for (u32 u = 0; u < n; u++) {
        for (auto [v, w] : g[u])
            if (v > u) {
                u32 y = rnk[u][0];
                for (u32 x : rnk[u]) {
                    // >= and > are both OK.
                    // Because when dis[v][x] == dis[v][y], best abs center
                    // is at a vertice instead of an edge.
                    if (dis[v][x] > dis[v][y]) {
                        u64 dn = dis[v][y] + dis[u][x] + w;
                        if (dn < anse) {
                            anse = dn;
                            srcu = u, srcv = v;
                            disu = dn / 2 - dis[u][x];
                            disv = w - disu;
                        }
                        y = x;
                    }
                }
            }
    }
    u64 ans, core;
    if (anse < ansp) {
        ans = anse;
        core = n;
        g.emplace_back();
        g.back().emplace_back(srcu, disu);
        g.back().emplace_back(srcv, disv);
    } else
        ans = ansp, core = srcp;
    auto t(sssp(n + 1, core, g));
    vec<edge> scheme;
    if (anse < ansp) {
        for (u32 i = 0; i < n; i++) {
            if (i != srcu && i != srcv) {
                scheme.emplace_back(i, t[i].second);
            }
        }
        scheme.emplace_back(srcu, srcv);
    } else {
        for (u32 i = 0; i < n; i++)
            if (i != core) {
                scheme.emplace_back(i, t[i].second);
            }
    }
    return {ans / 2, (scheme)};
}

signed main() {
    u32 n, m;
    scanf("%u %u", &n, &m);
    vec<vec<edge>> g(n);
    vec<u32> c(m);
    map<edge, u32> id;
    for (u32 i = 0, u, v, w; i < m; i++) {
        scanf("%u %u %u", &u, &v, &w);
        edge nw = {min(u, v), max(u, v)};
        if (!id.count(nw) || c[id[nw]] > w) {
            id[nw] = i;
        }
        c[i] = w;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    auto [ans, sch] = mdst(n, std::move(g));
    printf("%llu\n", ans);
    for (auto [u, v] : sch) {
        printf("%u ", id[{min(u, v), max(u, v)}]);
    }
    printf("\n");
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
