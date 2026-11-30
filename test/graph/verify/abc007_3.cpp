// bfs の verify 用。AtCoder に提出するコード。
// https://atcoder.jp/contests/abc007/tasks/abc007_3
//   g++ -std=gnu++20 -O2 -I../../.. FILE.cpp
#include <iostream>
#include <string>
#include <vector>

#include "../../../graph/bfs.hpp"
#include "../../../graph/graph.hpp"

int main() {
  int R, C, sy, sx, gy, gx;
  std::cin >> R >> C >> sy >> sx >> gy >> gx;
  std::vector<std::string> S(R);
  for (auto& s : S) std::cin >> s;

  graph<int> g(R * C);
  for (int i = 0; i < R; i++)
    for (int j = 0; j < C; j++) {
      if (S[i][j] == '#') continue;
      if (i + 1 < R && S[i + 1][j] == '.') g.add_edge(i * C + j, (i + 1) * C + j);
      if (j + 1 < C && S[i][j + 1] == '.') g.add_edge(i * C + j, i * C + j + 1);
    }
  bfs b(g, (sy - 1) * C + (sx - 1));
  std::cout << b.dist[(gy - 1) * C + (gx - 1)] << '\n';
  return 0;
}
