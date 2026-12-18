/*
  <マトロイド全機能の一括読み込み> C++17，GCC / Clang
    #include "matroid-all.cpp"
    GraphMatroid a(3,{{0,1},{1,2},{0,2}});
    PartitionMatroid b(3,2,{1,1},{0,0,1});
    auto z=matroid_intersection_solve(a,b,std::vector<int>{4,2,3});
    // z.max_size==2，*z.slope[2]==5，z.selected は {false,true,true}
    各ファイルを個別に include してもよい．説明は各ファイルの先頭と README.md を参照．
*/
#ifndef KATU2OU_MATROID_ALL
#define KATU2OU_MATROID_ALL
#include "graph-matroid.cpp"
#include "partition-matroid.cpp"
#include "transversal-matroid.cpp"
#include "linear-matroid.cpp"
#include "binary-linear-matroid.cpp"
#include "laminar-matroid.cpp"
#include "cographic-matroid.cpp"
#include "bicircular-matroid.cpp"
#include "gammoid.cpp"
#include "matroid-truncation.cpp"
#include "matroid-contraction.cpp"
#include "dual-matroid.cpp"
#include "matroid-greedy.cpp"
#include "matroid-intersection.cpp"
#include "matroid-partition.cpp"
#endif
