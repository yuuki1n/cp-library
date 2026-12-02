// bfs の verify 用（重み 0 / 1）。AtCoder に提出するコード。
// https://atcoder.jp/contests/arc005/tasks/arc005_3
//   g++ -std=gnu++20 -O2 -I../../.. FILE.cpp
#include <iostream>
#include <string>
#include <vector>

#include "../../../graph/bfs.hpp"
#include "../../../graph/graph.hpp"

int main() {
  int H, W;
  std::cin >> H >> W;
  std::vector<std::string> S(H);
  for (auto& s : S) std::cin >> s;

  // 塀のマスに入るときだけ重み 1（壊す回数）
  graph<int> g(H * W, true);
  int s = 0, t = 0;
  const int di[4] = {1, 0, -1, 0}, dj[4] = {0, 1, 0, -1};
  for (int i = 0; i < H; i++)
    for (int j = 0; j < W; j++) {
      if (S[i][j] == 's') s = i * W + j;
      if (S[i][j] == 'g') t = i * W + j;
      for (int d = 0; d < 4; d++) {
        int ni = i + di[d], nj = j + dj[d];
        if (0 <= ni && ni < H && 0 <= nj && nj < W) g.add_edge(i * W + j, ni * W + nj, S[ni][nj] == '#' ? 1 : 0);
      }
    }
  std::cout << (bfs(g, s).dist[t] <= 2 ? "YES" : "NO") << '\n';
  return 0;
}
