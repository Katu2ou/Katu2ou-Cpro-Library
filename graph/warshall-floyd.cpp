/*
  <Warshall-Floyd 法 | 全点対最短距離>
    隣接行列を直接書き換え，各頂点対の最短距離を求める．

    [使い方]
      warshall_floyd(dist);  引数は n 行 n 列の vector<vector<ll>>&．返り値は void．
      dist[i][i] を 0 に，辺 i -> j があればその最小重みを，なければ -1 を入れる．
      無向辺は両方向に設定する．終了後の dist[i][j] が i から j への最短距離で，到達不能なら -1．

    [使用例]
      vector<vector<ll>> dist{{0, 2, 8}, {-1, 0, 3}, {-1, -1, 0}};
      warshall_floyd(dist);  // dist[0][2] == 5，dist[2][0] == -1

    [計算量・制約]
      時間 O(n³)，入力行列 O(n²)，追加空間 O(1)．ll は long long．
      -1 を到達不能の印に使うため，距離が -1 になり得る負辺は避ける．途中の和も ll に収める．
*/

void warshall_floyd(vector<vector<ll>> &dist) {
    int V = dist.size();
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if(dist[i][k] == -1 || dist[k][j] == -1) continue;
                if(dist[i][j] == -1) dist[i][j] = dist[i][k] + dist[k][j];
                else dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
}