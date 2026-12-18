/*
  <Range Linear Add Range Min>
    配列の区間に一次関数 b i + c を加え，区間の最小値を取得する．
    各区間の下側凸包を左右の橋でつなぎ，傾きを考慮して最小点を探す．

    [利用方法]
    RangeLinearAddRangeMin(a) に対し update(l,r,b,c) と query(l,r) を使う．区間は半開．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/data_structure/range_linear_add_range_min/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/range_linear_add_range_min

    [関数の引数と返り値]
      main() → int  区間への一次式加算を反映した区間最小値を出力する．正常終了時は 0．
      chmax(T& a, T b) → bool  b が大きければ a を更新し，更新の有無を返す．
      chmin(T& a, T b) → bool  b が小さければ a を更新し，更新の有無を返す．
      ceil(T x, U y) → T  第 1 引数を第 2 引数で割った商の天井．
      floor(T x, U y) → T  第 1 引数を第 2 引数で割った商の床．
      popcnt(T x) → int  x の立っているビット数．
      topbit(T x) → int  x の最上位の立ったビットの位置．x=0 なら −1．
      lowbit(T x) → int  x の最下位の立ったビットの位置．x=0 なら −1．

    RangeLinearAddRangeMin
      RangeLinearAddRangeMin()  既定の初期状態を作る．
      RangeLinearAddRangeMin(vector<T>& a)  配列 a から区間ごとの下側凸包を構築する．
      update(int L, int R, ll a, ll b) → void  [L,R) の各位置 i に ai+b を加える．
      query(int L, int R) → ll  [L,R) の現在の最小値．
      cross(const P& a, const P& b) → i128  ベクトル a,b の外積．
      find(int i) → void  節点 i の両側の凸包を結ぶ橋を更新する．
      subtree(int i) → ll  節点 i の部分木での遅延加算を含む最小値．
      merge(Linear a, Linear b) → Linear  加算する一次式 a,b の係数ごとの和．
      apply(P a, Linear b) → P  点 a の高さに一次式 b を加えた点．

    RangeLinearAddRangeMin::P
      P(ll _x = 0, ll _y = 0)  入力した座標から二次元ベクトルを作る．
      operator+ / operator-(const P& p) → P  座標ごとに和・差を取ったベクトル．
      operator< / operator== / operator!=(const P& p) → bool  左右の値を比較した真偽値．
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
#include <cstdio>
#include <cstdint>
using namespace std;

#define rep(i, a, b) for (int i = (int)(a); i < (int)(b); i++)
#define ALL(v) (v).begin(), (v).end()
#define UNIQUE(v) sort(ALL(v)), (v).erase(unique(ALL(v)), (v).end())
#define SZ(v) (int)v.size()
#define MIN(v) *min_element(ALL(v))
#define MAX(v) *max_element(ALL(v))
#define LB(v, x) int(lower_bound(ALL(v), (x)) - (v).begin())
#define UB(v, x) int(upper_bound(ALL(v), (x)) - (v).begin())

using ll = long long int;
using ull = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;
const ll INF = 0x1fffffffffffffff;

template <typename T>
inline bool chmax(T &a, T b) {
    if (a < b) {
        a = b;
        return 1;
    }
    return 0;
}
template <typename T>
inline bool chmin(T &a, T b) {
    if (a > b) {
        a = b;
        return 1;
    }
    return 0;
}
template <typename T, typename U>
T ceil(T x, U y) {
    assert(y != 0);
    if (y < 0) x = -x, y = -y;
    return (x > 0 ? (x + y - 1) / y : x / y);
}
template <typename T, typename U>
T floor(T x, U y) {
    assert(y != 0);
    if (y < 0) x = -x, y = -y;
    return (x > 0 ? x / y : (x - y + 1) / y);
}
template <typename T>
int popcnt(T x) {
    return __builtin_popcountll(x);
}
template <typename T>
int topbit(T x) {
    return (x == 0 ? -1 : 63 - __builtin_clzll(x));
}
template <typename T>
int lowbit(T x) {
    return (x == 0 ? -1 : __builtin_ctzll(x));
}

struct RangeLinearAddRangeMin {
    RangeLinearAddRangeMin() {}
    template <typename T>
    RangeLinearAddRangeMin(vector<T> &a) {
        n = 1, height = 0;
        while (n < SZ(a)) n <<= 1, height++;
        base.resize(n * 2);
        lazy.resize(n * 2);
        bridges.resize(n * 2);
        rep(i, n, n * 2) base[i] = P(i - n, 1000000000000LL);
        rep(i, 0, SZ(a)) base[i + n] = P(i, a[i]);
        rep(i, 0, n * 2) lazy[i] = Linear{0, 0};
        rep(i, n, n * 2) bridges[i] = {base[i], base[i]};
        for (int i = n - 1; i >= 1; i--) find(i);
    }
    void update(int L, int R, ll a, ll b) {
        int lb = L + n, rb = R + n;
        while (lb < rb) {
            if (lb & 1) {
                lazy[lb] = merge(lazy[lb], Linear{a, b});
                lb++;
            }
            lb >>= 1;
            if (rb & 1) {
                rb--;
                lazy[rb] = merge(lazy[rb], Linear{a, b});
            }
            rb >>= 1;
        }
        lb = L + n, rb = R + n;
        for (int i = 1; i <= height; i++) {
            if (((lb >> i) << i) != lb) find(lb >> i);
            if (((rb >> i) << i) != rb) find((rb - 1) >> i);
        }
    }
    ll query(int L, int R) {
        int lb = L + n, rb = R + n;
        ll ret = INF;
        while (lb < rb) {
            if (lb & 1) {
                chmin(ret, subtree(lb));
                lb++;
            }
            lb >>= 1;
            if (rb & 1) {
                rb--;
                chmin(ret, subtree(rb));
            }
            rb >>= 1;
        }
        return ret;
    }

   private:
    struct P {
        ll x, y;
        P(ll _x = 0, ll _y = 0) : x(_x), y(_y) {}
        P operator+(const P &p) const { return P(x + p.x, y + p.y); }
        P operator-(const P &p) const { return P(x - p.x, y - p.y); }
        bool operator<(const P &p) const { return (y != p.y ? y < p.y : x < p.x); }
        bool operator==(const P &p) const { return (x == p.x and y == p.y); }
        bool operator!=(const P &p) const { return (x != p.x or y != p.y); }
    };
    i128 cross(const P &a, const P &b) { return i128(a.x) * b.y - i128(a.y) * b.x; }

    int n, height;
    using Linear = pair<ll, ll>;
    using B = pair<P, P>;
    vector<P> base;
    vector<Linear> lazy;
    vector<B> bridges;

    void find(int i) {
        if (i >= n) return;
        Linear offset = {0, 0};
        for (int x = i; x; x >>= 1) offset = merge(offset, lazy[x]);

        int lb = i * 2, rb = i * 2 + 1;
        int border = rb;
        while (border < n) border <<= 1;
        border -= n;
        Linear Ladd = lazy[lb], Radd = lazy[rb];
        for (;;) {
            // cerr<<i<<' '<<lb<<' '<<rb<<'\n';
            if (lb >= n and rb >= n) break;
            P a = bridges[lb].first, b = bridges[lb].second;
            P c = bridges[rb].first, d = bridges[rb].second;
            a = apply(a, offset);
            b = apply(b, offset);
            c = apply(c, offset);
            d = apply(d, offset);
            a = apply(a, Ladd);
            b = apply(b, Ladd);
            c = apply(c, Radd);
            d = apply(d, Radd);

            if (a != b and cross(b - a, c - a) < 0) {
                lb = lb * 2;
                Ladd = merge(Ladd, lazy[lb]);
            } else if (c != d and cross(c - b, d - b) < 0) {
                rb = rb * 2 + 1;
                Radd = merge(Radd, lazy[rb]);
            } else if (a == b) {
                rb = rb * 2;
                Radd = merge(Radd, lazy[rb]);
            } else if (c == d) {
                lb = lb * 2 + 1;
                Ladd = merge(Ladd, lazy[lb]);
            } else {
                i128 c1 = cross(b - a, d - c);
                i128 c2 = cross(b - a, b - c);
                bool side;
                if (c1 == 0 and c2 == 0)
                    side = (c.x < border);
                else
                    side = (c.x * c1 + (d.x - c.x) * c2 < c1 * border);

                if (side) {
                    lb = lb * 2 + 1;
                    Ladd = merge(Ladd, lazy[lb]);
                } else {
                    rb = rb * 2;
                    Radd = merge(Radd, lazy[rb]);
                }
            }
        }
        bridges[i] = {apply(base[lb], Ladd), apply(base[rb], Radd)};
    }
    ll subtree(int i) {
        Linear add = {0, 0};
        for (int x = i; x; x >>= 1) add = merge(add, lazy[x]);
        while (i < n) {
            if (apply(bridges[i].first, add).y < apply(bridges[i].second, add).y)
                i = i * 2;
            else
                i = i * 2 + 1;
            add = merge(add, lazy[i]);
        }
        P ret = apply(base[i], add);
        return ret.y;
    }
    Linear merge(Linear a, Linear b) {
        a.first += b.first;
        a.second += b.second;
        return a;
    }
    P apply(P a, Linear b) {
        a.y += a.x * b.first + b.second;
        return a;
    }
};

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    vector<int> a(n);
    rep(i, 0, n) scanf("%d", &a[i]);

    RangeLinearAddRangeMin seg(a);
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 0) {
            int l, r, b, c;
            scanf("%d%d%d%d", &l, &r, &b, &c);
            seg.update(l, r, b, c);
        } else {
            int l, r;
            scanf("%d%d", &l, &r);
            ll ret = seg.query(l, r);
            printf("%lld\n", ret);
        }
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
