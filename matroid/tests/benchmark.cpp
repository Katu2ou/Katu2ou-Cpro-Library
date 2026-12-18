// 旧版と同じ乱数，分割数，容量を使用する．同一入力で 5 回の中央値．
#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>
using namespace std;
#include <partition-matroid.cpp>
#include <matroid-intersection.cpp>

int main() {
    for (int n : {400,800,1600}) {
        mt19937 rng(321);
        int k=n/4;
        vector<int> col(n),row(n),cap(k,1);
        vector<long long> w(n);
        for (int i=0;i<n;++i) {
            col[i]=rng()%k;
            row[i]=rng()%k;
            w[i]=int(rng()%2000001)-1000000;
        }
        PartitionMatroid p(n,k,cap,col), q(n,k,cap,row);
        for (const auto& cost : vector<vector<long long>>{{},w}) {
            int r=0;
            long long total=0;
            vector<double> times;
            for (int j=0;j<5;++j) {
                auto start=chrono::steady_clock::now();
                auto a=MatroidIntersection(p,q,cost);
                times.push_back(chrono::duration<double,milli>(chrono::steady_clock::now()-start).count());
                r=0; total=0;
                for (int e=0;e<n;++e) if (a[e]) {
                    ++r;
                    if (!cost.empty()) total+=cost[e];
                }
            }
            sort(times.begin(),times.end());
            cout<<n<<(cost.empty()?" unweighted ":" weighted ")<<r<<" "<<total<<" "<<times[2]<<" ms"<<endl;
        }
    }
}
