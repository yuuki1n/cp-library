// convex_hull の verify 用。Library Checker に提出するコード。
// https://judge.yosupo.jp/problem/static_convex_hull
//   g++ -std=gnu++20 -O2 -I../../.. FILE.cpp
//
// 重なった点・一直線・空の入力を含む。辺の途中の点と重複を出さないことを突く。
#include <cstdio>
#include <utility>
#include <vector>

#include "../../../geometry/convex_hull.hpp"

int main() {
  int t;
  if (scanf("%d", &t) != 1) return 0;
  while (t--) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    std::vector<std::pair<long long, long long>> p(n);
    for (auto& [x, y] : p)
      if (scanf("%lld %lld", &x, &y) != 2) return 0;
    auto h = convex_hull(p);
    printf("%d\n", (int)h.size());
    for (auto& [x, y] : h) printf("%lld %lld\n", x, y);
  }
  return 0;
}
