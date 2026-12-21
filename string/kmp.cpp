/*
<KMP 法 / Knuth–Morris–Pratt>
    - パターンの自己一致を前計算し，テキスト中で一致する全ての位置を線形時間で求める．
      接頭辞と接尾辞の最長の重なりや，パターンの最短周期も求められる．
    - KMP<Sequence> の既定は string．vector<int> など，添字アクセスと要素の等値比較ができる列にも使える．
      m はパターン長，n はテキスト長．添字・出現位置は 0 始まり．

[できること]
        - KMP(Sequence s)
            検索したいパターン s を保存し，接頭辞関数 pi を構築する．KMP k("aba") のように書ける．
            時間・空間 O(m+1)．

        - vector<int> search(const Sequence& text) const
            text にパターン全体が連続して現れる開始位置を昇順で返す．出現が重なっても列挙する．
            見つからなければ空配列．空パターンは 0,1,...,n の全境界に一致する．
            時間 O(n+1)，戻り値を除く追加空間 O(1)．

        - int next(int j, const C& c) const
            直前までの一致長 j（0 <= j <= m）に次の 1 要素 c を加味した新しい一致長を返す．
            j=0 から j=k.next(j,c) と更新し，j==m になればその位置で一致したことが分かる．
            一致直後も j=m のまま次の要素を渡せる．1 回の最悪時間 O(m+1)，0 から連続使用で償却 O(1)．

        - int overlap(const Sequence& text) const
            text の接尾辞とパターンの接頭辞が一致する最大長を返す．パターン全体の一致も含む．
            例えばパターン "abc" と text "zzab" なら 2．計算量 O(n+1)．

        - int period() const
            パターンの最短周期を返す．最後の繰り返しは途中で切れてもよい．空パターンでは 0．
            長さ m>0 のとき，周期 p で全体をちょうど反復できる条件は m%p == 0．計算量 O(1)．

    [構造]
        - Sequence pattern，vector<int> pi
            pi[i] は pattern[0..i] の接頭辞と接尾辞が一致する長さのうち i+1 未満で最大のもの．
            次の要素と一致しないときは j を pi[j-1] に縮めて再試行する．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            KMP k("aba");
            assert((k.pi == vector<int>{0,0,1}));
            assert((k.search("ababa") == vector<int>{0,2}));
            assert(k.period() == 2 && k.overlap("zzab") == 2);
            KMP<vector<int>> seq({2,1});
            assert((seq.search({0,2,1}) == vector<int>{1}));
        }

    [検証]  tests/abc-library/string.cpp
*/
#ifndef KATU2OU_STRING_KMP_CPP
#define KATU2OU_STRING_KMP_CPP

#include <cassert>
#include <string>
#include <utility>
#include <vector>

template<class Sequence=std::string>
struct KMP {
    Sequence pattern;
    std::vector<int> pi;
    explicit KMP(Sequence s) : pattern(std::move(s)), pi(pattern.size()) {
        for (int i=1;i<int(pi.size());++i) pi[i]=next(pi[i-1],pattern[i]);
    }
    template<class C> int next(int j,const C& c) const {
        int m=int(pi.size());
        assert(0<=j && j<=m);
        while (j && (j==m || !(pattern[j]==c))) j=pi[j-1];
        return j+(j<m && pattern[j]==c);
    }
    int period() const { return pi.empty() ? 0 : int(pi.size())-pi.back(); }
    int overlap(const Sequence& text) const {
        int j=0;
        for (const auto& c:text) j=next(j,c);
        return j;
    }
    std::vector<int> search(const Sequence& text) const {
        std::vector<int> ans;
        if (pi.empty()) ans.push_back(0);
        int j=0;
        for (int i=0;i<int(text.size());++i) {
            j=next(j,text[i]);
            if (j==int(pi.size())) ans.push_back(i+1-j);
        }
        return ans;
    }
};
KMP(const char*) -> KMP<std::string>;

#endif
