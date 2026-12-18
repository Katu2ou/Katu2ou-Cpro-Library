/*
  <Discrete Logarithm (Fixed Mod)>
    素数 p と原始根 g を固定し，多数の x について g^k ≡ x (mod p) となる最小非負の k を求める．
    Farey 近似で小さい整数に帰着し，前計算した対数を利用する．

    [利用方法]
    法を設定し fast_ln_preproc(g) で準備してから fast_dis_ln(x) を呼ぶ．p=3 は直接処理する．

    [移植元]
    Library Checker の公開実装を単体実行用に編集し，日本語の解説を追加した．
    同梱の bsdsdblib の依存ヘッダを展開した．
    https://github.com/yosupo06/library-checker-problems/blob/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3/number_theory/discrete_logarithm_fixed_mod/sol/correct.cpp
    Apache License 2.0 の全文を末尾に収録．
    https://judge.yosupo.jp/problem/discrete_logarithm_fixed_mod

    [関数の引数と返り値]
      main() → int  固定した原始根を底とする各入力の離散対数を出力する．正常終了時は 0．
      qpow(T x, U y, const T& mul_iden = 1) → T  mul_iden を乗法単位元として求める x の y 乗．
      operator<<(ostream& out, __u128 x) → ostream&  値を出力して出力ストリームを返す．
      operator<<(ostream& out, __i128 x) → ostream&  値を出力して出力ストリームを返す．

    numtheo::ModIntBase
      set_mod(val_t p) → void  法を設定する．変更前の値は再利用しない．
      mod() → val_t  現在の法．
      ModIntBase()  既定の初期状態を作る．
      ModIntBase(T v, bool need_mod = true)  指定した整数から剰余類を作る．
      read_by_mod() → void  入力の 10 進整数を読みながら剰余に変換して自身に代入する．
      value() → val_t  通常の整数表示に戻した非負の剰余．
      operator>>(istream& in, Derived& x) → istream&  値を読み込んで入力ストリームを返す．
      operator+ / operator- / operator*(Derived x) → Derived  法の下での演算結果．
      operator+= / operator-= / operator*=(Derived x) → Derived&  左辺を更新してその参照を返す．
      operator-() → Derived  符号を反転した値．
      operator== / operator!=(Derived x, Derived y) → bool  左右の値を比較した真偽値．

    ds
      hash64(u64 x) → u64  キー x を混合した 64 bit ハッシュ値．
      hash(T x) → u64  キー x を混合した 64 bit ハッシュ値．

    ds::hash_table
      id(u64 x) → u32  x に対応する初期バケット番号．
      key_pos(key_t k) → u32  キー k の格納位置または挿入位置．
      hash_table()  既定の初期状態を作る．
      size() → u32  要素数．
      exists(key_t k) → bool  キー k が存在するか．
      operator[](key_t k) → val_t&  キー k の値への参照．未登録なら要素を作る．

    numtheo
      miller_rabin(T x) → bool  x が素数か．
      pollard_rho(T x) → T  x の非自明な因子を探索した値．
      f(MI _x)（pollard_rho 内） → MI  ρ 法の反復写像による次の値．
      prime_factors(T x, vector<T>& ret) → void
        x の素因数を求める．ret を渡す版はそこに格納し，戻り値のある版は指数との組を返す．
      prime_factors(T x) → vector<pair<T, u32>>
        x の素因数を求める．ret を渡す版はそこに格納し，戻り値のある版は指数との組を返す．
      phi(T x) → T  x 以下で x と互いに素な正整数の個数．
      dis_log(ModIntPr<P, _64> a, ModIntPr<P, _64> b) → optional<conditional_t<_64, u64, u32>>
        a^k=b を満たす指数．解なしは nullopt．
      dis_logs(ModIntPr<P, _64> a, const vector<ModIntPr<P, _64>>& b) → vector<optional<conditional_t<_64, u64, u32>>>
        複数の離散対数の解を入力順に並べた列．解なしの要素は nullopt．
      euler_sieve(u32 N) → void  N までを線形篩で前計算する．
      fast_ln_preproc(ModIntPr<P, _64> g) → void  原始根 g を底とする離散対数表を用意する．
      fast_dis_ln(ModIntPr<P, _64> x) → conditional_t<_64, u64, u32>  前計算した底での x の離散対数．

    farey_tech_hpp::aux
      preproc() → void  離散対数の計算用に分数近似の情報を前計算する．
      get(val_t x) → pair<u32, i32>  x に対応する分数近似用の係数の組．
*/

