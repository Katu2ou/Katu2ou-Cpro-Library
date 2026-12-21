/*
<Static Top Tree / 更新を伴う木 DP>
    - 木の形を固定し，1 頂点の値を変更するたびに木全体の DP を更新する．
      重いパスを縦方向にまとめた情報を Path，軽い子たちを横方向にまとめた情報を Point と呼ぶ．
    - 例として，dp[v] = x[v] + ∏ dp[子] を根で求める．空積は 1 とする．
      軽い子の積を p，重い子の値を t とすると，v は一次関数 t ↦ p*t+x[v] として扱える．

[できること]
        - StaticTopTree<DP>(const vector<vector<int>>& g, DP data, int root = 0)
            g は 0 始まりの空でない無向木の隣接リスト．root を根とし，data で初期状態を与える．
            data はメンバ dp に移動して保持する．DP 内で外部配列を参照する場合は参照先を保持すること．
            n 頂点で構築 O(n log(n+1)) 時間，O(n) 空間．level-ancestor.cpp を読み込む．

        - void update(int v)
            元の頂点 v の情報を st.dp 内で変更した後に呼ぶ．v を含む結合結果を根まで再計算する．
            辺の値を深い側の頂点に持たせた場合は，その頂点番号を渡す．辺の追加・削除には対応しない．
            計算量 O(log(n+1))．

        - const Path& all_prod() const
            根を含む木全体の Path を返す．値の取り出し方は DP の定義に従う．
            更新前の値を残す場合はコピーする．計算量 O(1)．

    [DP に定義する型と関数]
        ※ DP::Path と DP::Point はデフォルト構築可能な型．以下の計算量は各結合・コピーが O(1) の場合．
        - Path vertex(int v)
            軽い子がない頂点 v の情報を返す．重い子は後の compress で接続する．
        - Path add_vertex(int v, Point p)
            全ての軽い子をまとめた p を v に取り付け，v の情報を返す．
        - Point add_edge(Path a)
            軽い子を先頭とするパスの結果 a を，親が受け取る 1 個の Point に変換する．
        - Point rake(Point p, Point q)
            兄弟の情報を結合する．結合順に依存しないよう結合則・交換則を満たすこと．
        - Path compress(Path a, Path b)
            親側 a と子側 b をこの順で縦に結合する．結合則を満たすこと．例の一次関数なら a(b(t))．

    [構造]
        - 重いパスと軽い子の列を，含む頂点数が左右でなるべく均等になるように二分する．
            元の木が一本道でも，更新時はこの結合木の祖先だけをたどればよい．

    [使用例]  C++17，using namespace std; を想定
        struct DP {
            using Point = long long;
            struct Path { long long a,b; };  // t ↦ a*t+b
            vector<long long> x;
            Path vertex(int v) { return {1,x[v]}; }
            Path add_vertex(int v, Point p) { return {p,x[v]}; }
            Point add_edge(Path f) { return f.a+f.b; }  // t=1 を代入
            Point rake(Point p, Point q) { return p*q; }
            Path compress(Path f, Path g) {
                return {f.a*g.a, f.a*g.b+f.b};
            }
        };

        int main() {
            vector<vector<int>> g{{1,2}, {0}, {0}};
            StaticTopTree<DP> st(g,DP{{1,2,3}});
            assert(st.dp.add_edge(st.all_prod()) == 13);  // 1 + (2+1)(3+1)
            st.dp.x[1] = 4;
            st.update(1);
            assert(st.dp.add_edge(st.all_prod()) == 21);  // 1 + (4+1)(3+1)
        }

    [検証]  tests/abc-library/tree.cpp
*/
#ifndef KATU2OU_TREE_STATIC_TOP_TREE_CPP
#define KATU2OU_TREE_STATIC_TOP_TREE_CPP

#include "level-ancestor.cpp"

template<class DP>
class StaticTopTree {
    using Path=typename DP::Path;
    using Point=typename DP::Point;
    enum Kind { Vertex, Edge, Rake, Compress };
    struct Node {
        Kind kind;
        int a,b,weight,parent=-1;
        Path path{};
        Point point{};
    };
    std::vector<Node> nodes;
    std::vector<int> leaf;
    int top;

    void pull(int i) {
        auto& x=nodes[i];
        int a=x.a, b=x.b;
        switch (x.kind) {
        case Vertex:
            x.path=b<0 ? dp.vertex(a) : dp.add_vertex(a,nodes[b].point);
            break;
        case Edge: x.point=dp.add_edge(nodes[a].path); break;
        case Rake: x.point=dp.rake(nodes[a].point,nodes[b].point); break;
        case Compress: x.path=dp.compress(nodes[a].path,nodes[b].path); break;
        }
    }
    int make(Kind kind,int a,int b,int w) {
        int i=int(nodes.size());
        nodes.push_back({kind,a,b,w});
        if (kind!=Vertex) nodes[a].parent=i;
        if (b>=0) nodes[b].parent=i;
        pull(i);
        return i;
    }
    int join(const std::vector<int>& ids,Kind kind) {
        if (ids.empty()) return -1;
        if (ids.size()==1) return ids[0];
        std::vector<int> sum{0};
        for (int i:ids) sum.push_back(sum.back()+nodes[i].weight);
        auto merge=[&](auto&& self,int l,int r)->int {
            if (l+1==r) return ids[l];
            int w=sum[r]-sum[l];
            auto it=std::lower_bound(sum.begin()+l+1,sum.begin()+r,sum[l]+(w+1)/2);
            int mid=int(it-sum.begin());
            // 累積重みが半分に最も近い境界で切る．大きな 1 要素は高々 2 段で孤立する．
            if (mid==r || (mid>l+1 && sum[mid]-sum[l]>sum[r]-sum[mid-1])) --mid;
            int a=self(self,l,mid), b=self(self,mid,r);
            return make(kind,a,b,w);
        };
        return merge(merge,0,int(ids.size()));
    }
public:
    DP dp;
    StaticTopTree(const std::vector<std::vector<int>>& g, DP data, int root=0)
        : leaf(g.size()), dp(std::move(data)) {
        LevelAncestor t(g,root);
        nodes.reserve(4*g.size());
        std::vector<int> cluster(g.size(),-1), chain, light;
        for (auto it=t.order.rbegin(); it!=t.order.rend(); ++it) {
            int h=*it;
            if (h!=t.head[h]) continue;
            chain.clear();
            for (int v=h; v!=-1; v=t.heavy[v]) {
                light.clear();
                int w=1;
                for (int u:g[v]) if (t.parent[u]==v && u!=t.heavy[v]) {
                    light.push_back(make(Edge,cluster[u],-1,t.size[u]));
                    w+=t.size[u];
                }
                leaf[v]=make(Vertex,v,join(light,Rake),w);
                chain.push_back(leaf[v]);
            }
            cluster[h]=join(chain,Compress);
        }
        top=cluster[root];
    }
    void update(int v) {
        for (int i=leaf[v]; i>=0; i=nodes[i].parent) pull(i);
    }
    const Path& all_prod() const { return nodes[top].path; }
};

#endif
