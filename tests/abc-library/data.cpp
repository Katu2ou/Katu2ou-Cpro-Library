#include "../../data-structure/dynamic-segment-tree.cpp"
#include "../../data-structure/dual-segment-tree.cpp"
#include "../../data-structure/sparse-table.cpp"
#include "../../data-structure/xor-basis.cpp"
#include <climits>
#include <iostream>
#include <random>
#include <set>
#include <string>
using namespace std;

int min_op(int a,int b) { return min(a,b); }
string concat(string a,string b) { return a+b; }
string empty_string() { return {}; }
using F=pair<unsigned,unsigned>;
unsigned apply_f(F f,unsigned x) { return f.first*x+f.second; }
F compose(F f,F g) { return {f.first*g.first,apply_f(f,g.second)}; }
F id_f() { return {1,0}; }

int main() {
    mt19937 rng(634212);
    DynamicSegmentTree<string,concat,empty_string> st(LLONG_MIN,LLONG_MAX);
    st.set(LLONG_MIN,"l");
    st.set(LLONG_MAX-1,"r");
    assert(st.all_prod()=="lr" && st.get(LLONG_MIN)=="l");
    vector<string> a(40);
    for (int i=0;i<5000;++i) {
        int x=rng()%40;
        string v(1,char('a'+rng()%26));
        if (rng()%2) { st.set(x-20,v); a[x]=v; }
        else { st.multiply(x-20,v); a[x]+=v; }
        int l=rng()%41,r=rng()%41;
        if (l>r) swap(l,r);
        string s;
        for (int j=l;j<r;++j) s+=a[j];
        assert(st.get(x-20)==a[x] && st.prod(l-20,r-20)==s);
    }
    for (int n=0;n<80;++n) {
        vector<int> values(n);
        for (int& x:values) x=rng()%100;
        SparseTable<int,min_op> sp(values);
        for (int l=0;l<n;++l) for (int r=l+1;r<=n;++r)
            assert(sp.prod(l,r)==*min_element(values.begin()+l,values.begin()+r));
        vector<unsigned> b(n,1);
        DualSegmentTree<unsigned,F,apply_f,compose,id_f> dual(b);
        for (int q=0;q<500;++q) {
            int l=rng()%(n+1),r=rng()%(n+1);
            if (l>r) swap(l,r);
            if (l<n && q%4==0) {
                b[l]=rng();
                dual.set(l,b[l]);
            } else {
                F f{rng()%5,rng()};
                dual.apply(l,r,f);
                for (int j=l;j<r;++j) b[j]=apply_f(f,b[j]);
            }
            for (int j=0;j<n;++j) assert(dual.get(j)==b[j]);
        }
    }
    XorBasis<> full;
    for (int j=0;j<64;++j) assert(full.insert(1ULL<<j));
    assert(full.kth_smallest(ULLONG_MAX)==ULLONG_MAX && full.rank()==64);
    for (int run=0;run<500;++run) {
        XorBasis<unsigned> lhs,rhs;
        set<unsigned> vals{0};
        for (int j=0;j<run%13;++j) {
            unsigned v=rng()%1024;
            if (j%2) lhs.insert(v);
            else rhs.insert(v);
            auto old=vals;
            for (unsigned x:old) vals.insert(x^v);
        }
        lhs.merge(rhs);
        assert((1u<<lhs.rank())==vals.size());
        unsigned k=0,lo=UINT_MAX,hi=0,y=rng();
        for (unsigned x:vals) {
            assert(lhs.kth_smallest(k++)==x);
            lo=min(lo,y^x); hi=max(hi,y^x);
        }
        assert(!lhs.kth_smallest(k) && lhs.max_xor(y)==hi && lhs.min_xor(y)==lo);
        for (unsigned x=0;x<1024;++x) assert(lhs.contains(x)==bool(vals.count(x)));
    }
    cout<<"data OK\n";
}
