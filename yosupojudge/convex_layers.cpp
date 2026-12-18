/*
  <Convex Layers>
    相異なる格子点の凸包の境界を繰り返し取り除き，各点が除かれた層を求める．
    左右の凸包を削除可能な木で管理し，同じ層の点をまとめて削除する．時間 O(N log²N)．

    [利用方法]
    convex_layers(p) は入力順に層番号を返す．最外周を 1 とし，辺上の点もその層に含める．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    Point と det を既存ライブラリに合わせ，層ごとの一括削除に変更した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/geo/convex_layers/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    使用ライブラリ  geometry/geometry-integer.cpp
    https://judge.yosupo.jp/problem/convex_layers

    [関数の引数と返り値]
      main() → int  各点が属する凸包の層番号を出力する．正常終了時は 0．
      dot(const Point& a, const Point& b) → i64  2 ベクトルの内積．
      cross(const Point& a, const Point& b) → i64  2 ベクトルの外積の符号付き成分．
      det(const Point& a, const Point& b, const Point& c) → i64  (b−a) と (c−a) の外積．正なら反時計回り．
      convex_layers(const vector<Point>& p) → vector<int>  各点が外側から何層目の凸包で除かれるかを表す列．

    Point
      operator== / operator<(const Point& o) → bool  左右の値を比較した真偽値．

    Line
      Line()  既定の初期状態を作る．
      Line(Point a, Point b)  傾きと切片から一次関数を作る．

    LeftHull
      isleaf(int w) → bool  節点 w が葉か．
      pull(int w) → void  w の左右の凸包を結ぶ橋を更新する．
      build(int w, int L, int R) → void  [L,R) の点を使って節点 w 以下を構築する．
      erase(int w, const int* first, const int* last) → int  指定した点を除き凸包を更新する．再帰版は更新後の根を返す．
      get_hull(int w, int l, int r, vector<int>& res) → void
        現在の凸包上の点番号列．再帰版は指定範囲を res に書き足す．
      LeftHull(const vector<Point>& ps)  点列 ps から削除可能な凸包を構築する．
      get_hull() → vector<int>  現在の凸包上の点番号列．再帰版は指定範囲を res に書き足す．
      erase(const vector<int>& ids) → void  指定した点を除き凸包を更新する．再帰版は更新後の根を返す．
*/

// Computes convex layers by repeatedly removing convex hull
//"segment tree"-style implementation of online decremental dynamic convex hull
// Based on paper "Maintenance of configurations in the plane" by Overmars and van Leeuwen, with
// some modifications This implementation only supports efficient (O(log^2n)) deletion of points,
// which is enough to compute nested convex hulls in O(nlog^2n). This problem can also be solved in
// O(nlogn)

// Assumes all points are distinct
// Assumes coordinates are at most 10^6
// Can handle 200000 points in a few seconds.

#include <cstdio>
#include <vector>
#include <map>
#include <stdint.h>
#include <algorithm>
#include <cassert>
#include <set>

using i64 = long long;

struct Point {
    i64 x, y;

    bool operator==(const Point &o) const noexcept { return x == o.x && y == o.y; }

    bool operator<(const Point &o) const noexcept { return x != o.x ? x < o.x : y < o.y; }
};

struct Line {
    Point a, b;

    Line() = default;

    Line(Point a, Point b) : a(a), b(b) {}
};

i64 dot(const Point &a, const Point &b) {
    return a.x * b.x + a.y * b.y;
}

i64 cross(const Point &a, const Point &b) {
    return a.x * b.y - a.y * b.x;
}

i64 det(const Point &a, const Point &b, const Point &c) noexcept {
    return cross(Point{b.x - a.x, b.y - a.y}, Point{c.x - a.x, c.y - a.y});
}

