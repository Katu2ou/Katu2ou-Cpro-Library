#!/usr/bin/env python3
"""p-recursive.cpp の Library Checker 検証。既存の検証記録とは別に保存する。

python3 verify.py build
python3 verify.py local /path/to/library-checker-problems
python3 verify.py submit

p_recursive_term は Factorial を 1 階と 2 階の漸化式で、
p_recursive_table は二項係数 (素数 mod)・Montmort 数 (任意 mod)・疎な FPS の累乗で検証する。
local は公式全ケース・公式チェッカー、submit は匿名のオンライン提出。
既存 tests/library-checker の生成・提出・検証処理を共有する。
"""
import importlib.util
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
LIB = HERE.parent.parent
HEADER = 'p-recursive.cpp'

# n! は a_n - n a_(n-1) = 0, a_0 = 1。Q_0 が定数で分母を持たない 1 階の場合。
TERM_FACTORIAL = r'''vector<fps> Q={{1},{0,-1}}; vector<mint> a={1};
int t; cin>>t; while(t--) { long long n; cin>>n; cout<<p_recursive_term(n,Q,a)<<"\n"; }'''

# R(n) = a_n - n a_(n-1) として n R(n) + (3n+2) R(n-1) = 0 (n>=2)、つまり
#   n a_n + (-n^2+3n+2) a_(n-1) + (-3n^2+n+2) a_(n-2) = 0。
# Q_0(n) = n は 2 <= n < 998244353 で零にならず、a_0 = a_1 = 1 から n! だけが決まる。
# 2 階・2 次で、定数でない分母の積と行列積の両方を通る。
TERM_FACTORIAL_ORDER2 = r'''vector<fps> Q={{0,1},{2,3,-1},{2,1,-3}}; vector<mint> a={1,1};
int t; cin>>t; while(t--) { long long n; cin>>n; cout<<p_recursive_term(n,Q,a)<<"\n"; }'''

# n! と 1/n! を列挙する。1/n! は n b_n - b_(n-1) = 0 で、Q_0 が定数でない (一括逆元) 経路。
# 法は実行時に決まる素数。ライブラリの modint は奇数の法のみなので m = 2 は直接答える。
TABLE_BINOMIAL = r'''int t,m; cin>>t>>m;
vector<pair<int,int>> q(t); int N=0;
for(auto& [n,k]:q) { cin>>n>>k; N=max({N,n,k}); }
if(m==2) { for(auto [n,k]:q) cout<<(k<=n)<<"\n"; return 0; }
using dmint=ArbitraryLazyMontgomeryModInt<0>; dmint::set_mod(m);
using dfps=FormalPowerSeries<dmint>;
auto fact=p_recursive_table(N,vector<dfps>{{1},{0,-1}},vector<dmint>{1});
auto ifact=p_recursive_table(N,vector<dfps>{{0,1},{-1}},vector<dmint>{1});
for(auto [n,k]:q) cout<<(k<=n?fact[n]*ifact[k]*ifact[n-k]:dmint(0))<<"\n";'''

# 撹乱順列 D_n - (n-1) D_(n-1) - (n-1) D_(n-2) = 0, D_0 = 1, D_1 = 0。
# Q_0 = 1 なので逆元を使わず、法が合成数でも列挙できる。
RING = r'''struct ZM { // 任意の法 (合成数を含む) の剰余環。逆元は持たない。
  static inline unsigned mod = 1;
  unsigned v = 0;
  ZM() {}
  ZM(long long x) { x %= (long long)mod; if (x < 0) x += mod; v = (unsigned)x; }
  ZM& operator+=(const ZM& o) { v += o.v; if (v >= mod) v -= mod; return *this; }
  ZM& operator-=(const ZM& o) { if (v < o.v) v += mod; v -= o.v; return *this; }
  ZM& operator*=(const ZM& o) { v = (unsigned)((unsigned long long)v*o.v%mod); return *this; }
  ZM operator+(const ZM& o) const { return ZM(*this) += o; }
  ZM operator-(const ZM& o) const { return ZM(*this) -= o; }
  ZM operator*(const ZM& o) const { return ZM(*this) *= o; }
  ZM operator-() const { return ZM() - *this; }
  bool operator==(const ZM& o) const { return v == o.v; }
  bool operator!=(const ZM& o) const { return v != o.v; }
  ZM inverse() const { abort(); } // Q_0 = 1 なので呼ばれない
};
'''
TABLE_MONTMORT = r'''int n; unsigned m; cin>>n>>m;
if(m==1) { print(vector<int>(n)); return 0; } // 零環では Q_0 も零多項式になる
ZM::mod=m;
auto d=p_recursive_table(n,vector<FormalPowerSeries<ZM>>{{1},{1,-1},{1,-1}},vector<ZM>{1,0});
for(int i=1;i<=n;++i) { if(i>1) cout<<' '; cout<<d[i].v; } cout<<"\n";'''

