// persistent_segtree の verify 用。
// https://atcoder.jp/contests/abc453/tasks/abc453_g
//   g++ -std=gnu++20 -O2 -I../../.. FILE.cpp
//
// N 本の列それぞれに版の根を持たせる。列の丸ごとコピーは根の代入だけで O(1)。
#include <cstdio>
#include <vector>

#include "../../../data_structure/persistent_segtree.hpp"

long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }

int main() {
  int n, m, q;
  if (scanf("%d %d %d", &n, &m, &q) != 3) return 0;
  persistent_segtree<long long, op, e> seg(m);
  std::vector<int> root(n, 0);  // 全部の列が版 0（全部 0）から始まる
  while (q--) {
    int t, x, y;
    if (scanf("%d %d %d", &t, &x, &y) != 3) return 0;
    x--;
    if (t == 1) root[x] = root[y - 1];
    else {
      long long z;
      if (scanf("%lld", &z) != 1) return 0;
      if (t == 2) root[x] = seg.set(root[x], y - 1, z);
      else printf("%lld\n", seg.prod(root[x], y - 1, (int)z));
    }
  }
  return 0;
}
