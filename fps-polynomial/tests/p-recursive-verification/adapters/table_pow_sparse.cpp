#define FPS_NO_DEFAULT_ALIASES
#include "../../../p-recursive.cpp"
using mint=LazyMontgomeryModInt<998244353>;
using fps=FormalPowerSeries<mint>;
fps read_poly(int n) { fps f(n); for(auto& x:f) cin>>x; return f; }
template<class V> void print(const V& v) {
  for(size_t i=0;i<v.size();++i) { if(i) cout<<' '; cout<<v[i]; } cout<<'\n';
}
int main() { ios::sync_with_stdio(false); cin.tie(nullptr);
int n,k; long long e; cin>>n>>k>>e;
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
print(ans);
}
