// https://atcoder.jp/contests/abc285/tasks/abc285_g
#include "../lower-bound-maxflow.cpp"
#include <iostream>
#include <string>

int main() {
    int h, w;
    std::cin >> h >> w;
    std::vector<std::string> a(h);
    for (auto& row : a) std::cin >> row;
    int s = h * w, t = s + 1;
    LowerBoundMaxFlow<int> g(t + 1);
    int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};
    for (int i = 0; i < h; ++i) for (int j = 0; j < w; ++j) {
        if (a[i][j] == '1') continue;
        int v = i * w + j, lower = a[i][j] == '2';
        if ((i + j) % 2) {
            g.add_edge(v, t, lower, 1);
        } else {
            g.add_edge(s, v, lower, 1);
            for (int k = 0; k < 4; ++k) {
                int x = i + dx[k], y = j + dy[k];
                if (0 <= x && x < h && 0 <= y && y < w && a[x][y] != '1')
                    g.add_edge(v, x * w + y, 1);
            }
        }
    }
    std::cout << (g.flow_range(s, t) ? "Yes" : "No") << '\n';
}
