#define FPS_NO_DEFAULT_ALIASES
#include "../../../p-recursive.cpp"
using mint=LazyMontgomeryModInt<998244353>;
using fps=FormalPowerSeries<mint>;
fps read_poly(int n) { fps f(n); for(auto& x:f) cin>>x; return f; }
template<class V> void print(const V& v) {
  for(size_t i=0;i<v.size();++i) { if(i) cout<<' '; cout<<v[i]; } cout<<'\n';
}
int main() { ios::sync_with_stdio(false); cin.tie(nullptr);
vector<fps> Q={{0,1},{2,3,-1},{2,1,-3}}; vector<mint> a={1,1};
int t; cin>>t; while(t--) { long long n; cin>>n; cout<<p_recursive_term(n,Q,a)<<"\n"; }
}
