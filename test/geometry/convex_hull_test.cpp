// geometry/convex_hull.hpp の検証。総当たりと突き合わせる。
//   g++ -std=gnu++20 -O2 -Wall -Wextra -I.. convex_hull_test.cpp -o convex_hull_test
#include "../../geometry/convex_hull.hpp"

#include <algorithm>
#include <cstdio>
#include <random>
#include <set>
#include <vector>

using ll = long long;
using P = std::pair<ll, ll>;
using namespace std;

int failed = 0;
void check(bool ok, const char* what) {
  if (!ok) printf("  NG: %s\n", what), failed++;
}

ll cr(P o, P a, P b) { return (a.first - o.first) * (b.second - o.second) - (a.second - o.second) * (b.first - o.first); }
// p が線分 ab 上（端を含む）にあるか
bool on_seg(P p, P a, P b) {
  return cr(a, b, p) == 0 && min(a.first, b.first) <= p.first && p.first <= max(a.first, b.first) && min(a.second, b.second) <= p.second &&
         p.second <= max(a.second, b.second);
}
// p が三角形 abc の中（周を含む）にあるか
bool in_tri(P p, P a, P b, P c) {
  ll x = cr(a, b, p), y = cr(b, c, p), z = cr(c, a, p);
  return (x >= 0 && y >= 0 && z >= 0) || (x <= 0 && y <= 0 && z <= 0);
}

// 頂点 = ほかの点の凸包に入らない点。ほかの 3 点の三角形か 2 点の線分に入れば頂点ではない
set<P> brute(const vector<P>& a) {
  vector<P> u(a);
  sort(u.begin(), u.end());
  u.erase(unique(u.begin(), u.end()), u.end());
  int n = (int)u.size();
  set<P> res;
  for (int i = 0; i < n; i++) {
    bool inside = false;
    for (int j = 0; j < n && !inside; j++)
      for (int k = 0; k < n && !inside; k++) {
        if (j == i || k == i || j == k) continue;
        if (on_seg(u[i], u[j], u[k])) inside = true;
        for (int l = 0; l < n && !inside; l++)
          if (l != i && l != j && l != k && cr(u[j], u[k], u[l]) != 0 && in_tri(u[i], u[j], u[k], u[l])) inside = true;
      }
    if (!inside) res.insert(u[i]);
  }
  return res;
}

int main() {
  mt19937_64 rng(20261209);

  {  // ---- ランダムな点（重なりや一直線が出やすい狭い範囲）----
    int bad = 0;
    for (int t = 0; t < 3000; t++) {
      int n = int(rng() % 12), w = int(rng() % 5) + 1;
      vector<P> a(n);
      for (auto& [x, y] : a) x = ll(rng() % (2 * w + 1)) - w, y = ll(rng() % (2 * w + 1)) - w;
      if (rng() % 4 == 0)  // 全部を 1 本の直線に乗せる
        for (auto& [x, y] : a) y = 2 * x + 1;
      auto h = convex_hull(a);
      set<P> want = brute(a);
      // 頂点の集合が一致し、重複がない
      if (set<P>(h.begin(), h.end()) != want || h.size() != want.size()) {
        bad++;
        continue;
      }
      // 始点は最小の点、3 点以上なら反時計回り（どの連続 3 点も左に曲がる）
      if (!h.empty() && h[0] != *want.begin()) bad++;
      int m = (int)h.size();
      if (m >= 3)
        for (int i = 0; i < m; i++)
          if (cr(h[i], h[(i + 1) % m], h[(i + 2) % m]) <= 0) bad++;
      // 面積の 2 倍は、凸包を h[0] から扇形に分けた三角形の和と等しい
      ll s = 0;
      for (int i = 1; i + 1 < m; i++) s += cr(h[0], h[i], h[i + 1]);
      if (area2(h) != s) bad++;
    }
    check(bad == 0, "ランダムな点");
    printf("ランダムな点       : %s\n", bad ? "NG" : "OK");
  }

  {  // ---- 端の形と大きな座標 ----
    const ll M = 1000000000;
    bool ok = convex_hull(vector<P>{}).empty() && area2(vector<P>{}) == 0;
    ok &= convex_hull(vector<P>{{3, 4}, {3, 4}}) == vector<P>{{3, 4}};
    ok &= convex_hull(vector<P>{{5, 0}, {0, 0}}) == (vector<P>{{0, 0}, {5, 0}});
    // 2e9 四方の正方形。外積も面積の 2 倍も 8e18 で、long long の端に近い
    vector<P> sq{{M, M}, {-M, -M}, {M, -M}, {-M, M}, {0, 0}, {0, -M}};
    auto h = convex_hull(sq);
    ok &= h == (vector<P>{{-M, -M}, {M, -M}, {M, M}, {-M, M}});
    ok &= area2(h) == 8 * M * M;
    // 時計回りに並べれば負になる
    reverse(h.begin(), h.end());
    ok &= area2(h) == -8 * M * M;
    // 凸でない多角形（L 字）にもそのまま使える
    ok &= area2(vector<P>{{0, 0}, {2, 0}, {2, 1}, {1, 1}, {1, 2}, {0, 2}}) == 6;
    check(ok, "端の形と大きな座標");
    printf("端の形と大きな座標 : %s\n", ok ? "OK" : "NG");
  }

  printf(failed ? "\nNG %d 件\n" : "\nすべて OK\n", failed);
  return failed ? 1 : 0;
}
