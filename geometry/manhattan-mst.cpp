/*
<Manhattan MST / マンハッタン距離の最小全域木>
    - 平面上の n 個の点を，辺 (i,j) の費用を |x_i-x_j|+|y_i-y_j| として最小費用で結ぶ．
      全ての点対を調べず，最小全域木を構成するのに十分な候補辺を列挙する．
    - points[i] = {x_i,y_i} とする vector<pair<long long,long long>> を渡す．
      番号は入力順の 0 始まり．負の座標を扱え，同じ座標の点も別頂点として扱う．

[できること]
        - vector<BoruvkaEdge<long long>> manhattan_candidates(const vector<pair<long long,long long>>& points)
            最小全域木を少なくとも 1 つ含む，O(n) 本の無向辺のリストを返す．
            各辺の u,v は元の点番号，cost は 2 点間のマンハッタン距離，id は -1．
            候補同士は重複する場合がある．計算量 O(n log(n+1)) 時間，O(n) 空間．

        - BoruvkaResult<long long> manhattan_mst(const vector<pair<long long,long long>>& points)
            上の候補辺を使って最小全域木を求める．入力の順序や座標は変えない．
            返り値の cost は総距離，edges は採用辺，components は n>0 なら 1，n=0 なら 0．
            点が 0 個または 1 個なら総距離 0，採用辺は空．計算量 O(n log(n+1)) 時間，O(n) 空間．

    [構造]
        - 座標軸の交換と符号反転により向きを変え，x+y 順の走査を 4 回行う．
            各走査で 45 度の領域にある最近点の候補を取り出す．
        - 座標変換と差の計算には __int128 を使う．各候補辺の距離と総距離は long long に収める．
            ../graph/boruvka.cpp を読み込む．

    [使用例]  C++17，using namespace std; を想定
        int main() {
            vector<pair<long long,long long>> p{{0,0},{2,1},{2,2},{0,0}};
            auto mst = manhattan_mst(p);
            assert(mst.cost == 4 && mst.edges.size() == 3);
            long long sum = 0;
            for (auto e : mst.edges) sum += e.cost;
            assert(sum == mst.cost);
        }

    [検証]  tests/abc-library/graph.cpp
*/
#ifndef KATU2OU_GEOMETRY_MANHATTAN_MST_CPP
#define KATU2OU_GEOMETRY_MANHATTAN_MST_CPP

#include "../graph/boruvka.cpp"
#include <map>

inline std::vector<BoruvkaEdge<long long>> manhattan_candidates(
        const std::vector<std::pair<long long,long long>>& points) {
    using I=__int128;
    int n=int(points.size());
    std::vector<std::pair<I,I>> p(points.begin(),points.end());
    std::vector<int> order(n);
    std::iota(order.begin(),order.end(),0);
    std::vector<BoruvkaEdge<long long>> es;
    for (int dir=0;dir<4;++dir) {
        std::sort(order.begin(),order.end(),[&](int a,int b){
            return p[a].first+p[a].second < p[b].first+p[b].second;
        });
        std::map<I,int> sweep;
        for (int i:order) {
            auto [x,y]=p[i];
            auto it=sweep.lower_bound(-y);
            while (it!=sweep.end()) {
                int j=it->second;
                I dx=x-p[j].first,dy=y-p[j].second;
                if (dx<dy) break;
                es.push_back({i,j,static_cast<long long>(dx+dy)});
                it=sweep.erase(it);
            }
            sweep[-y]=i;
        }
        for (auto& [x,y]:p) {
            if (dir%2) x=-x;
            else std::swap(x,y);
        }
    }
    return es;
}
inline BoruvkaResult<long long> manhattan_mst(
        const std::vector<std::pair<long long,long long>>& points) {
    return boruvka(int(points.size()),manhattan_candidates(points));
}

#endif
