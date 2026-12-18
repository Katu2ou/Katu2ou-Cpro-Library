/*
  <Convex Hull Trick | 離散座標上の Li Chao Tree>
    直線を任意の順に追加し，登録済みの座標で全直線の最大値を求める．

    [使い方]
      convex_hull_trick<T,id> cht(xs);  xs は全ての問い合わせ座標を昇順に並べた空でない vector<T>．
      id は全ての候補値以下の定数．座標は構築時にコピーされる．
      cht.insert(a,b) は y=ax+b を追加する．返り値は void．
      cht.get(x) は登録した x での最大値を T で返す．直線がなければ id．未登録座標は指定できない．
      最小値を求める場合は (-a,-b) を追加し，直線のある状態で get の結果の符号を反転する．

    [使用例]
      convex_hull_trick<long long, LLONG_MIN> cht({-2, 0, 3});
      cht.insert(2, 1);
      cht.insert(-1, 4);
      long long y = cht.get(3);  // max(7,1) = 7

    [計算量・制約]
      座標数を M として構築 O(M)，追加と取得は各 O(log(M+1))，空間 O(M)．
      積・和・符号反転まで T の範囲に収める．内部の木をポインタで所有するのでコピーしない．

    [参照] https://kazuma8128.hatenablog.com/entry/2018/02/28/102130
    [提出例] https://atcoder.jp/contests/dp/submissions/60653609
*/

template <typename T, const T id>
class convex_hull_trick {
    struct line {
        T a, b;
        line(T a_ = 0, T b_ = 0) : a(a_), b(b_) {}
        T get(T x) { return a * x + b; }
    };
    struct node {
        line l;
        node *lch, *rch;
        node(line l_) : l(l_), lch(nullptr), rch(nullptr) {}
        ~node() {
            if (lch) delete lch;
            if (rch) delete rch;
        }
    };

private:
    const int n;
    const vector<T> pos;
    node *root;

public:
    convex_hull_trick(const vector<T>& pos_) : n(pos_.size()), pos(pos_), root(nullptr) {}
    ~convex_hull_trick() {
        if (root) delete root;
    }
    void insert(T a, T b) {
        line l(a, b);
        root = modify(root, 0, n - 1, l);
    }
    T get(T x) const {
        int t = lower_bound(pos.begin(), pos.end(), x) - pos.begin();
        assert(t < n && pos[t] == x);
        return sub(root, 0, n - 1, t);
    }

private:
    node* modify(node *p, int lb, int ub, line& l) {
        if (!p) return new node(l);
        if (p->l.get(pos[lb]) >= l.get(pos[lb]) && p->l.get(pos[ub]) >= l.get(pos[ub])) return p;
        if (p->l.get(pos[lb]) <= l.get(pos[lb]) && p->l.get(pos[ub]) <= l.get(pos[ub])) {
            p->l = l;
            return p;
        }
        int c = (lb + ub) / 2;
        if (p->l.get(pos[c]) < l.get(pos[c])) swap(p->l, l);
        if (p->l.get(pos[lb]) <= l.get(pos[lb]))
            p->lch = modify(p->lch, lb, c, l);
        else
            p->rch = modify(p->rch, c + 1, ub, l);
        return p;
    }
    T sub(node *p, int lb, int ub, int t) const {
        if (!p) return id;
        if (ub - lb == 0) return p->l.get(pos[t]);
        int c = (lb + ub) / 2;
        if (t <= c) return max(p->l.get(pos[t]), sub(p->lch, lb, c, t));
        return max(p->l.get(pos[t]), sub(p->rch, c + 1, ub, t));
    }
};