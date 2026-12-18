#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../cht.cpp"
#include <array>
#include <climits>
#include <iostream>
#include <random>

using namespace std;
using ll = long long;
using Wide = __int128;
using Answer = optional<pair<Wide, int>>;

struct Line {
    ll a, b, l, r;
    int id;
    bool segment;
};

template <bool Minimize>
Answer brute(const vector<Line>& lines, ll x) {
    Answer best;
    for (auto f : lines) {
        if (f.segment && !(f.l <= x && x < f.r)) continue;
        Wide y = Wide(f.a)*x + f.b;
        if (!best || (Minimize ? y < best->first : y > best->first) ||
            (y == best->first && f.id < best->second)) best = make_pair(y,f.id);
    }
    return best;
}

template <bool Minimize>
void check(const CHT<ll,Minimize,Wide>& tree, const vector<Line>& lines, const vector<ll>& xs) {
    assert(tree.size() == int(lines.size()));
    assert(tree.empty() == lines.empty());
    for (ll x : xs) assert(tree.query(x) == brute<Minimize>(lines,x));
}

template <bool Minimize>
int exhaustive() {
    const vector<ll> xs{2,-1,-2,0,1,0};
    CHT<ll,Minimize,Wide> tree(xs);
    vector<Line> candidates;
    for (int a = -1; a <= 1; ++a) for (int b = -1; b <= 1; ++b) {
        candidates.push_back({a,b,0,0,0,false});
        candidates.push_back({a,b,-2,1,0,true});
        candidates.push_back({a,b,0,2,0,true});
    }
    int cases = 0;
    for (auto u : candidates) for (auto v : candidates) for (auto w : candidates) {
        vector<Line> live;
        for (auto f : {u,v,w}) {
            f.id = 2-int(live.size());  // 同値なら後から来た小さい ID が勝つ
            if (f.segment) tree.add_segment(f.l,f.r,f.a,f.b,f.id);
            else tree.add_line(f.a,f.b,f.id);
            live.push_back(f);
        }
        check(tree, live, xs);
        assert(tree.erase(1));
        live.erase(live.begin()+1);
        check(tree, live, xs);
        assert(tree.undo());
        live.pop_back();
        check(tree, live, xs);
        tree.rollback(0);
        ++cases;
    }
    return cases;
}

mt19937 rng(421767);
int rnd(int l, int r) { return uniform_int_distribution<int>(l,r)(rng); }

template <bool Minimize>
void random_operations() {
    for (int run = 0; run < 1500; ++run) {
        vector<ll> xs;
        for (int i = rnd(1,12); i > 0; --i) xs.push_back(rnd(-15,15));
        CHT<ll,Minimize,Wide> tree(xs);
        OfflineCHT<ll,Minimize,Wide> offline;
        vector<Line> live;
        vector<Answer> expected;
        int next_id = 0;
        for (int step = 0; step < 100; ++step) {
            const int op = rnd(0,9);
            if (op <= 4) {
                Line f{rnd(-3,3),rnd(-6,6),rnd(-20,20),rnd(-20,20),next_id++,op >= 2};
                if (f.l > f.r) swap(f.l,f.r);
                if (f.segment) {
                    assert(tree.add_segment(f.l,f.r,f.a,f.b) == f.id);
                    assert(offline.add_segment(f.l,f.r,f.a,f.b) == f.id);
                } else {
                    assert(tree.add_line(f.a,f.b) == f.id);
                    assert(offline.add_line(f.a,f.b) == f.id);
                }
                live.push_back(f);
            } else if (op == 5 && !live.empty()) {
                int k = rnd(0, int(live.size())-1);
                int id = live[k].id;
                assert(tree.erase(id) && offline.erase(id));
                assert(!tree.erase(id) && !offline.erase(id));
                live.erase(live.begin()+k);
            } else if (op == 6) {
                assert(tree.undo() == !live.empty());
                if (!live.empty()) {
                    assert(offline.erase(live.back().id));
                    live.pop_back();
                }
            } else if (op == 7) {
                int to = rnd(0,tree.snapshot());
                tree.rollback(to);
                while (int(live.size()) > to) {
                    assert(offline.erase(live.back().id));
                    live.pop_back();
                }
            } else {
                ll x = xs[rnd(0,int(xs.size())-1)];
                assert(offline.query(x) == int(expected.size()));
                expected.push_back(brute<Minimize>(live,x));
            }
            check(tree,live,xs);
            if (step == 47) assert(offline.solve() == expected);
        }
        assert(offline.solve() == expected);
    }
}

