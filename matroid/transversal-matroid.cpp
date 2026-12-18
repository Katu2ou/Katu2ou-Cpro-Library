/*
  <横断マトロイド>
    TransversalMatroid m(L,R,edges); 各辺は (左の番号,右の番号)．両側とも 0 始まり．
    size() は L．選んだ左頂点全てに異なる右頂点を割り当てられれば独立．
    set(I) は前回の対応を残し，未対応の左頂点だけ交互路で補う．
    matching() は左頂点ごとの相手を返す（未採用は -1）．
    maximum_matching() は全左頂点を対象に最大マッチングを作り，そのサイズを返す．
    circuit(e) は未採用の左頂点 e から空いた右頂点に到達できれば空，
    到達できなければ入れ替え可能な左頂点と e を返す．訪問した部分だけを走査．
    N=L+R，辺数 E．複数の新規対応には反復版 Hopcroft–Karp を使用する．
    set と最大マッチングは最悪 O((N+E)√(N+1))，変更が 1 個なら O(N+E)．
    circuit は最悪 O(N+E)，空間 O(N+E)．
    例  TransversalMatroid m(2,1,{{0,0},{1,0}}); m.set({true,false});
        m.circuit(1) は {0,1}．
*/
#ifndef KATU2OU_TRANSVERSAL_MATROID
#define KATU2OU_TRANSVERSAL_MATROID
#include "matroid-common.cpp"

class TransversalMatroid {
    std::vector<int> left, right;
    mutable std::vector<int> parent, q;
    // 空きが見つかった場合は (最後の左頂点, 空いた右頂点) を返す．
    std::pair<int,int> search(int e) const {
        for (int x : q) parent[x]=-1;
        q.clear();
        parent[e]=e;
        q.push_back(e);
        for (int head=0;head<int(q.size());++head) {
            int x=q[head];
            for (int w : to[x]) {
                int y=right[w];
                if (y<0) return {x,w};
                if (parent[y]<0) {
                    parent[y]=x;
                    q.push_back(y);
                }
            }
        }
        return {-1,-1};
    }
    // 前回のマッチングのうち残せる辺を保存し，最短の交互路をまとめて増大する．
    int cover(const std::vector<bool>& active) {
        int need=0, have=0, last=-1;
        for (int x=0;x<M;++x) {
            if (!active[x] && left[x]>=0) {
                right[left[x]]=-1;
                left[x]=-1;
            }
            if (!active[x]) continue;
            ++need;
            if (left[x]>=0) ++have;
            else last=x;
        }
        if (need==have) return have;
        if (need==have+1) {
            auto [x,w]=search(last);
            if (w<0) return have;
            while (w>=0) {
                right[w]=x;
                std::swap(left[x],w);
                x=parent[x];
            }
            return need;
        }
        std::vector<int> level(M), next(M), queue, path;
        while (have<need) {
            std::fill(level.begin(),level.end(),-1);
            std::fill(next.begin(),next.end(),0);
            queue.clear();
            for (int x=0;x<M;++x) if (active[x] && left[x]<0) {
                queue.push_back(x);
                level[x]=0;
            }
            int depth=M;
            for (int j=0;j<int(queue.size());++j) {
                int x=queue[j];
                if (level[x]>=depth) break;
                for (int w : to[x]) {
                    int y=right[w];
                    if (y<0) { depth=level[x]; break; }
                    if (level[y]<0) {
                        level[y]=level[x]+1;
                        queue.push_back(y);
                    }
                }
            }
            if (depth==M) break;
            for (int start=0;start<M;++start) if (level[start]==0 && left[start]<0) {
                path.assign(1,start);
                while (!path.empty()) {
                    int x=path.back();
                    if (next[x]==int(to[x].size())) {
                        level[x]=-1;
                        path.pop_back();
                        continue;
                    }
                    int w=to[x][next[x]++], y=right[w];
                    if (y<0 && level[x]==depth) {
                        while (!path.empty()) {
                            int v=path.back(); path.pop_back();
                            level[v]=-1;
                            right[w]=v;
                            std::swap(w,left[v]);
                        }
                        ++have;
                    } else if (y>=0 && level[x]<depth && level[y]==level[x]+1) {
                        path.push_back(y);
                    }
                }
            }
        }
        return have;
    }
public:
    int M,W;
    std::vector<std::vector<int>> to;
    TransversalMatroid(int L, int R, const std::vector<std::pair<int,int>>& edges)
        : left(L,-1), right(R,-1), parent(L,-1), M(L), W(R), to(L) {
        for (auto [x,y] : edges) {
            assert(0<=x && x<L && 0<=y && y<R);
            to[x].push_back(y);
        }
    }
    int size() const { return M; }
    const std::vector<int>& matching() const { return left; }
    int maximum_matching() { return cover(std::vector<bool>(M,true)); }
    void set(const std::vector<bool>& I) {
        assert(int(I.size())==M);
        int found=cover(I);
        assert(found==matroid_detail::count(I));
        (void)found;
    }
    std::vector<int> circuit(int e) const {
        assert(left[e]<0);
        if (search(e).second>=0) return {};
        return q;
    }
};
#endif
