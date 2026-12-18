/*
  <Dirichlet Convolution and Prefix Sums>
    数論的関数 a,b の Dirichlet 畳み込み c(n)=Σ_{d∣n} a(d)b(n/d) の累積和を求める．
    N を正整数で割った商に対する累積和を圧縮し，同じ商の区間をまとめて計算する．

    [利用方法]
    Dir<Fp> で値と累積和を保持し，mult(n,a,b) を呼ぶ．idx(v) は商 v の格納位置．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    係数の表現と入出力を katu2ou の LazyMontgomeryModInt に合わせた．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/number_theory/dirichlet_convolution_and_prefix_sums/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums

    [関数の引数と返り値]
      main() → int  各商を上限としたディリクレ畳み込みの累積和を出力する．正常終了時は 0．
      exec_block(ll n, F& f, vector<int>& xexist, vector<int>& yexist) → void
        商が変化する区間ごとに処理 f を呼び出す．
      mult(ll n, Dir<T>& a, Dir<T>& b) → Dir<T>  累積和表 a,b の表す数論的関数のディリクレ畳み込みの累積和表．
      solve() → void  標準入力の数論的関数を処理し，指定された点での累積和を出力する．
      idx(ll x)（exec_block 内） → int  引数 x に対応する商集合の圧縮添字．
      exec(int x1, int x2, int y1, int y2, int z1, int z2)（mult 内） → void  区間ごとの寄与を積の累積和に加算する．

    Dir
      Dir()  既定の初期状態を作る．
      Dir(ll n)  上限から整数商の集合を圧縮し，累積和を格納する領域を作る．
      operator[](int i) → T&  圧縮添字の位置にある値への参照．
      pref() → void  保持する値を累積和に変換する．
      diff() → void  隣接差分で累積和を元に戻す．
      idx(ll x) → int  引数 x の圧縮添字．
      val(int id) → ll  添字 id に対応する商集合の値．

    LazyMontgomeryModInt
      get_r() → u32  Montgomery 還元用の法の逆元．
      LazyMontgomeryModInt()  既定の初期状態を作る．
      LazyMontgomeryModInt(const int64_t& b)  整数 b を現在の法で Montgomery 表現に直す．
      reduce(const u64& b) → u32  積 b を Montgomery 還元した値．
      pow(u64 n) → mint  自身を指定された非負整数乗にした剰余．
      inverse() → mint  法と互いに素な値の乗法逆元．
      get() → u32  通常の整数表示に戻した非負の剰余．
      get_mod() → u32  現在の法．
      operator+= / operator-= / operator*= / operator/=(const mint& b) → mint&  左辺を更新してその参照を返す．
      operator+ / operator- / operator* / operator/(const mint& b) → mint  法の下での演算結果．
      operator== / operator!=(const mint& b) → bool  左右の値を比較した真偽値．
      operator-() → mint  符号を反転した値．
      operator+() → mint  自身と同じ値．
      operator<<(ostream& os, const mint& b) → ostream&  値を出力して出力ストリームを返す．
      operator>>(istream& is, mint& b) → istream&  値を読み込んで入力ストリームを返す．
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <bitset>
#include <cmath>
using namespace std;

// template
#define rep(i, a, b) for (int i = (int)(a); i < (int)(b); i++)
#define rrep(i, a, b) for (int i = (int)(b) - 1; i >= (int)(a); i--)
#define ALL(v) (v).begin(), (v).end()
#define UNIQUE(v) sort(ALL(v)), (v).erase(unique(ALL(v)), (v).end())
#define SZ(v) (int)v.size()
#define MIN(v) *min_element(ALL(v))
#define MAX(v) *max_element(ALL(v))
#define LB(v, x) int(lower_bound(ALL(v), (x)) - (v).begin())
#define UB(v, x) int(upper_bound(ALL(v), (x)) - (v).begin())

using ll = long long int;
using uint = unsigned int;
using ull = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;
// end

#include <bits/stdc++.h>
using namespace std;
template <uint32_t mod>
struct LazyMontgomeryModInt {
    using mint = LazyMontgomeryModInt;
    using i32 = int32_t;
    using u32 = uint32_t;
    using u64 = uint64_t;

    static constexpr u32 get_r() {
        u32 ret = mod;
        for (i32 i = 0; i < 4; ++i) ret *= 2 - mod * ret;
        return ret;
    }

    static constexpr u32 r = get_r();
    static constexpr u32 n2 = -u64(mod) % mod;
    static_assert(mod < (1 << 30), "invalid, mod >= 2 ^ 30");
    static_assert((mod & 1) == 1, "invalid, mod % 2 == 0");
    static_assert(r * mod == 1, "this code has bugs.");

    u32 a;

    constexpr LazyMontgomeryModInt() : a(0) {}
    constexpr LazyMontgomeryModInt(const int64_t &b) : a(reduce(u64(b % mod + mod) * n2)) {};

    static constexpr u32 reduce(const u64 &b) { return (b + u64(u32(b) * u32(-r)) * mod) >> 32; }

    constexpr mint &operator+=(const mint &b) {
        if (i32(a += b.a - 2 * mod) < 0) a += 2 * mod;
        return *this;
    }

    constexpr mint &operator-=(const mint &b) {
        if (i32(a -= b.a) < 0) a += 2 * mod;
        return *this;
    }

    constexpr mint &operator*=(const mint &b) {
        a = reduce(u64(a) * b.a);
        return *this;
    }

    constexpr mint &operator/=(const mint &b) {
        *this *= b.inverse();
        return *this;
    }

    constexpr mint operator+(const mint &b) const { return mint(*this) += b; }
    constexpr mint operator-(const mint &b) const { return mint(*this) -= b; }
    constexpr mint operator*(const mint &b) const { return mint(*this) *= b; }
    constexpr mint operator/(const mint &b) const { return mint(*this) /= b; }
    constexpr bool operator==(const mint &b) const {
        return (a >= mod ? a - mod : a) == (b.a >= mod ? b.a - mod : b.a);
    }
    constexpr bool operator!=(const mint &b) const {
        return (a >= mod ? a - mod : a) != (b.a >= mod ? b.a - mod : b.a);
    }
    constexpr mint operator-() const { return mint() - mint(*this); }
    constexpr mint operator+() const { return mint(*this); }

    constexpr mint pow(u64 n) const {
        mint ret(1), mul(*this);
        while (n > 0) {
            if (n & 1) ret *= mul;
            mul *= mul;
            n >>= 1;
        }
        return ret;
    }

    constexpr mint inverse() const {
        int x = get(), y = mod, u = 1, v = 0, t = 0, tmp = 0;
        while (y > 0) {
            t = x / y;
            x -= t * y, u -= t * v;
            tmp = x, x = y, y = tmp;
            tmp = u, u = v, v = tmp;
        }
        return mint{u};
    }

    friend ostream &operator<<(ostream &os, const mint &b) { return os << b.get(); }

    friend istream &operator>>(istream &is, mint &b) {
        int64_t t;
        is >> t;
        b = LazyMontgomeryModInt<mod>(t);
        return (is);
    }

    constexpr u32 get() const {
        u32 ret = reduce(a);
        return ret >= mod ? ret - mod : ret;
    }

    static constexpr u32 get_mod() { return mod; }
};

using Fp = LazyMontgomeryModInt<998244353>;
template <typename T>
struct Dir {
    ll n;
    int SQ, sz;
    vector<T> dat;
    Dir() {}
    Dir(ll n) : n(n), SQ(sqrtl(n)), sz(SQ + n / (SQ + 1) + 1), dat(sz) {}
    T &operator[](int i) { return dat[i]; }
    void pref() { rep(i, 0, sz - 1) dat[i + 1] += dat[i]; }
    void diff() { rrep(i, 0, sz - 1) dat[i + 1] -= dat[i]; }
    int idx(ll x) const { return (x <= SQ ? x : sz - n / x); }
    ll val(int id) const { return (id <= SQ ? id : n / (sz - id)); }
};

template <typename F>
void exec_block(ll n, F &f, vector<int> &xexist, vector<int> &yexist) {
    int SQ = sqrtl(n), sz = SQ + n / (SQ + 1) + 1;
    auto idx = [&](ll x) -> int { return (x <= SQ ? x : sz - n / x); };

    f(1, 1, 1, 1, 1, sz - 1);
    rep(k, 2, sz) {
        int z = sz - k;
        for (auto &x : xexist) {
            int ylo = max(idx(x), idx(z)) + 1;
            int yhi = idx(n / x / z);
            if (yhi < ylo) break;
            f(x, x, ylo, yhi, k, k);
        }
        for (auto &y : yexist) {
            int ylo = max(idx(y), idx(z)) + 1;
            int yhi = idx(n / y / z);
            if (yhi < ylo) break;
            f(ylo, yhi, y, y, k, k);
        }
        f(1, 1, k, k, k, sz - 1);
        f(k, k, 1, 1, k, sz - 1);
        for (auto &y : yexist) {
            if (y >= k) break;
            int zlo = idx(ll(k) * y);
            int zhi = idx(n / k);
            if (zhi < zlo) break;
            f(k, k, y, y, zlo, zhi);
        }
        for (auto &x : xexist) {
            if (x >= k) break;
            int zlo = idx(ll(k) * x);
            int zhi = idx(n / k);
            if (zhi < zlo) break;
            f(x, x, k, k, zlo, zhi);
        }
        int zlo = idx(ll(k) * k);
        if (zlo < sz) f(k, k, k, k, zlo, sz - 1);
    }
}

template <typename T>
Dir<T> mult(ll n, Dir<T> &a, Dir<T> &b) {
    Dir<T> c(n);
    c.dat.push_back(0);
    auto exec = [&](int x1, int x2, int y1, int y2, int z1, int z2) -> void {
        T add = (a[x2] - a[x1 - 1]) * (b[y2] - b[y1 - 1]);
        c[z1] += add;
        c[z2 + 1] -= add;
    };
    vector<int> xexist, yexist;
    rep(i, 2, a.sz) {
        if (a[i] != a[i - 1]) xexist.push_back(i);
        if (b[i] != b[i - 1]) yexist.push_back(i);
    }
    exec_block(n, exec, xexist, yexist);
    c.dat.pop_back();
    c.pref();
    return c;
}

void solve() {
    ll n;
    scanf("%lld", &n);

    ll SQ = sqrtl(n);
    while (SQ * SQ + SQ <= n) SQ++;
    ll m = n / SQ;
    vector<ll> vs;
    rep(i, 1, m + 1) vs.push_back(n / (n / (i + 1) + 1));
    rrep(i, 1, SQ) vs.push_back(n / i);

    Dir<Fp> a(n), b(n);
    vector<Fp> inp(SZ(vs));
    rep(i, 0, SZ(vs)) {
        int x;
        scanf("%d", &x);
        inp[i] = x;
    }
    rrep(i, 0, SZ(vs) - 1) inp[i + 1] -= inp[i];
    rep(i, 0, SZ(vs)) {
        a.dat[a.idx(vs[i])] = inp[i];
    }
    a.pref();
    rep(i, 0, SZ(vs)) {
        int x;
        scanf("%d", &x);
        inp[i] = x;
    }
    rrep(i, 0, SZ(vs) - 1) inp[i + 1] -= inp[i];
    rep(i, 0, SZ(vs)) {
        b.dat[b.idx(vs[i])] = inp[i];
    }
    b.pref();

    auto c = mult(n, a, b);
    rep(i, 0, SZ(vs)) {
        Fp x = c[c.idx(vs[i])];
        if (i == SZ(vs) - 1)
            printf("%d\n", int(x.get()));
        else
            printf("%d ", int(x.get()));
    }
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) solve();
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
