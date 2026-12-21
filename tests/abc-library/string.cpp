#include "../../string/kmp.cpp"
#include "../../string/aho-corasick.cpp"
#include "../../string/suffix-automaton.cpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <set>
using namespace std;

int main() {
    mt19937 rng(41258);
    auto gen=[&](int n) {
        string s;
        while (n--) s+=char('a'+rng()%3);
        return s;
    };
    assert(KMP("ababab").period()==2);
    assert(KMP(vector<int>{1,2,1}).search({1,2,1,2,1})==vector<int>({0,2}));
    for (int q=0;q<700;++q) {
        string s=gen(rng()%24);
        SuffixAutomaton sam;
        set<string> words;
        for (int i=0;i<int(s.size());++i) {
            sam.extend(s[i]);
            for (int j=0;j<=i;++j) words.insert(s.substr(j,i-j+1));
            assert(sam.distinct()==(long long)words.size());
        }
        auto occ=sam.occurrences();
        AhoCorasick<3> ac;
        vector<string> patterns;
        for (int j=0;j<15;++j) {
            patterns.push_back(gen(rng()%8));
            assert(ac.add(patterns.back())==j);
        }
        ac.build();
        auto cnt=ac.count(s);
        int v=0;
        for (int i=0;i<=int(s.size());++i) {
            if (i) v=ac.next(v,s[i-1]);
            vector<int> expect;
            for (int j=0;j<15;++j) {
                int m=int(patterns[j].size());
                if (i>=m && s.substr(i-m,m)==patterns[j]) expect.push_back(j);
            }
            auto got=ac.match(v);
            sort(got.begin(),got.end());
            assert(got==expect && ac.is_terminal(v)==!got.empty());
        }
        for (int j=0;j<15;++j) {
            string pat=patterns[j];
            vector<int> pos;
            int overlap=0,lcs=0;
            for (int i=0;i<=int(s.size());++i) {
                if (s.substr(i,pat.size())==pat) pos.push_back(i);
                if (s.substr(i)==pat.substr(0,s.size()-i)) overlap=max(overlap,int(s.size())-i);
            }
            for (auto& w:words) if (pat.find(w)!=string::npos) lcs=max(lcs,int(w.size()));
            assert(cnt[j]==int(pos.size()) && sam.lcs_length(pat)==lcs);
            assert(sam.contains(pat)==!pos.empty());
            if (!pos.empty()) assert(occ[sam.find(pat)]==int(pos.size()));
            KMP k(pat);
            assert(k.search(s)==pos && k.overlap(s)==overlap);
            int state=0;
            for (char c:pat) state=ac.next(state,c);
            assert(state==ac.state(j));
        }
    }
    cout<<"string OK\n";
}