# f = x^v h (h_0 != 0), g = h^e は h g' = e h' g を満たすので
#   sum_j h_j (i-(e+1)j) g_(i-j) = 0 (i>=1、負の添字の項は 0)。
# d = deg h として b_t = g_(t-d) とずらすと、初期項 b_0..b_(d-1) = 0, b_d = h_0^e、t>=d+1 で
#   sum_j h_j (t-d-(e+1)j) b_(t-j) = 0。
# 階数 d は 10^6 近くになるが、零多項式でない Q_j は K<=10 個しかない。
TABLE_POW_SPARSE = r'''int n,k; long long e; cin>>n>>k>>e;
vector<int> deg(k); vector<mint> coef(k);
for(int i=0;i<k;++i) cin>>deg[i]>>coef[i];
vector<mint> ans(n);
if(e==0) { ans[0]=1; print(ans); return 0; }
if(k==0) { print(ans); return 0; }
int v=deg[0];
if(v>0 && e>(n-1)/v) { print(ans); return 0; }
int shift=int(v*e), len=n-shift, d=deg[k-1]-v;
vector<fps> Q(d+1);
for(int i=0;i<k;++i) { int j=deg[i]-v; Q[j]={-coef[i]*(mint(d)+(mint(e)+mint(1))*mint(j)),coef[i]}; }
vector<mint> a(d+1); a[d]=coef[0].pow(e);
auto b=p_recursive_table((long long)d+len-1,Q,a);
for(int i=0;i<len;++i) ans[shift+i]=b[d+i];
print(ans);'''


def module(name):
    path = HERE.parent/'library-checker'/(name+'.py')
    spec = importlib.util.spec_from_file_location('prec_'+name, path)
    obj = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(obj)
    obj.HERE, obj.LIB = HERE, LIB
    return obj


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('build','local','submit'):
        raise SystemExit(__doc__)
    mode = sys.argv[1]
    if mode == 'build':
        obj = module('build')
        obj.TASKS = []
        term = ['p_recursive_term','polynomial_matrix_product_bsgs','polynomial_product_bsgs']
        obj.task('term_factorial','factorial',HEADER,term,TERM_FACTORIAL)
        obj.task('term_factorial_order2','factorial',HEADER,term,TERM_FACTORIAL_ORDER2)
        obj.task('table_binomial','binomial_coefficient_prime_mod',HEADER,
                 ['p_recursive_table'],TABLE_BINOMIAL)
        obj.task('table_montmort','montmort_number_mod',HEADER,
                 ['p_recursive_table'],TABLE_MONTMORT,prelude=RING)
        obj.task('table_pow_sparse','pow_of_formal_power_series_sparse',HEADER,
                 ['p_recursive_table'],TABLE_POW_SPARSE)
        obj.main()
    elif mode == 'local':
        if len(sys.argv) != 3:
            raise SystemExit('Usage: verify.py local /path/to/library-checker-problems')
        obj = module('run-local')
        sys.argv = [sys.argv[0],sys.argv[2],'--full','--cache','/tmp/katu2ou-p-recursive-lc-build']
        obj.main()
    else:
        obj = module('submit')
        obj.RESULT = HERE/'online-results.json'
        sys.argv = [sys.argv[0]]
        obj.main()


if __name__ == '__main__':
    main()
