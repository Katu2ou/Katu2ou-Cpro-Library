/*
  <Incremental Minimum Spanning Forest>
    無向重み付き辺を逐次追加しながら最小全域森を保つ．
    閉路ができる場合は Link-Cut Tree で木上のパスの最大辺を探し，新しい辺と比較する．

    [利用方法]
    IncrementalMinimumSpanningForest(n) の AddEdge(u,v,w,i) は除外する辺番号または −1 を返す．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/graph/incremental_minimum_spanning_forest/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest

    [関数の引数と返り値]
      main() → int  各辺の追加で森から外れる辺番号を出力する．外れなければ −1．正常終了時は 0．

    SplayTree::Node
      Node(Info info)  引数を節点の初期データにし，子のない状態から始める．

    SplayTree
      SplayTree()  既定の初期状態を作る．
      Update(Node* x) → Node*  節点 x の情報を再計算し x を返す．
      PushDown(Node* x) → void  x の遅延情報を子に伝える．
      Zig(Node* t) → void  節点 t の周辺を対応する方向に単回転する．
      Zag(Node* t) → void  節点 t の周辺を対応する方向に単回転する．
      Splay(Node* t, Node* p = nullptr) → void  t を指定した親 p の直下まで回転する．

    LinkCutTree::SplayInfo
      Node() → typename SplayTree<SplayInfo>::Node*  情報を保持する splay 木の節点へのポインタ．
      SplayInfo()  既定の初期状態を作る．
      Reverse() → void  反転に合わせて節点情報を更新する．
      NeedPushDown() → bool  子に伝える更新があるか．
      PushDown() → void  遅延情報を子に反映する．
      Update() → void  両方の子と自身から経路上の最大辺の情報を再計算する．

    LinkCutTree
      LinkCutTree(int n_)  指定された頂点数で辺のないグラフを作る．
      ExpandTo(int m) → void  m 個の節点を扱えるよう拡張する．
      Splay(Node* x) → void  x を補助木の根にする．
      Splay(int x) → void  x を補助木の根にする．
      Access(Node* x) → void  根から x までを優先パスにする．
      Access(int x) → void  根から x までを優先パスにする．
      GetRoot(Node* x) → Node*  x を含む木の根．
      GetRoot(int x) → int  x を含む木の根．
      MakeRoot(Node* x) → void  x を木の根に変更する．
      MakeRoot(int x) → void  x を木の根に変更する．
      Link(Node* x, Node* y) → void  異なる木の x,y を結ぶ．
      Link(int x, int y) → void  異なる木の x,y を結ぶ．
      Cut(Node* x, Node* y) → void  x,y 間の辺を切る．
      Cut(int x, int y) → void  x,y 間の辺を切る．

    Info
      Info()  既定の初期状態を作る．
      Reverse() → void  反転に合わせて節点情報を更新する．
      NeedPushDown() → bool  子に伝える更新があるか．
      PushDown(Info *, Info *) → void  遅延情報を子に反映する．
      Update(Info* a, Info* b) → void  両方の子と自身から経路上の最大辺の情報を再計算する．

    IncrementalMinimumSpanningForest
      IncrementalMinimumSpanningForest(int n_)  指定された頂点数で辺のないグラフを作る．
      AddEdge(int u, int v, int w, int id) → int
        重み w，番号 id の辺 (u,v) を追加し，森から外れる辺番号を返す．外れなければ −1，新辺を採用しなければ id．
*/

#include <cassert>
#include <cstdio>
#include <limits>
#include <map>
#include <vector>
using namespace std;

template <typename Info>
struct SplayTree {
    using info_t = Info;
    struct Node : public Info {
        Node *lch, *rch, *fa;
        Node(Info info) : Info(info), lch(nullptr), rch(nullptr), fa(nullptr) {};
    };
    Node *root;
    SplayTree() : root(nullptr) {}
    Node *Update(Node *x) {
        x->Update();
        return x;
    }
    void PushDown(Node *x) {
        if (x->NeedPushDown()) {
            x->PushDown();
        }
    }

    void Zig(Node *t) {
        auto y = t->fa;
        PushDown(y), PushDown(t);
        t->fa = y->fa;
        if (y->fa) {
            if (y == y->fa->lch)
                y->fa->lch = t;
            else
                y->fa->rch = t;
        }
        y->lch = t->rch;
        if (t->rch) t->rch->fa = y;
        t->rch = y;
        y->fa = t;
        Update(y), Update(t);
    }

    void Zag(Node *t) {
        auto y = t->fa;
        PushDown(y), PushDown(t);
        t->fa = y->fa;
        if (y->fa) {
            if (y == y->fa->lch)
                y->fa->lch = t;
            else
                y->fa->rch = t;
        }
        y->rch = t->lch;
        if (t->lch) t->lch->fa = y;
        t->lch = y;
        y->fa = t;
        Update(y), Update(t);
    }

    void Splay(Node *t, Node *p = nullptr) {
        assert(t);
        while (t->fa != p) {
            auto y = t->fa;
            if (y->fa == p) {
                if (t == y->lch)
                    Zig(t);
                else
                    Zag(t);
            } else {
                if (y == y->fa->lch) {
                    if (t == y->lch)
                        Zig(y), Zig(t);
                    else
                        Zag(t), Zig(t);
                } else {
                    if (t == y->rch)
                        Zag(y), Zag(t);
                    else
                        Zig(t), Zag(t);
                }
            }
        }
        if (!p) root = t;
    }
};

