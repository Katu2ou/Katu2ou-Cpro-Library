/*
  <Directed MST>
    根から全頂点に到達できる重み付き有向グラフで，最小全域有向木を求める．
    各頂点の最小入辺を採用し，閉路の縮約と入辺コストの補正を併合可能なヒープで管理する．

    [利用方法]
    directedMST(g,s) が返す cost が最小コスト，根以外の res[v].from が親．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/graph/directedmst/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/directedmst

    [関数の引数と返り値]
      main() → int  最小全域有向木の重みと親の列を出力する．正常終了時は 0．
      TEN(int n) → ll  10 の n 乗．
      directedMST(VV<E> g, int r) → DirectedMSTInfo  頂点 r を根とする g の最小全域有向木の情報．
      root(int i)（directedMST 内） → auto  縮約後に頂点 i が属する集合の代表．
      mark(int p)（directedMST 内） → void  採用した入辺の復元用に経路を印付けする．

    PairingHeapAllAdd::Node
      Node(E _e)  引数を節点の初期データにし，子のない状態から始める．

    PairingHeapAllAdd
      PairingHeapAllAdd()  既定の初期状態を作る．
      PairingHeapAllAdd(V<E> e)  要素 e を格納したヒープを作る．
      merge(NP x, NP y) → NP  ヒープ x,y を併合した根．
      front() → E  補正後の先頭の辺．
      removeFront() → void  最小の辺を取り除く．
      meld(PairingHeapAllAdd& r) → void  ヒープ r を自身に併合する．
      offset() → ll&  全要素への一括加算量への参照．

    DirectedMSTInfo
      DirectedMSTInfo(size_t n)  n 頂点の有向木の結果を格納する領域を用意する．
*/

#include <cassert>
#include <iostream>
#include <memory>
#include <tuple>
#include <vector>

using namespace std;
using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;
constexpr ll TEN(int n) {
    return (n == 0) ? 1 : 10 * TEN(n - 1);
}
template <class T>
using V = vector<T>;
template <class T>
using VV = V<V<T>>;

struct E {
    int from, to;
    ll dist;
};

struct PairingHeapAllAdd {
    struct Node;
    using NP = shared_ptr<Node>;
    struct Node {
        E e;
        ll offset = 0;
        NP head = nullptr, next = nullptr;
        Node(E _e) : e(_e) {}
    };
    NP n = nullptr;
    size_t length = 0;
    PairingHeapAllAdd() {}
    PairingHeapAllAdd(V<E> e) {
        length = e.size();
        for (auto d : e) {
            n = merge(n, NP(new Node(d)));
        }
    }

    NP merge(NP x, NP y) {
        if (!x) return y;
        if (!y) return x;
        if (x->e.dist + x->offset > y->e.dist + y->offset) swap(x, y);
        y->offset -= x->offset;
        y->next = x->head;
        x->head = y;
        return x;
    }
    E front() { return n->e; }
    void removeFront() {
        assert(n);
        assert(length > 0);
        length--;
        NP x;
        NP s = n->head;
        while (s) {
            NP a, b;
            a = s;
            s = s->next;
            a->next = nullptr;
            a->offset += n->offset;
            if (s) {
                b = s;
                s = s->next;
                b->next = nullptr;
                b->offset += n->offset;
            }
            a = merge(a, b);
            assert(a);
            if (!x)
                x = a;
            else {
                a->next = x->next;
                x->next = a;
            }
        }
        n = nullptr;
        while (x) {
            NP a = x;
            x = x->next;
            n = merge(a, n);
        }
    }
    void meld(PairingHeapAllAdd& r) {
        length += r.length;
        n = merge(n, r.n);
        r.n = nullptr;
    }
    ll& offset() { return n->offset; }
};

/**
Information of directed mst
*/
struct DirectedMSTInfo {
    ll cost;   /// mst cost
    V<E> res;  /// edge list
    DirectedMSTInfo(size_t n) {
        cost = 0;
        res = V<E>(n);
    }
};

/// calc directed mst
DirectedMSTInfo directedMST(VV<E> g, int r) {
    int n = int(g.size());
    VV<E> rg(n);
    for (int i = 0; i < n; i++) {
        for (auto e : g[i]) {
            rg[e.to].push_back(e);
        }
    }
    V<PairingHeapAllAdd> heap;
    for (int i = 0; i < n; i++) {
        heap.emplace_back(rg[i]);
    }
    heap.resize(2 * n);

    // union find
    V<int> tr(2 * n, -1);
    V<int> uf(2 * n, -1);
    auto root = [&](int i) {
        V<int> st;
        while (uf[i] != -1) {
            st.push_back(i);
            i = uf[i];
        }
        for (int j : st) {
            uf[j] = i;
        }
        return i;
    };

    V<int> used(2 * n);
    V<E> res(2 * n);
    int c = 1, pc = int(n);
    used[r] = 1;
    auto mark = [&](int p) {
        c++;
        while (used[p] == 0 || used[p] == c) {
            if (used[p] == c) {
                // compress
                int np = pc++;
                int q = p;
                do {
                    heap[q].offset() -= res[q].dist + heap[q].offset();
                    heap[np].meld(heap[q]);
                    tr[q] = uf[q] = np;
                    q = root(res[q].from);
                } while (q != np);
                p = np;
            }
            assert(used[p] == 0);
            used[p] = c;

            assert(root(p) == p);
            while (heap[p].length && root(heap[p].front().from) == p) {
                heap[p].removeFront();
            }
            assert(heap[p].length);
            E mi = heap[p].front();
            res[p] = mi;
            p = root(mi.from);
        }
    };
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        mark(i);
    }

    auto info = DirectedMSTInfo(n);
    V<bool> vis(pc);
    for (int i = pc - 1; i >= 0; i--) {
        if (i == r) continue;
        if (vis[i]) continue;
        int f = res[i].to;
        while (f != -1 && !vis[f]) {
            vis[f] = true;
            f = tr[f];
        }
        info.cost += res[i].dist;
        info.res[res[i].to] = res[i];
    }
    return info;
}

int main() {
    int n, m, s;
    scanf("%d %d %d", &n, &m, &s);

    VV<E> g(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        ll c;
        scanf("%d %d %lld", &a, &b, &c);
        g[a].push_back({a, b, c});
    }

    auto res = directedMST(g, s);

    printf("%lld\n", res.cost);
    for (int i = 0; i < n; i++) {
        printf("%d", (i == s ? s : res.res[i].from));
        if (i != n - 1) printf(" ");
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