#include <iostream>

#include <algorithm>
#include <cstdint>
#include <string>
#include <iostream>
#include <type_traits>

using u8 = uint8_t;
using i8 = int8_t;
using u16 = uint16_t;
using i16 = int16_t;
using u32 = uint32_t;
using i32 = int32_t;
using u64 = uint64_t;
using i64 = int64_t;
using __u128 = __uint128_t;
using __i128 = __int128_t;

std::ostream &operator<<(std::ostream &out, __u128 x) {
    if (x == 0) {
        out << "0";
        return out;
    }
    std::string _o;
    while (x != 0) {
        _o += char((x % 10) | 48);
        x /= 10;
    }
    std::reverse(_o.begin(), _o.end());
    out << _o;
    return out;
}
std::ostream &operator<<(std::ostream &out, __i128 x) {
    if (x < 0) {
        out << "-";
        x *= -1;
    }
    out << static_cast<__u128>(x);
    return out;
}

namespace i128 {
// type traits
template <class T>
struct make_unsigned {
    using type = std::make_unsigned_t<T>;
};
template <>
struct make_unsigned<__int128_t> {
    using type = __uint128_t;
};
template <class T>
using make_unsigned_t = typename make_unsigned<T>::type;
template <class T>
struct make_signed {
    using type = std::make_signed_t<T>;
};
template <>
struct make_signed<__uint128_t> {
    using type = __int128_t;
};
template <class T>
using make_signed_t = typename make_signed<T>::type;
template <class T>
struct up {
    using type = void;
};
template <>
struct up<u8> {
    using type = u16;
};
template <>
struct up<u16> {
    using type = u32;
};
template <>
struct up<u32> {
    using type = u64;
};
template <>
struct up<u64> {
    using type = __u128;
};
template <>
struct up<i8> {
    using type = i16;
};
template <>
struct up<i16> {
    using type = i32;
};
template <>
struct up<i32> {
    using type = i64;
};
template <>
struct up<i64> {
    using type = __i128;
};
template <class T>
using up_t = typename up<T>::type;
}  // namespace i128

template <class T, class U>
T qpow(T x, U y, const T &mul_iden = 1) {
    T ret = mul_iden;
    while (y) {
        if (y & 1) {
            ret *= x;
        }
        x *= x;
        y >>= 1;
    }
    return ret;
}

#define __func_str__ static_cast<std::string>(__func__)

namespace numtheo {
constexpr i64 modint_inner = -2000000000;
template <class Derived, i64 P, bool _64 = false>
class ModIntBase {
    /*
    lt 0 for dynamic, lt -1e9 for internal use
    occupied P shown below:
    1	dis_log.hpp > ord
    2	excrt.hpp > excrt(T, T, T, T)
    3	pollard_rho.hpp > miller_rabin
    4	pollard_rho.hpp > pollard_rho
    5	prim_root.hpp > is_prim_root
    6	square_decomp_2.hpp > sqdecomp2_m4e1
    */
   public:
    using val_t = std::conditional_t<_64, u64, u32>;
    using mul_t = i128::up_t<val_t>;

   protected:
    val_t val;
    inline static val_t dyn_mod = 0;

