#define FPS_NO_DEFAULT_ALIASES
#include "../../../p-recursive.cpp"
using mint=LazyMontgomeryModInt<998244353>;
using fps=FormalPowerSeries<mint>;
fps read_poly(int n) { fps f(n); for(auto& x:f) cin>>x; return f; }
template<class V> void print(const V& v) {
  for(size_t i=0;i<v.size();++i) { if(i) cout<<' '; cout<<v[i]; } cout<<'\n';
}
int main() { ios::sync_with_stdio(false); cin.tie(nullptr);
int t,m; cin>>t>>m;
vector<pair<int,int>> q(t); int N=0;
for(auto& [n,k]:q) { cin>>n>>k; N=max({N,n,k}); }
if(m==2) { for(auto [n,k]:q) cout<<(k<=n)<<"\n"; return 0; }
using dmint=ArbitraryLazyMontgomeryModInt<0>; dmint::set_mod(m);
using dfps=FormalPowerSeries<dmint>;
auto fact=p_recursive_table(N,vector<dfps>{{1},{0,-1}},vector<dmint>{1});
auto ifact=p_recursive_table(N,vector<dfps>{{0,1},{-1}},vector<dmint>{1});
for(auto [n,k]:q) cout<<(k<=n?fact[n]*ifact[k]*ifact[n-k]:dmint(0))<<"\n";
}
