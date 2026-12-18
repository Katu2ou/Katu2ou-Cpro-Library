/*
  <Palindromes in Deque>
    両端で文字を追加・削除できる回文木．異なる回文の数と最長の接頭・接尾回文の長さを管理する．

    [利用方法]
    DequePalindromicTree に対して pushFront，pushBack，popFront，popBack を使う．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    両端キューと回文木を同じファイルにまとめた．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/string/palindromes_in_deque/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/palindromes_in_deque

    [関数の引数と返り値]
      main() → int  両端の各操作後の回文の種類数と最長接頭・接尾回文の長さを出力する．正常終了時は 0．

    nachia::AmortizedDeque
      reset_halfway(vector<Elem>& a, vector<Elem>& b) → void  スタック a,b の要素を半分ずつに振り分け直す．
      push_back(Elem& x) → void  末尾に要素を加える．
      push_back(Elem&& x) → void  末尾に要素を加える．
      push_front(Elem& x) → void  先頭に要素を加える．
      push_front(Elem&& x) → void  先頭に要素を加える．
      operator[](size_t i) → Elem&  指定位置の要素．
      operator[](size_t i) → const Elem&  指定位置の要素．
      at(size_t i) → Elem&  添字 i の要素への参照．
      at(size_t i) → const Elem&  添字 i の要素への参照．
      size() → size_t  要素数．
      pop_back() → void  末尾要素を取り除く．
      pop_front() → void  先頭要素を取り除く．
      back() → Elem&  末尾要素．
      back() → const Elem&  末尾要素．
      front() → Elem&  先頭要素．
      front() → const Elem&  先頭要素．
      empty() → bool  空なら true．

    nachia::DequePalindromicTree
      backAppendable(Char c, Node* p) → Node*  p からリンクをたどり，指定した側に文字 c を加えて延長できる回文の節点．
      frontAppendable(Char c, Node* p) → Node*  p からリンクをたどり，指定した側に文字 c を加えて延長できる回文の節点．
      DequePalindromicTree()  既定の初期状態を作る．
      ~DequePalindromicTree()  保持している領域を解放する．
      pushBack(Char ch) → void  文字 ch を末尾に加える．
      pushFront(Char ch) → void  文字 ch を先頭に加える．
      popBack() → void  末尾の 1 文字を取り除く．
      popFront() → void  先頭の 1 文字を取り除く．
      stringLength() → int  現在の文字列長．
      numDistinctPalindromes() → int  相異なる非空回文部分文字列の個数．
      longestSuffixPalindrome() → int  最長回文接尾辞の長さ．
      longestPrefixPalindrome() → int  最長回文接頭辞の長さ．
*/

#include <vector>
#include <algorithm>
#include <iterator>

namespace nachia {

template <class Elem>
struct AmortizedDeque {
   private:
    std::vector<Elem> l;
    std::vector<Elem> r;
    static void reset_halfway(std::vector<Elem>& a, std::vector<Elem>& b) {
        auto m = (b.size() + 1) / 2;
        std::move(b.rend() - m, b.rend(), std::back_inserter(a));
        b.erase(b.begin(), b.begin() + m);
    }

   public:
    void push_back(Elem& x) { r.push_back(x); }
    void push_back(Elem&& x) { r.push_back(std::move(x)); }
    void push_front(Elem& x) { l.push_back(x); }
    void push_front(Elem&& x) { l.push_back(std::move(x)); }
    Elem& operator[](std::size_t i) { return i < l.size() ? l[l.size() - 1 - i] : r[i - l.size()]; }
    const Elem& operator[](std::size_t i) const {
        return i < l.size() ? l[l.size() - 1 - i] : r[i - l.size()];
    }
    Elem& at(std::size_t i) { return i < l.size() ? l.at(l.size() - 1 - i) : r.at(i - l.size()); }
    const Elem& at(std::size_t i) const {
        return i < l.size() ? l.at(l.size() - 1 - i) : r.at(i - l.size());
    }
    std::size_t size() { return l.size() + r.size(); }
    void pop_back() {
        if (r.empty()) reset_halfway(r, l);
        r.pop_back();
    }
    void pop_front() {
        if (l.empty()) reset_halfway(l, r);
        l.pop_back();
    }
    Elem& back() { return r.empty() ? l.front() : r.back(); }
    const Elem& back() const { return r.empty() ? l.front() : r.back(); }
    Elem& front() { return l.empty() ? r.front() : l.back(); }
    const Elem& front() const { return l.empty() ? r.front() : l.back(); }
    bool empty() const { return l.empty() && r.empty(); }
};

}  // namespace nachia

#include <memory>
#include <map>

namespace nachia {

using Char = int;
using NextDs = std::map<Char, struct Node*>;
struct Node {
    Node* parent;
    Node* link;
    Node* quick;
    NextDs next;
    int len = 0;
    int cnt = 0;
    int linkcnt = 0;
};
struct DequeNode {
    Char ch;
    Node* presurf;
    Node* sufsurf;
};

struct DequePalindromicTree {
   private:
    AmortizedDeque<DequeNode> deq;
    std::unique_ptr<Node> Odd;
    std::unique_ptr<Node> Even;
    int numNodes;

    Node* backAppendable(Char c, Node* p) {
        auto n = int(deq.size());
        while (true) {
            if (p->len == -1 || (p->len < n && deq[n - p->len - 1].ch == c)) return p;
            auto q = p->link;
            if (q->len == -1 || deq[n - q->len - 1].ch == c) return q;
            p = p->quick;
        }
    }
    Node* frontAppendable(Char c, Node* p) {
        auto n = int(deq.size());
        while (true) {
            if (p->len == -1 || (p->len < n && deq[p->len].ch == c)) return p;
            auto q = p->link;
            if (q->len == -1 || deq[q->len].ch == c) return q;
            p = p->quick;
        }
    }

