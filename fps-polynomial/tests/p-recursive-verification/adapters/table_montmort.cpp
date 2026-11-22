#define FPS_NO_DEFAULT_ALIASES
#include "../../../p-recursive.cpp"
using mint=LazyMontgomeryModInt<998244353>;
using fps=FormalPowerSeries<mint>;
fps read_poly(int n) { fps f(n); for(auto& x:f) cin>>x; return f; }
template<class V> void print(const V& v) {
  for(size_t i=0;i<v.size();++i) { if(i) cout<<' '; cout<<v[i]; } cout<<'\n';
}
struct ZM { // 任意の法 (合成数を含む) の剰余環。逆元は持たない。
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
int main() { ios::sync_with_stdio(false); cin.tie(nullptr);
int n; unsigned m; cin>>n>>m;
if(m==1) { print(vector<int>(n)); return 0; } // 零環では Q_0 も零多項式になる
ZM::mod=m;
auto d=p_recursive_table(n,vector<FormalPowerSeries<ZM>>{{1},{1,-1},{1,-1}},vector<ZM>{1,0});
for(int i=1;i<=n;++i) { if(i>1) cout<<' '; cout<<d[i].v; } cout<<"\n";
}