   public:
    static void set_mod(val_t p) {
        static_assert(P < 0);
        dyn_mod = p;
    }
    static val_t mod() {
        if (P < 0) {
            return dyn_mod;
        }
        return P;
    }
    ModIntBase() : val(0) {}
    template <class T>
    ModIntBase(T v, bool need_mod = true)
        : val(static_cast<val_t>(need_mod ? (v < 0 ? mod() - (-v) % mod() : v % mod()) : v)) {}
    void read_by_mod() {
        std::string s;
        std::cin >> s;
        val = 0;
        for (char c : s) {
            val = (static_cast<mul_t>(val) * 10 + (c ^ 48)) % mod();
        }
    }
    friend std::istream &operator>>(std::istream &in, Derived &x) {
        in >> x.val;
        return in;
    }
    val_t value() const { return val; }
    Derived operator+(Derived x) const {
        Derived ret;
        ret.val = val + x.val;
        if (ret.val >= mod()) {
            ret.val -= mod();
        }
        return ret;
    }
    Derived &operator+=(Derived x) {
        val += x.val;
        if (val >= mod()) {
            val -= mod();
        }
        return static_cast<Derived &>(*this);
    }
    Derived operator-() const {
        Derived ret;
        ret.val = mod() - val;
        return ret;
    }
    Derived operator-(Derived x) const {
        Derived ret;
        ret.val = val + mod() - x.val;
        if (ret.val >= mod()) {
            ret.val -= mod();
        }
        return ret;
    }
    Derived &operator-=(Derived x) {
        val += mod() - x.val;
        if (val >= mod()) {
            val -= mod();
        }
        return static_cast<Derived &>(*this);
    }
    Derived operator*(Derived x) const {
        return static_cast<Derived>(static_cast<mul_t>(val) * x.val);
    }
    Derived &operator*=(Derived x) {
        val = static_cast<val_t>(static_cast<mul_t>(val) * x.val % mod());
        return static_cast<Derived &>(*this);
    }
    friend bool operator==(Derived x, Derived y) { return x.val == y.val; }
    friend bool operator!=(Derived x, Derived y) { return x.val != y.val; }
};
template <i64 P, bool _64>
class ModIntPr : public ModIntBase<ModIntPr<P, _64>, P, _64> {  // P prime
   private:
    using Base = ModIntBase<ModIntPr<P, _64>, P, _64>;
    using Base::Base;

   public:
    using Base::mod;
    using Base::set_mod;
    using typename Base::mul_t;
    using typename Base::val_t;
};
template <i64 P, bool _64>
class ModInt : public ModIntBase<ModInt<P, _64>, P, _64> {
   private:
    using Base = ModIntBase<ModInt<P, _64>, P, _64>;
    using Base::Base;

   public:
    using Base::mod;
    using Base::set_mod;
    using typename Base::mul_t;
    using typename Base::val_t;
};
template <i64 P>
using ModIntPr32 = ModIntPr<P, false>;
template <i64 P>
using ModIntPr64 = ModIntPr<P, true>;
template <i64 P>
using ModInt32 = ModInt<P, false>;
template <i64 P>
using ModInt64 = ModInt<P, true>;
}  // namespace numtheo

#include <cmath>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

#include <cmath>
#include <numeric>
#include <optional>
#include <vector>

#include <array>
#include <bitset>
#include <random>

namespace ds {
const u64 hash_rnum = 0x137891695f3759df;
u64 hash64(u64 x) {
    x ^= (x >> 31);
    x *= (hash_rnum ^ 1145141919810);
    x ^= (x << 29);
    x *= (hash_rnum ^ 0x1145141919810);
    x ^= (x >> 23);
    x *= (x ^ hash_rnum);
    x ^= (x << 37);
    return x;
}
template <class T>
u64 hash(T x) {
    if constexpr (std::is_same_v<T, unsigned __int128>) {
        return hash64(static_cast<u64>(x)) ^ hash64(static_cast<u64>(x >> 64));
    } else {
        return hash64(x);
    }
}
template <class key_t, class val_t, u32 N = 4194304>
class hash_table {
   private:
    u32 _size;
    std::bitset<N> occupied;
    std::vector<key_t> key;
    std::vector<val_t> val;
    u32 id(u64 x) const { return (x & (N - 1)); }
    u32 key_pos(key_t k) const {
        u32 ret = id(hash(k));
        while (occupied[ret] && key[ret] != k) {
            ret = ((ret + 1) & (N - 1));
        }
        return ret;
    }

   public:
    hash_table() : key(N), val(N) {}
    u32 size() const { return _size; }
    bool exists(key_t k) const { return key[key_pos(k)] == k; }
    val_t &operator[](key_t k) {
        u32 ind = key_pos(k);
        if (occupied[ind] == false) {
            occupied[ind] = true;
            ++_size;
        }
        key[ind] = k;
        return val[ind];
    }
};
}  // namespace ds

#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