template <bool Minimize>
void boundaries() {
    const vector<ll> xs{LLONG_MIN,LLONG_MIN+1,-1,0,1,LLONG_MAX-1,LLONG_MAX};
    CHT<ll,Minimize,Wide> tree(xs);
    OfflineCHT<ll,Minimize,Wide> q;
    vector<Answer> expected;
    vector<Line> live;
    for (ll a : xs) for (ll b : xs) {
        const int id = tree.add_line(a,b);
        assert(q.add_line(a,b) == id);
        live.push_back({a,b,0,0,id,false});
        for (ll x : xs) {
            q.query(x);
            expected.push_back(brute<Minimize>(live,x));
        }
        check(tree,live,xs);
    }
    const int id = tree.add_segment(LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX);
    live.push_back({LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX,id,true});
    check(tree,live,xs);
    assert(q.solve() == expected);
}

void edge_cases() {
    CHT<> empty({});
    empty.add_line(0,1);
    assert(empty.undo() && !empty.undo());
    OfflineCHT<> off;
    off.add_line(3,4);
    assert(off.solve().empty() && !off.erase(-1));
    CHT<> c({5,1,2,2});
    assert(!c.query(1) && !c.get(2) && !c.erase(0));
    int t = c.snapshot();
    int u = c.add_line(1,0);
    int v = c.add_segment(0,5,-1,4);
    assert(*c.query(2) == make_pair(2LL,u));
    assert(c.erase(u) && *c.query(2) == make_pair(2LL,v) && !c.query(5));
    c.rollback(t);
    c.add_line(0,0,99);
    int dominated = c.add_line(0,10);
    c.add_segment(2,2,0,-100);
    assert(c.erase(99) && *c.query(1) == make_pair(10LL,dominated));
    assert(c.undo() && c.undo() && c.empty());
    c.add_line(0,8,-1);
    c.add_line(0,0,-1);
    assert(c.erase(-1) && *c.get(1) == 8);
    CHT<int,false> mx({0,0});
    mx.add_line(0,INT_MIN);
    int s = mx.snapshot();
    mx.add_line(0,INT_MAX);
    assert(*mx.get(0) == INT_MAX);
    mx.rollback(s);
    assert(*mx.get(0) == INT_MIN);
    // 後から追加した同値直線が時間軸の上のノードに来ても，元の ID で比較する．
    OfflineCHT<> q;
    q.query(0);
    int x = q.add_line(0,7);
    q.add_line(0,7);
    q.query(0);
    assert(q.erase(x));
    q.query(0);
    q.query(0);
    const auto res = q.solve();
    assert(!res[0] && res[1]->second == 0 && res[2]->second == 1);
}

void stress() {
    constexpr int n = 100000;
    CHT<> tree([] {
        vector<ll> xs;
        for (int i = 0; i < n; ++i) xs.push_back(i);
        return xs;
    }());
    OfflineCHT<> q;
    for (ll i = 0; i < n; ++i) {
        tree.add_line(-2*i, i*i);
        q.add_segment(i,i+1,0,i);
    }
    for (ll i = 0; i < n; ++i) {
        assert(*tree.query(i) == make_pair(-i*i,int(i)));
        q.query(i);
        assert(q.erase(int(i)));
        q.query(i);
    }
    tree.rollback(0);
    assert(!tree.query(0));
    auto ans = q.solve();
    for (ll i = 0; i < n; ++i) {
        assert(*ans[2*i] == make_pair(i,int(i)));
        assert(!ans[2*i+1]);
    }
}

int main() {
    edge_cases();
    const int n = exhaustive<true>() + exhaustive<false>();
    random_operations<true>();
    random_operations<false>();
    boundaries<true>();
    boundaries<false>();
    stress();
    cout << "CHT: " << n << " exhaustive, 3000 mixed sequences, "
         << "64-bit bounds, 100000 lines and 100000 segment deletions OK\n";
}
