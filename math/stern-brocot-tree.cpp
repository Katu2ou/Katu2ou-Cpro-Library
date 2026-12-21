/*
<Stern–Brocot Tree / 正の有理数を頂点とする二分木>
    - 根は 1/1．各既約分数は木に 1 回ずつ現れる．分数と左右の移動列の相互変換，
      最小共通祖先，および分子・分母に上限を設けた近似分数の探索を行う．
    - I は long long，Fraction は pair<I,I>（分子，分母），Path は vector<pair<char,I>>．
      境界の 0/1 は 0，1/0 は正の無限大を表す．この 2 つは木の頂点には含まれない．
      以下，経路を連続する同方向の移動ごとにまとめた区間数を k とする．

[できること]
        - SternBrocotTree(I a = 1, I b = 1)
            正整数 a,b が表す分数 a/b の頂点を作る．未約分でもよい．引数なしなら根になる．
            計算量 O(log(max(a,b)+1)) 時間，O(k+1) 空間．

        - SternBrocotTree(const Path& moves)
            根からの移動列で初期化する．{'L',d} は左へ d 回，{'R',d} は右へ d 回．
            d >= 0 とし，長さ 0 の移動は無視する．隣り合う同方向の移動は 1 つにまとめる．
            計算量 O(moves.size()+1) 時間，O(k+1) 空間．

        - Fraction value() const
            自分の頂点の既約分数を {分子,分母} で返す．計算量 O(k+1)．

        - I depth() const
            根から自分までの辺数を返す．path の各移動回数の総和であり，根は 0．計算量 O(k+1)．

        - optional<Fraction> ancestor(I d) const
            根からの深さが d である自分の祖先を返す．d=0 は 1/1，d=depth() は自分自身．
            d<0 または d>depth() なら nullopt．自分から j 辺上は ancestor(depth()-j) で得る．
            計算量 O(k+1)．

        - SternBrocotTree lca(const SternBrocotTree& other) const
            自分と other の最小共通祖先を頂点として返す．その分数は t.lca(other).value() で取得する．
            相手の圧縮区間数を h として計算量 O(min(k,h)+1)．

        - I dist(const SternBrocotTree& other) const
            自分から other までの木上の辺数を返す．相手の圧縮区間数を h として計算量 O(k+h+1)．

        - pair<Fraction,Fraction> range() const
            自分の部分木を表す開区間の左右の境界 {l,r} を返す．
            l < x < r を満たす正の有理数 x が自分の部分木に属する．根なら {0/1,1/0}．
            計算量 O(k+1)．

        - pair<Fraction,Fraction> bounds(I p, I q) const
            分子が 1 以上 p 以下，分母が 1 以上 q 以下の既約分数から，
            自分以下の最大分数と自分以上の最小分数をこの順で返す．p,q は正整数．
            自分が条件を満たせば両方とも自分．下側が存在しなければ 0/1，上側がなければ 1/0．
            計算量 O(k+1)．

    [構造]
        - Path path は根から自分までの圧縮した経路．例えば 1/1000000 は {{'L',999999}} となる．
            互除法で連続移動の回数を求め，復元時は向きに応じて左右の境界の片方をまとめて動かす．
        - 移動回数，深さ，復元した分子・分母，距離は全て long long に収める．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            SternBrocotTree t(5,11);
            assert(t.depth() == 6);  // 左に 2 回，右に 4 回
            assert(SternBrocotTree(t.path).value() == t.value());
            auto a = t.ancestor(2);
            assert(a && a->first == 1 && a->second == 3);
            auto [l,r] = t.bounds(2,5);
            assert((l == SternBrocotTree::Fraction{2,5}));
            assert((r == SternBrocotTree::Fraction{1,2}));
        }

    [検証]  tests/abc-library/math.cpp
*/
#ifndef KATU2OU_MATH_STERN_BROCOT_TREE_CPP
#define KATU2OU_MATH_STERN_BROCOT_TREE_CPP

#include <algorithm>
#include <cassert>
#include <optional>
#include <utility>
#include <vector>

struct SternBrocotTree {
    using I=long long;
    using Fraction=std::pair<I,I>;
    using Path=std::vector<std::pair<char,I>>;
    Path path;
    SternBrocotTree(I a=1,I b=1) {
        assert(a>0 && b>0);
        while (a!=b) {
            if (a>b) {
                I k=(a-1)/b;
                path.emplace_back('R',k);
                a-=b*k;
            } else {
                I k=(b-1)/a;
                path.emplace_back('L',k);
                b-=a*k;
            }
        }
    }
    explicit SternBrocotTree(const Path& moves) {
        for (auto [dir,k]:moves) {
            assert((dir=='L' || dir=='R') && k>=0);
            if (!k) continue;
            if (!path.empty() && path.back().first==dir) path.back().second+=k;
            else path.emplace_back(dir,k);
        }
    }
    I depth() const {
        I d=0;
        for (auto p:path) d+=p.second;
        return d;
    }
private:
    std::pair<Fraction,Fraction> trace(I p,I q,bool bounded) const {
        Fraction l{0,1}, r{1,0};
        for (auto [dir,k]:path) {
            auto& a=dir=='L' ? r : l;
            auto& b=dir=='L' ? l : r;
            I want=k;
            if (bounded) {
                if (b.first) k=std::min(k,(p-a.first)/b.first);
                if (b.second) k=std::min(k,(q-a.second)/b.second);
            }
            a.first+=k*b.first;
            a.second+=k*b.second;
            if (k<want) return {l,r};
        }
        if (bounded && l.first<=p-r.first && l.second<=q-r.second) {
            Fraction f{l.first+r.first,l.second+r.second};
            return {f,f};
        }
        return {l,r};
    }
public:
    std::pair<Fraction,Fraction> range() const { return trace(0,0,false); }
    std::pair<Fraction,Fraction> bounds(I p,I q) const {
        assert(p>0 && q>0);
        return trace(p,q,true);
    }
    Fraction value() const {
        auto [l,r]=range();
        return {l.first+r.first,l.second+r.second};
    }
    std::optional<Fraction> ancestor(I d) const {
        if (d<0) return std::nullopt;
        Path p;
        for (auto [dir,k]:path) {
            if (!d) break;
            p.emplace_back(dir,std::min(k,d));
            d-=p.back().second;
        }
        if (d) return std::nullopt;
        return SternBrocotTree(p).value();
    }
    SternBrocotTree lca(const SternBrocotTree& other) const {
        Path p;
        for (std::size_t i=0;i<std::min(path.size(),other.path.size());++i) {
            auto a=path[i],b=other.path[i];
            if (a.first!=b.first) break;
            p.emplace_back(a.first,std::min(a.second,b.second));
            if (a.second!=b.second) break;
        }
        return SternBrocotTree(p);
    }
    I dist(const SternBrocotTree& other) const {
        I d=lca(other).depth();
        return (depth()-d)+(other.depth()-d);
    }
};

#endif