   public:
    DequePalindromicTree() {
        Odd = std::make_unique<Node>();
        Odd->len = -1;
        Odd->parent = Odd->quick = Odd->link = Odd.get();
        Even = std::make_unique<Node>(*Odd);
        Even->len = 0;
        numNodes = 0;
    }

    ~DequePalindromicTree() {
        while (deq.size()) popBack();
    }

    void pushBack(Char ch) {
        auto par = deq.empty() ? Odd.get() : backAppendable(ch, deq.back().sufsurf);
        auto n = int(deq.size());
        Node* v = nullptr;
        Node* w = Even.get();
        auto vit = par->next.find(ch);
        if (vit == par->next.end()) {
            v = new Node();
            v->cnt = 0;
            v->linkcnt = 0;
            v->parent = par;
            v->len = par->len + 2;
            if (par != Odd.get()) w = backAppendable(ch, par->link)->next[ch];
            v->link = w;
            w->linkcnt += 1;
            deq.push_back(DequeNode{ch, Even.get(), Even.get()});
            n += 1;
            if (w->link != Odd.get() && deq[n - w->len - 1].ch == deq[n - w->link->len - 1].ch) {
                v->quick = w->quick;
            } else {
                v->quick = w->link;
            }
            par->next.insert(std::make_pair(ch, v));
            numNodes += 1;
        } else {
            deq.push_back(DequeNode{ch, Even.get(), Even.get()});
            n += 1;
            v = vit->second;
            w = v->link;
        }
        deq[n - 1].sufsurf = v;
        deq[n - v->len].presurf = v;
        if (w->len >= 1 && deq[n - v->len + w->len - 1].sufsurf == w) {
            deq[n - v->len + w->len - 1].sufsurf = Even.get();
        }
        v->cnt += 1;
    }

    void pushFront(Char ch) {
        auto par = deq.empty() ? Odd.get() : frontAppendable(ch, deq.front().presurf);
        // auto n = int(deq.size());
        Node* v = nullptr;
        Node* w = Even.get();
        auto vit = par->next.find(ch);
        if (vit == par->next.end()) {
            v = new Node();
            v->cnt = 0;
            v->linkcnt = 0;
            v->parent = par;
            v->len = par->len + 2;
            if (par != Odd.get()) w = frontAppendable(ch, par->link)->next[ch];
            v->link = w;
            w->linkcnt += 1;
            deq.push_front(DequeNode{ch, Even.get(), Even.get()});
            // n += 1;
            if (w->link != Odd.get() && deq[w->len].ch == deq[w->link->len].ch) {
                v->quick = w->quick;
            } else {
                v->quick = w->link;
            }
            par->next.insert(std::make_pair(ch, v));
            numNodes += 1;
        } else {
            deq.push_front(DequeNode{ch, Even.get(), Even.get()});
            // n += 1;
            v = vit->second;
            w = v->link;
        }
        deq[0].presurf = v;
        deq[v->len - 1].sufsurf = v;
        if (w->len >= 1 && deq[v->len - w->len].presurf == w) {
            deq[v->len - w->len].presurf = Even.get();
        }
        v->cnt += 1;
    }

    void popBack() {
        auto v = deq.back().sufsurf;
        int backChar = deq.back().ch;
        auto w = v->link;
        if (v->len >= 2 && deq[deq.size() - v->len + w->len - 1].sufsurf->len < w->len) {
            deq[deq.size() - v->len + w->len - 1].sufsurf = w;
            deq[deq.size() - v->len].presurf = w;
        } else {
            deq[deq.size() - v->len].presurf = Even.get();
        }
        v->cnt -= 1;
        if (v->linkcnt == 0 && v->cnt == 0) {
            v->parent->next.erase(backChar);
            w->linkcnt -= 1;
            delete v;
            numNodes -= 1;
        }
        deq.pop_back();
    }

    void popFront() {
        auto v = deq.front().presurf;
        int backChar = deq.front().ch;
        auto w = v->link;
        if (v->len >= 2 && deq[v->len - w->len].presurf->len < w->len) {
            deq[v->len - w->len].presurf = w;
            deq[v->len - 1].sufsurf = w;
        } else {
            deq[v->len - 1].sufsurf = Even.get();
        }
        v->cnt -= 1;
        if (v->linkcnt == 0 && v->cnt == 0) {
            v->parent->next.erase(backChar);
            w->linkcnt -= 1;
            delete v;
            numNodes -= 1;
        }
        deq.pop_front();
    }

    int stringLength() { return int(deq.size()); }

    int numDistinctPalindromes() { return numNodes; }
    int longestSuffixPalindrome() { return stringLength() == 0 ? 0 : deq.back().sufsurf->len; }
    int longestPrefixPalindrome() { return stringLength() == 0 ? 0 : deq.front().presurf->len; }
};

}  // namespace nachia

#include <cstdio>
#include <vector>
#include <algorithm>
#include <utility>

int main() {
    using namespace std;
    int Q;
    scanf("%d", &Q);
    auto deq = nachia::DequePalindromicTree();
    for (int qi = 0; qi < Q; qi++) {
        int t;
        scanf("%d", &t);
        if (t == 0) {
            char c;
            scanf(" %c", &c);
            deq.pushFront(c);
        } else if (t == 1) {
            char c;
            scanf(" %c", &c);
            deq.pushBack(c);
        } else if (t == 2) {
            deq.popFront();
        } else if (t == 3) {
            deq.popBack();
        }
        printf("%d %d %d\n", deq.numDistinctPalindromes(), deq.longestPrefixPalindrome(),
               deq.longestSuffixPalindrome());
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