namespace numtheo {
template <class T>
bool miller_rabin(T x) {
    using MI = ModInt<modint_inner + 3, std::is_same_v<T, u64>>;  // mod : x
    MI::set_mod(x);
    if (x == 1) {
        return false;
    }
    if (!(x & 1)) {
        return x == 2;
    }
    T t = (std::is_same_v<T, u64> ? __builtin_ctzll(x - 1) : __builtin_ctz(x - 1)),
      u = (x - 1) >> t;
    std::vector<T> a_list;
    if (std::is_same_v<T, u64>) {
        a_list = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    } else {
        a_list = {2, 7, 61};
    }
    for (T a : a_list) {
        a %= x;
        if (a == 0) {
            continue;
        }
        if (std::gcd(a, x) != 1) {
            return false;
        }
        MI v = qpow(MI(a, false), u, MI(1, false));
        if (v.value() == 1) {
            continue;
        }
        bool nfound = false;
        for (u32 s = 0; s < t; ++s) {
            if (v.value() == x - 1) {
                nfound = true;
                break;
            }
            v *= v;
        }
        if (nfound == false) {
            return false;
        }
    }
    return true;
}
template <class T>
T pollard_rho(T x) {
    using MI = ModInt<modint_inner + 4, std::is_same_v<T, u64>>;  // mod : x
    MI::set_mod(x);
    if (!(x & 1)) {
        return 2;
    }
    MI c;
    std::conditional_t<std::is_same_v<T, u64>, std::mt19937_64, std::mt19937> rndc(
        std::random_device{}());
    while (true) {
        c = MI(rndc() % (x - 1) + 1, false);
        auto f = [c](MI _x) -> MI { return _x * _x + c; };
        MI s = MI(0, false), t = MI(0, false), prod = MI(1, false);
        for (u32 k = 1;; ++k) {
            u32 counter = 0;
            for (u32 step = 0; !(step >> k); ++step) {
                t = f(t);
                prod *= s - t;
                ++counter;
                if (counter == 128) {
                    T g = std::gcd(prod.value(), x);
                    if (g == x) {
                        goto newc;
                    }
                    if (g != 1) {
                        return g;
                    }
                    counter = 0;
                }
            }
            T g = std::gcd(prod.value(), x);
            if (g == x) {
                goto newc;
            }
            if (g != 1) {
                return g;
            }
            s = t;
        }
    newc:;
    }
}
template <class T>
void prime_factors(T x, std::vector<T> &ret) {
    if (x <= 1) {
        return;
    }
    if (miller_rabin(x)) {
        ret.emplace_back(x);
        return;
    }
    T fact = pollard_rho(x);
    prime_factors(fact, ret);
    prime_factors(x / fact, ret);
    return;
}
template <class T>
std::vector<std::pair<T, u32>> prime_factors(T x) {
    std::vector<T> ret1;
    prime_factors(x, ret1);
    std::sort(ret1.begin(), ret1.end());
    std::vector<std::pair<T, u32>> ret;
    for (T i : ret1) {
        if (ret.empty() || i != ret.back().first) {
            ret.emplace_back(i, 1);
        } else {
            ++ret.back().second;
        }
    }
    return ret;
}
}  // namespace numtheo

namespace numtheo {
template <class T>
T phi(T x) {
    auto prf = prime_factors(x);
    for (auto i : prf) {
        x = x / i.first * (i.first - 1);
    }
    return x;
}
}  // namespace numtheo

