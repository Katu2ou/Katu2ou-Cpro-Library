// 旧版と標準的な直線追加・最大値問い合わせの時間を比較する．構築と破棄は計測外．
#include <algorithm>
#include <cassert>
#include <chrono>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <type_traits>
#include <vector>
using namespace std;
#include "../../data-structure/convex-hull-trick.cpp"
#include "../cht.cpp"

using ll = long long;
using Old = convex_hull_trick<ll, LLONG_MIN>;
using Current = CHT<ll, false>;

template <class Tree>
double measure(const vector<ll>& xs, const vector<ll>& order, const vector<ll>& queries) {
    Tree tree(xs);
    vector<ll> ans(queries.size());
    const auto t0 = chrono::steady_clock::now();
    for (ll i : order) {
        if constexpr (is_same_v<Tree, Old>) tree.insert(2*i, -i*i);
        else tree.add_line(2*i, -i*i);
    }
    for (size_t i = 0; i < queries.size(); ++i) {
        if constexpr (is_same_v<Tree, Old>) ans[i] = tree.get(queries[i]);
        else ans[i] = *tree.get(queries[i]);
    }
    const auto t1 = chrono::steady_clock::now();
    // 2ix - i^2 = x^2 - (x-i)^2
    for (size_t i = 0; i < queries.size(); ++i)
        if (ans[i] != queries[i]*queries[i]) abort();
    return chrono::duration<double, milli>(t1-t0).count();
}

int main() {
    vector<ll> xs(200000);
    iota(xs.begin(), xs.end(), 0);
    auto order = xs, queries = xs;
    mt19937_64 rng(421767);
    shuffle(order.begin(), order.end(), rng);
    shuffle(queries.begin(), queries.end(), rng);
    vector<double> old_times, new_times;
    for (int i = 0; i <= 9; ++i) {
        if (i%2) old_times.push_back(measure<Old>(xs,order,queries));
        new_times.push_back(measure<Current>(xs,order,queries));
        if (i%2 == 0) old_times.push_back(measure<Old>(xs,order,queries));
    }
    for (auto& times : {old_times, new_times}) {
        auto samples = times;
        sort(samples.begin()+1, samples.end());  // 初回を除外
        cout << samples[5] << " ms\n";
    }
}
