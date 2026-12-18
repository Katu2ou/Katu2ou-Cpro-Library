// Library references:
// https://github.com/Katu2ou/Katu2ou-Cpro-Library
// https://github.com/Katu2ou/katu2ou-icpc-regional

/*
  <競技プログラミング用テンプレート | 基本操作>
    型の別名，ループ，整数演算，乱数生成をまとめた提出用テンプレート．
    main は SOLVEFIN が 0 の間 solve() を呼び続ける．1 ケースだけなら solve() 内で SOLVEFIN = 1 とする．

    [使い方]
      ll は long long，LL は符号付き 128 bit 整数．vi，vl は int，ll の vector．pii，pll は同型のペア．
      rep(i,n) は [0,n) を昇順，drep(i,n) は降順に走査する．rep2(i,l,r)，drep2(i,l,r) は [l,r) が対象．
      chmin(a,b)，chmax(a,b) は b によって a を更新したときだけ true を返す．
      gcd(a,b)，lcm(a,b) は最大公約数と最小公倍数．非負整数に使い，lcm(0,0) は避ける．
      b > 0 のとき QUO(a,b) は床関数による商，REM(a,b) は [0,b) の余り．
      POW(a,n) は非負整数乗，modpow(a,n,p) はその剰余，modinv(a,p) は p と互いに素な a の逆元．
      RNG rng; の rng.random_uniform(l,r) は両端を含む [l,r] の一様整数を ll で返す．

    [使用例]
      // solve() 内に記述
      vi a{5, 2, 7};
      int ans = inf;
      rep(i, a.size()) chmin(ans, a[i]);  // ans == 2
      SOLVEFIN = 1;

    [計算量・制約]
      冪乗は O(log(n+2))，最大公約数・最小公倍数・逆元は入力の大きさに対して対数時間．
      法は p >= 2，modpow の底は [0,p) とする．途中の積も型の範囲に収める．
*/

#include <bits/stdc++.h>
using namespace std;

#define rep2(i, m, n) for (int i = (m); i < (n); ++i)
#define rep(i, n) rep2(i, 0, n)
#define drep2(i, m, n) for (int i = (m)-1; i >= (n); --i)
#define drep(i, n) drep2(i, n, 0)
#define all(...) std::begin(__VA_ARGS__), std::end(__VA_ARGS__)
#define INF (long long)1001001001001001001
#define inf 1001001000
#define fi first
#define se second
#define PB push_back

using ll = long long;
using ld = long double;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vl = vector<long long>;
using vvl = vector<vector<long long>>;
using pii = pair<int, int>;
using pll = pair<long long, long long>;
using vpii = vector<pair<int,int>>;
using vpll = vector<pair<long long, long long>>;
using LL = __int128_t;

ll gcd(ll x, ll y) {if (x == 0) return y;	return gcd(y%x, x);} 
ll lcm(ll x, ll y) { __int128_t xx,yy; xx=x; yy=y; __int128_t ans=xx * yy / gcd(x, y); ll ans2=ans; return ans2; }
template<typename T>
T POW(T x, ll n){T ret=1;	while(n>0){		if(n&1) ret=ret*x;		x=x*x;		n>>=1;	}	return ret;}
template<typename T>
T modpow(T a, ll n, T p) {	if(n==0) return (T)1;  if (n == 1) return a % p;  if (n % 2 == 1) return (a * modpow(a, n - 1, p)) % p;  T t = modpow(a, n / 2, p);  return (t * t) % p;}
template<typename T>
T modinv(T a, T m) {	if(m==0)return (T)1;	T b = m, u = 1, v = 0;	while (b) {		T t = a / b;		a -= t * b; swap(a, b);		u -= t * v; swap(u, v);	}	u %= m;	if (u < 0) u += m;	return u;}
ll REM(ll a, ll b){ return (a % b + b) % b;}
ll QUO(ll a, ll b){ return (a - REM(a, b)) / b;}
struct RNG {
    std::mt19937_64 eng;      
    RNG() : eng(std::random_device{}()) {}   
    /// [0, n] の一様乱数を返す
    long long random_uniform(long long a, long long b) {
        std::uniform_int_distribution<long long> dist(a, b);
        return dist(eng);
    }
};
/*
auto start = chrono::steady_clock::now(); //時間計測の開始
auto now = std::chrono::steady_clock::now(); //現在時刻と開始時刻の差を測定
double elapsed = std::chrono::duration<double>(now - start).count(); //時間をdouble型で取得
*/
/*
const int MAXCOMB=510000;
std::vector<mint> FAC(MAXCOMB), FINV(MAXCOMB), INV(MAXCOMB);
void COMinit() {FAC[0] = FAC[1] = 1;FINV[0] = FINV[1] = 1;INV[1] = 1;for (int i = 2; i < MAXCOMB; i++) {FAC[i] = FAC[i - 1] * i;INV[i] = mint(0) - INV[mint::mod() % i] * (mint::mod() / i);FINV[i] = FINV[i - 1] * INV[i];}}
mint COM(int n, int k) {if (n < k) return 0;if (n < 0 || k < 0) return 0;return FAC[n] * FINV[k] * FINV[n - k];}
*/

template <typename T> inline bool chmax(T &a, T b) { return ((a < b) ? (a = b, true) : (false));}
template <typename T> inline bool chmin(T &a, T b) { return ((a > b) ? (a = b, true) : (false));}

/////////////////////////////////////////////////////////////////////////////////////////
int SOLVEFIN = 0;

void solve(){
    
}

signed main(){
	cin.tie(0);
	ios::sync_with_stdio(0);
	cout<<fixed<<setprecision(20);
	while(SOLVEFIN == 0) solve();
}