template <typename Info>
struct LinkCutTree {
    struct SplayInfo : public Info {
        typename SplayTree<SplayInfo>::Node *Node() {
            return reinterpret_cast<typename SplayTree<SplayInfo>::Node *>(this);
        }
        bool rev;
        int id, upid;
        SplayInfo() : rev(false), upid(-1) {}
        void Reverse() {
            auto x = Node();
            std::swap(x->lch, x->rch);
            rev ^= 1;
            Info::Reverse();
        }
        bool NeedPushDown() { return rev || Info::NeedPushDown(); }
        void PushDown() {
            auto lch = Node()->lch, rch = Node()->rch;
            if (rev) {
                if (lch) lch->Reverse();
                if (rch) rch->Reverse();
                rev = false;
            }
            if (Info::NeedPushDown()) {
                Info::PushDown(lch ? (Info *)lch : nullptr, rch ? (Info *)rch : nullptr);
            }
        }
        void Update() {
            auto lch = Node()->lch, rch = Node()->rch;
            Info::Update(lch ? (Info *)lch : nullptr, rch ? (Info *)rch : nullptr);
        }
    };

    using Node = typename SplayTree<SplayInfo>::Node;

    int n;
    std::vector<Node *> node;
    SplayTree<SplayInfo> splay;
    LinkCutTree(int n_) : n(0) { ExpandTo(n_); }
    void ExpandTo(int m) {
        if (m <= n) return;
        node.resize(m);
        for (int i = n; i < m; i++) {
            SplayInfo info;
            info.id = i;
            node[i] = new Node(info);
        }
        n = m;
    }
    void Splay(Node *x) {
        auto y = x;
        while (y->fa) y = y->fa;
        splay.Splay(x);
        std::swap(x->upid, y->upid);
        x->Update();
    }
    void Splay(int x) { Splay(node[x]); }
    void Access(Node *x) {
        for (Node *y = nullptr; x; y = x, x = x->upid == -1 ? nullptr : node[x->upid]) {
            Splay(x);
            splay.PushDown(x);
            if (x->rch) x->rch->fa = nullptr, x->rch->upid = x->id;
            x->rch = y;
            if (y) y->fa = x, y->upid = -1;
            splay.Update(x);
        }
    }
    void Access(int x) { Access(node[x]); }
    Node *GetRoot(Node *x) {
        Access(x);
        Splay(x);
        while (x->lch) {
            splay.PushDown(x);
            x = x->lch;
        }
        Splay(x);
        return x;
    }
    int GetRoot(int x) { return GetRoot(node[x])->id; }
    void MakeRoot(Node *x) {
        Access(x);
        Splay(x);
        x->Reverse();
    }
    void MakeRoot(int x) { MakeRoot(node[x]); }
    void Link(Node *x, Node *y) {
        MakeRoot(x);
        x->upid = y->id;
    }
    void Link(int x, int y) { Link(node[x], node[y]); }
    void Cut(Node *x, Node *y) {
        MakeRoot(x);
        Access(y);
        Splay(y);
        x->fa = y->lch = nullptr;
        y->Update();
        x->upid = -1;
    }
    void Cut(int x, int y) { Cut(node[x], node[y]); }
};

struct Info {
    int val, edge_id;
    pair<int, int> max_val;
    Info()
        : val(std::numeric_limits<int>::min()),
          edge_id(-1),
          max_val({std::numeric_limits<int>::min(), -1}) {}
    void Reverse() {}
    bool NeedPushDown() { return false; }
    void PushDown(Info *, Info *) {}
    void Update(Info *a, Info *b) {
        max_val = {val, edge_id};
        if (a) max_val = max(max_val, a->max_val);
        if (b) max_val = max(max_val, b->max_val);
    }
};

struct IncrementalMinimumSpanningForest {
    int n;
    LinkCutTree<Info> lct;
    vector<pair<int, int>> edges;
    map<int, int> rec;
    IncrementalMinimumSpanningForest(int n_) : n(n_), lct(2 * n - 1) {}

    int AddEdge(int u, int v, int w, int id) {
        if (lct.GetRoot(u) == lct.GetRoot(v)) {
            lct.MakeRoot(u);
            lct.Access(v);
            lct.Splay(v);
            auto [max_w, max_id] = lct.node[v]->max_val;
            if (w > max_w) {
                return id;
            }
            int p = rec[max_id];
            lct.Cut(p + n, edges[p].first);
            lct.Cut(p + n, edges[p].second);
            edges[p] = {u, v};
            rec[id] = p;
            lct.node[p + n]->val = w;
            lct.node[p + n]->edge_id = id;
            lct.node[p + n]->max_val = {w, id};
            lct.Link(u, p + n);
            lct.Link(v, p + n);
            return max_id;
        } else {
            edges.emplace_back(u, v);
            int p = edges.size() - 1;
            rec[id] = p;
            lct.node[p + n]->val = w;
            lct.node[p + n]->edge_id = id;
            lct.node[p + n]->max_val = {w, id};
            lct.Link(u, p + n);
            lct.Link(v, p + n);
            return -1;
        }
    }
};

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    IncrementalMinimumSpanningForest T(n);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        int ans = T.AddEdge(u, v, w, i);
        printf("%d ", ans);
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