namespace numtheo {
template <i64 P, bool _64>
std::optional<std::conditional_t<_64, u64, u32>> dis_log(ModIntPr<P, _64> a, ModIntPr<P, _64> b) {
    using MIP = ModIntPr<P, _64>;
    using val_t = typename MIP::val_t;
    using mul_t = typename MIP::mul_t;
    u32 B = static_cast<u32>(std::sqrt(MIP::mod())) + 2;
    MIP a_to_y = 1;
    ds::hash_table<val_t, val_t> bay2y;
    for (u32 y = 0; y < B; ++y, a_to_y *= a) {
        bay2y[(b * a_to_y).value()] = y;
    }
    MIP a_to_B = a_to_y, a_to_B_to_x = a_to_B;
    for (u32 x = 1; x <= B; ++x, a_to_B_to_x *= a_to_B) {
        if (bay2y.exists(a_to_B_to_x.value()) == true) {
            return static_cast<mul_t>(B) * x - bay2y[a_to_B_to_x.value()];
        }
    }
    return std::nullopt;
}
template <i64 P, bool _64>
std::vector<std::optional<std::conditional_t<_64, u64, u32>>> dis_logs(
    ModIntPr<P, _64> a, const std::vector<ModIntPr<P, _64>> &b) {
    using MIP = ModIntPr<P, _64>;
    using val_t = typename MIP::val_t;
    using mul_t = typename MIP::mul_t;
    u32 B = static_cast<u32>(std::sqrt(MIP::mod() / b.size())) + 2;
    u32 xlim = static_cast<u32>(MIP::mod() / B) + 3;
    MIP a_to_B = qpow(a, B, MIP(1, false)), a_to_B_to_x = a_to_B;
    ds::hash_table<val_t, val_t> aBx2x;
    for (u32 x = 1; x <= xlim; ++x, a_to_B_to_x *= a_to_B) {
        if (aBx2x.exists(a_to_B_to_x.value()) == false) {
            aBx2x[a_to_B_to_x.value()] = x;
        }
    }
    std::vector<std::optional<val_t>> ret(b.size(), std::nullopt);
    MIP a_to_y = 1;
    for (u32 y = 0; y < B; ++y, a_to_y *= a) {
        for (u32 i = 0; i < ret.size(); ++i) {
            val_t bayv = (b[i] * a_to_y).value();
            if (aBx2x.exists(bayv) == false) {
                continue;
            }
            val_t cura = static_cast<val_t>(static_cast<mul_t>(aBx2x[bayv]) * B - y);
            if (ret[i].has_value() == false) {
                ret[i] = cura;
            } else {
                ret[i] = std::min(ret[i].value(), cura);
            }
        }
    }
    return ret;
}
}  // namespace numtheo

#include <numeric>
#include <vector>

namespace numtheo {
std::vector<u32> primes, mpf;
u32 enumerated_prime;
void euler_sieve(u32 N) {
    if (mpf.size() > N) {
        return;
    }
    primes.clear();
    mpf.resize(N + 1);
    std::iota(mpf.begin(), mpf.end(), 0);
    enumerated_prime = N;
    for (u32 i = 2; i <= N; ++i) {
        if (mpf[i] == i) {
            primes.emplace_back(i);
        }
        for (u32 j : primes) {
            u64 k = static_cast<u64>(i) * j;
            if (k > N) {
                break;
            }
            mpf[k] = j;
            if (i % j == 0) {
                break;
            }
        }
    }
}
}  // namespace numtheo

namespace farey_tech_hpp {
template <i64 P, bool _64>
struct aux {
    using val_t = std::conditional_t<_64, u64, u32>;
    inline static u32 cbrt_log, cbrt, cbrt2;
    inline static bool enable = false;
    inline static std::vector<std::pair<u32, u32>> far, pre, suc;
    static void preproc() {
        using MIP = numtheo::ModIntPr<P, _64>;
        if (enable == true) {
            return;
        }
        enable = true;
        cbrt_log = (31 ^ __builtin_clz(static_cast<u32>(std::cbrt(MIP::mod()) + 1))) + 1;
        cbrt = 1 << cbrt_log, cbrt2 = 1 << (cbrt_log << 1);
        far.assign(cbrt2 + 1, std::make_pair(0, 0));
        for (u32 p = 0; p <= cbrt; ++p) {
            for (u32 q = (p == 1 ? 1 : p + 1); q <= cbrt; ++q) {
                u32 cur = static_cast<u32>((static_cast<u64>(p) << (aux::cbrt_log << 1)) / q);
                if (aux::far[cur].second == 0) {
                    aux::far[cur] = std::make_pair(p, q);
                }
            }
        }
        pre = far;
        for (auto it = pre.begin(); it != pre.end(); ++it) {
            if (it->second == 0) {
                *it = *std::prev(it);
            }
        }
        suc = far;
        for (auto it = std::prev(suc.end()); it != std::prev(suc.begin()); --it) {
            if (it->second == 0) {
                *it = *std::next(it);
            }
        }
    }
    static std::pair<u32, i32> get(val_t x) {
        using MIP = numtheo::ModIntPr<P, _64>;
        u32 cur = static_cast<u32>((static_cast<u64>(x) << (cbrt_log << 1)) / MIP::mod());
        u32 q;
        i32 t = static_cast<i32>(static_cast<i64>(x) * pre[cur].second -
                                 static_cast<i64>(MIP::mod()) * pre[cur].first);
        if (static_cast<u32>(std::abs(t)) <= cbrt2) {
            q = pre[cur].second;
        } else {
            q = suc[cur].second;
            t = static_cast<i32>(static_cast<i64>(x) * q -
                                 static_cast<i64>(MIP::mod()) * suc[cur].first);
        }
        return std::make_pair(q, t);
    }
    inline static std::vector<numtheo::ModIntPr<P, _64>> inv_v;
    inline static std::vector<val_t> ln_table;
    inline static numtheo::ModIntPr<P, _64> g;
};
}  // namespace farey_tech_hpp

