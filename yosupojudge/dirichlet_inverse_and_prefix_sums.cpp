/*
  <Dirichlet Inverse and Prefix Sums>
    Dirichlet 畳み込みに関する逆元の累積和を，N を正整数で割った商ごとに求める．
    単位元の累積和を f の累積和で割り，小さい引数の値から順に結果を復元する．

    [利用方法]
    Dirichlet(N).div(G,F) を使う．F は f の累積和，G は単位元の累積和で，f(1) ≠ 0 を仮定する．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    係数の表現と入出力を katu2ou の LazyMontgomeryModInt に合わせた．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/number_theory/dirichlet_inverse_and_prefix_sums/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    使用ライブラリ  fps-polynomial/formal-power-series.cpp
    https://judge.yosupo.jp/problem/dirichlet_inverse_and_prefix_sums

    [関数の引数と返り値]
      main() → signed  各商を上限としたディリクレ逆元の累積和を出力する．正常終了時は 0．
      floor(T a, T b) → T  第 1 引数を第 2 引数で割った商の床．
      ceil(T x, T y) → T  第 1 引数を第 2 引数で割った商の天井．
      bmod(T x, T y) → T  床除算に対応する x の y による余り．
      divmod(T x, T y) → pair<T, T>  x を y で割った (床商, 余り)．
      SUM(const U& A) → T  配列 A の総和．
      cumsum(vector<U>& A, int off = 1) → vector<T>  A の累積和の列．off で先頭の扱いを指定する．
      integer_kth_root(u64 k, u64 a) → u64  a の k 乗根の床．
      solve() → void  標準入力の数論的関数を処理し，指定された点での累積和を出力する．
      power(S x, ll n)（integer_kth_root 内） → S  x の n 乗．

    S
      operator*=(const S& o) → S&  左辺を更新してその参照を返す．

    Dirichlet
      Dirichlet(u64 N)  上限から整数商の集合を圧縮し，累積和を格納する領域を作る．
      get_index(u64 d) → u32  値 d に対応する商集合の圧縮添字．
      get_floor(u32 i) → u64  添字 i に対応する商集合の値．
      gen_sum_table(F f) → vc<T>  関数 f から商集合上に作る累積和の表．
      convolution(vc<T> F, vc<T> G) → vc<T>  累積和表 F,G に対応するディリクレ畳み込みの累積和表．
      div(vc<T> H, vc<T> F) → vc<T>  H=F∗G を満たす商 G の累積和表．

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

#include <bits/stdc++.h>
#include <vector>
#include <tuple>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <cmath>

using namespace std;

using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;

template <class T>
using vc = vector<T>;

// https://trap.jp/post/1224/
#define FOR1(a) for (ll _ = 0; _ < ll(a); ++_)
#define FOR2(i, a) for (ll i = 0; i < ll(a); ++i)
#define FOR3(i, a, b) for (ll i = a; i < ll(b); ++i)
#define FOR4(i, a, b, c) for (ll i = a; i < ll(b); i += (c))
#define FOR1_R(a) for (ll i = (a) - 1; i >= ll(0); --i)
#define FOR2_R(i, a) for (ll i = (a) - 1; i >= ll(0); --i)
#define FOR3_R(i, a, b) for (ll i = (b) - 1; i >= ll(a); --i)
#define overload4(a, b, c, d, e, ...) e
#define overload3(a, b, c, d, ...) d
#define FOR(...) overload4(__VA_ARGS__, FOR4, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define FOR_R(...) overload3(__VA_ARGS__, FOR3_R, FOR2_R, FOR1_R)(__VA_ARGS__)

#define all(x) x.begin(), x.end()
#define len(x) ll(x.size())
#define elif else if

#define eb emplace_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second

template <typename T>
T floor(T a, T b) {
    return a / b - (a % b && (a ^ b) < 0);
}
template <typename T>
T ceil(T x, T y) {
    return floor(x + y - 1, y);
}
template <typename T>
T bmod(T x, T y) {
    return x - y * floor(x, y);
}
template <typename T>
pair<T, T> divmod(T x, T y) {
    T q = floor(x, y);
    return {q, x - q * y};
}

template <typename T, typename U>
T SUM(const U &A) {
    return std::accumulate(A.begin(), A.end(), T{});
}

template <typename T, typename U>
vector<T> cumsum(vector<U> &A, int off = 1) {
    int N = A.size();
    vector<T> B(N + 1);
    FOR(i, N) {
        B[i + 1] = B[i] + A[i];
    }
    if (off == 0) B.erase(B.begin());
    return B;
}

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
// END: mod/modint.hpp

// BEGIN: nt/dirichlet.hpp

// BEGIN: nt/integer_kth_root.hpp

u64 integer_kth_root(u64 k, u64 a) {
    assert(k >= 1);
    if (a == 0 || a == 1 || k == 1) return a;
    if (k >= 64) return 1;
    if (k == 2) return sqrtl(a);
    if (a == u64(-1)) --a;
    struct S {
        u64 v;
        S &operator*=(const S &o) {
            v = v <= u64(-1) / o.v ? v * o.v : u64(-1);
            return *this;
        }
    };
    auto power = [&](S x, ll n) -> S {
        S v{1};
        while (n) {
            if (n & 1) v *= x;
            x *= x;
            n /= 2;
        }
        return v;
    };
    u64 res = pow(a, nextafter(1 / double(k), 0));
    while (power(S{res + 1}, k).v <= a) ++res;
    return res;
}

struct Dirichlet {
    u64 N;
    u32 t, sq, n;
    Dirichlet(u64 N) : N(N) {
        assert(N <= u64(1) << 50);
        sq = sqrtl(N);
        t = (u64(sq) * sq + sq <= N ? sq : sq - 1);
        n = t + sq + 1;
        // [0,1,...,t,N/sq,...,N/1] (t<sq の場合の sq も両対応)
    };

    inline u32 get_index(u64 d) { return (d <= t ? d : n - u32(double(N) / d)); }

    inline u64 get_floor(u32 i) { return (i <= t ? i : double(N) / (n - i)); }

    template <typename T, typename F>
    vc<T> gen_sum_table(F f) {
        vc<T> S(n);
        FOR(i, 1, n) S[i] = f(get_floor(i));
        return S;
    }

    template <typename T>
    vc<T> convolution(vc<T> F, vc<T> G) {
        assert(len(F) == n && len(G) == n);
        if (N == 1) return {T(0), F[1] * G[1]};
        vc<T> f(n), g(n);
        FOR(i, 1, n) f[i] = F[i] - F[i - 1];
        FOR(i, 1, n) g[i] = G[i] - G[i - 1];

        vc<T> H(n);
        u64 K = integer_kth_root(3, N);
        u64 S = K * K;
        // S 以下であるような商について
        for (u64 a = 1; a <= K; ++a) {
            H[(a * a <= sq ? a * a : n - N / (a * a))] += f[a] * g[a];
            if (a * (a + 1) <= t) {  // a * small = small
                u64 ub = t / a;
                for (u64 b = a + 1; b <= ub; ++b) {
                    H[a * b] += f[a] * g[b] + f[b] * g[a];
                }
            }
            // a * small = large
            {
                u64 q = min<u64>(S / a, t);
                for (u64 b = max(a, t / a) + 1; b <= q; ++b) {
                    H[n - N / (a * b)] += f[a] * g[b] + f[b] * g[a];
                }
            }
            // a * large = large
            if (N / sq <= S / a) {
                u64 p = N / (S / a + 1) + 1;
                for (u64 b = p; b <= sq; ++b) {
                    H[n - N / (a * (N / b))] += f[a] * g[n - b] + g[a] * f[n - b];
                }
            }
        }
        FOR(i, 1, n) H[i] += H[i - 1];
        for (u64 z = 1; N / z > S; ++z) {
            u64 M = N / z;
            u64 ub = sqrtl(M);
            H[n - z] = 0;
            for (u64 a = 1; a <= ub; ++a) {
                int idx = get_index(M / a);
                H[n - z] += f[a] * G[idx] + g[a] * F[idx];
            }
            H[n - z] -= F[ub] * G[ub];
        }
        return H;
    }

    // G=H/F. T は 1/F[1] が正しく計算できてほしい.
    template <typename T>
    vc<T> div(vc<T> H, vc<T> F) {
        assert(len(F) == n && len(H) == n && F[1] != 0);
        if (N == 1) return {T(0), H[1] / F[1]};
        T c = T(1) / F[1];
        for (auto &x : F) x *= c;

        vc<T> f(n), g(n), h(n);
        FOR(i, 1, n) f[i] = F[i] - F[i - 1];
        FOR(i, 1, n) h[i] = H[i] - H[i - 1];

        u64 K = integer_kth_root(3, N);
        u64 S = max<u64>(sq, K * K);
        g[1] = H[1];

        for (u64 i = 2; i < n; ++i) {
            u64 a = get_floor(i);
            if (a > S) break;
            g[i] = h[i] - g[1] * f[i];
            if (a * a <= S) h[get_index(a * a)] -= f[i] * g[i];
            u64 ub = min(i - 1, S / a);
            FOR(b, 2, ub + 1) {
                h[get_index(a * b)] -= f[i] * g[b] + f[b] * g[i];
            }
        }
        vc<T> G = cumsum<T>(g, 0);
        for (u64 z = N / (S + 1); z >= 1; --z) {
            G[n - z] = H[n - z] - g[1] * F[n - z];
            u64 M = N / z;
            u64 ub = sqrtl(M);
            G[n - z] += F[ub] * G[ub];
            for (u64 a = 2; a <= ub; ++a) {
                int idx = get_index(M / a);
                G[n - z] -= f[a] * G[idx] + g[a] * F[idx];
            }
        }
        for (auto &x : G) x *= c;
        c = T(1) / c;
        return G;
    }
};

using mint = LazyMontgomeryModInt<998244353>;
void solve() {
    ll N;
    scanf("%lld", &N);

    Dirichlet DIR(N);
    ll n = DIR.n;
    vc<mint> F(n);
    for (int i = 1; i < n; ++i) {
        int x;
        scanf("%d", &x);
        F[i] = x;
    }
    vc<mint> G(n, 1);
    G[0] = 0;
    F = DIR.div(G, F);
    for (int i = 1; i < n; ++i) {
        if (i > 1) printf(" ");
        printf("%u", F[i].get());
    }
    printf("\n");
}

signed main() {
    int T;
    scanf("%d", &T);
    FOR(T) solve();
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