class LeftHull {
    std::vector<Point> ps;
    struct Node {
        int bl, br;
        int L, R;
        int lchd, rchd;
    };
    std::vector<Node> nodes;
    int root;
    bool isleaf(int w) { return nodes[w].lchd == -1 && nodes[w].rchd == -1; }
    void pull(int w) {
        assert(!isleaf(w));
        int l = nodes[w].lchd, r = nodes[w].rchd;
        int64_t split_y = ps[nodes[r].L].y;
        while (!isleaf(l) || !isleaf(r)) {
            int a = nodes[l].bl, b = nodes[l].br, c = nodes[r].bl, d = nodes[r].br;
            if (a != b && det(ps[a], ps[b], ps[c]) > 0) {
                l = nodes[l].lchd;
            } else if (c != d && det(ps[b], ps[c], ps[d]) > 0) {
                r = nodes[r].rchd;
            } else if (a == b) {
                r = nodes[r].lchd;
            } else if (c == d) {
                l = nodes[l].rchd;
            } else {
                int64_t s1 = det(ps[a], ps[b], ps[c]);
                int64_t s2 = det(ps[b], ps[a], ps[d]);
                assert(s1 + s2 >= 0);
                if (s1 + s2 == 0 || (__int128)s1 * ps[d].y + (__int128)s2 * ps[c].y <
                                        (__int128)split_y * (s1 + s2)) {
                    l = nodes[l].rchd;
                } else {
                    r = nodes[r].lchd;
                }
            }
        }
        nodes[w].bl = nodes[l].L;
        nodes[w].br = nodes[r].L;
    }
    void build(int w, int L, int R) {
        nodes[w].L = L;
        nodes[w].R = R;
        if (R - L == 1) {
            nodes[w].lchd = nodes[w].rchd = -1;
            nodes[w].bl = nodes[w].br = L;
        } else {
            int M = (L + R) / 2;
            nodes[w].lchd = w + 1;
            nodes[w].rchd = w + 2 * (M - L);
            build(nodes[w].lchd, L, M);
            build(nodes[w].rchd, M, R);
            pull(w);
        }
    }

    // 削除対象はソート済み．共通の祖先の橋を 1 層につき 1 度だけ計算し直す．
    int erase(int w, const int *first, const int *last) {
        if (first == last) return w;
        if (isleaf(w)) return -1;
        auto &u = nodes[w];
        const int *mid = std::lower_bound(first, last, nodes[u.rchd].L);
        u.lchd = erase(u.lchd, first, mid);
        u.rchd = erase(u.rchd, mid, last);
        if (u.lchd < 0) return u.rchd;
        if (u.rchd < 0) return u.lchd;
        pull(w);
        return w;
    }
    // only works for whole hull
    void get_hull(int w, int l, int r, std::vector<int> &res) {
        if (isleaf(w)) {
            res.push_back(nodes[w].L);
        } else if (r <= nodes[w].bl) {
            get_hull(nodes[w].lchd, l, r, res);
        } else if (l >= nodes[w].br) {
            get_hull(nodes[w].rchd, l, r, res);
        } else {
            assert(l <= nodes[w].bl && nodes[w].br <= r);
            get_hull(nodes[w].lchd, l, nodes[w].bl, res);
            get_hull(nodes[w].rchd, nodes[w].br, r, res);
        }
    }

   public:
    LeftHull(const std::vector<Point> &ps) : ps(ps), nodes(ps.size() * 2), root(0) {
        build(0, 0, ps.size());
    }
    std::vector<int> get_hull() {
        if (root == -1) return {};
        std::vector<int> res;
        get_hull(root, 0, ps.size() - 1, res);
        return res;
    }

    void erase(const std::vector<int> &ids) {
        if (!ids.empty()) root = erase(root, ids.data(), ids.data() + ids.size());
    }
};
std::vector<int> convex_layers(const std::vector<Point> &p) {
    int n = p.size();
    if (!n) return {};
    std::vector<int> id(n), ans(n);
    for (int i = 0; i < n; ++i) id[i] = i;
    std::sort(id.begin(), id.end(),
              [&](int a, int b) { return p[a].y != p[b].y ? p[a].y < p[b].y : p[a].x < p[b].x; });
    std::vector<Point> l(n), r(n);
    for (int i = 0; i < n; i++) {
        auto a = p[id[i]];
        l[i] = a;
        r[n - 1 - i] = {-a.x, -a.y};
    }
    LeftHull left(l), right(r);
    for (int layer = 1, remaining = n; remaining; layer++) {
        auto h = left.get_hull();
        for (int i : right.get_hull()) h.push_back(n - 1 - i);
        std::sort(h.begin(), h.end());
        h.erase(std::unique(h.begin(), h.end()), h.end());
        for (int v : h) ans[id[v]] = layer;
        remaining -= h.size();
        left.erase(h);
        std::reverse(h.begin(), h.end());
        for (auto &i : h) i = n - 1 - i;
        right.erase(h);
    }
    return ans;
}
int main() {
    int n;
    scanf("%d", &n);
    std::vector<Point> p(n);
    for (auto &v : p) {
        int x, y;
        scanf("%d%d", &x, &y);
        v = {x, y};
    }
    for (int layer : convex_layers(p)) printf("%d\n", layer);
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