namespace numtheo {
template <i64 P, bool _64>
void fast_ln_preproc(ModIntPr<P, _64> g) {
    using MIP = ModIntPr<P, _64>;
    using aux = farey_tech_hpp::aux<P, _64>;
    aux::preproc();
    aux::g = g;
    // ln for <=sqrt primes
    aux::ln_table.resize(aux::cbrt2 + 1);
    u32 sqrtP = static_cast<u32>(std::sqrt(MIP::mod())) + 2;
    euler_sieve(sqrtP);
    std::vector<MIP> pr;
    for (u32 i : primes) {
        if (i <= sqrtP) {
            pr.emplace_back(i);
        } else {
            break;
        }
    }
    auto prln = dis_logs(g, pr);
    for (u32 i = 0; i < pr.size(); ++i) {
        if (prln[i].has_value() == false) {
            throw std::invalid_argument(__func_str__ + " : g is not a primitive root");
        }
        aux::ln_table[primes[i]] = prln[i].value();
    }
    aux::ln_table[1] = 0;
    // ln for <=sqrt
    for (u32 i = 4; i <= sqrtP; ++i) {
        if (mpf[i] == i) {
            continue;
        }
        aux::ln_table[i] = aux::ln_table[mpf[i]] + aux::ln_table[i / mpf[i]];
        if (aux::ln_table[i] >= MIP::mod() - 1) {
            aux::ln_table[i] -= MIP::mod() - 1;
        }
    }
    // ln for <=cbrt2
    for (u32 i = sqrtP + 1; i <= aux::cbrt2; ++i) {
        u32 k = MIP::mod() / i, r = MIP::mod() % i;
        aux::ln_table[i] = static_cast<typename MIP::val_t>(
            (static_cast<u64>((MIP::mod() - 1) >> 1) + aux::ln_table[r] + (MIP::mod() - 1) -
             aux::ln_table[k]) %
            (MIP::mod() - 1));
    }
}
template <i64 P, bool _64>
std::conditional_t<_64, u64, u32> fast_dis_ln(ModIntPr<P, _64> x) {
    using MIP = ModIntPr<P, _64>;
    using aux = farey_tech_hpp::aux<P, _64>;
    auto [q, t] = aux::get(x.value());
    return static_cast<typename MIP::val_t>(
        (static_cast<u64>(t > 0 ? aux::ln_table[t] : ((MIP::mod() - 1) >> 1) + aux::ln_table[-t]) +
         (MIP::mod() - 1) - aux::ln_table[q]) %
        (MIP::mod() - 1));
}
}  // namespace numtheo

using MIP = numtheo::ModIntPr32<-1>;

int main() {
    u32 p;
    scanf("%u", &p);
    u32 gval;
    scanf("%u", &gval);
    // For p = 3 the Farey approximation can have denominator p.
    if (p != 3) {
        MIP::set_mod(p);
        numtheo::fast_ln_preproc(MIP(gval));
    }
    u32 n;
    scanf("%u", &n);
    while (n--) {
        u32 xval;
        scanf("%u", &xval);
        // For p = 3 the only primitive root is 2: 2^0 = 1 and 2^1 = 2.
        std::cout << (p == 3 ? xval - 1 : numtheo::fast_dis_ln(MIP(xval))) << '\n';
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
