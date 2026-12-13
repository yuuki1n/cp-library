#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>

// https://github.com/yuuki1n/cp-library/blob/main/geometry/convex_hull.hpp

/*
 * convex_hull : 凸包（Andrew の単調鎖）。O(n log n)
 *
 *   convex_hull(P)   凸包の頂点を反時計回りに返す。x 最小（同じなら y 最小）の点から始まる
 *   area2(H)         多角形 H の面積の 2 倍。H が反時計回りなら正、時計回りなら負
 *
 *   点は pair<T, T> で (x, y)。T は long long などの整数を想定する。
 *   辺の途中にある点と、重なった点は返さない。点が 1 種類なら 1 個、
 *   全部が一直線に並ぶなら両端の 2 個、空なら空を返す。
 *   外積と area2 は整数なら __int128 で計算するので、座標の差が long long に
 *   収まれば途中で溢れない。area2 の答えは T に戻すので、T に収まること。
 *
 * 使用例:
 *   vector<pll> P(N);
 *   rep(i, N) { LL(x, y); P[i] = {x, y}; }
 *   auto H = convex_hull(P);
 *   print(len(H), area2(H));   // 凸包の頂点数と、面積の 2 倍
 */
namespace convex_hull_internal {
template <class T> using wide = std::conditional_t<std::is_integral_v<T>, __int128, T>;

// o -> a -> b が左に曲がるなら正、一直線なら 0
template <class T> wide<T> cross(const std::pair<T, T>& o, const std::pair<T, T>& a, const std::pair<T, T>& b) {
  using W = wide<T>;
  return W(a.first - o.first) * W(b.second - o.second) - W(a.second - o.second) * W(b.first - o.first);
}
}  // namespace convex_hull_internal

template <class T> std::vector<std::pair<T, T>> convex_hull(std::vector<std::pair<T, T>> p) {
  std::sort(p.begin(), p.end());
  p.erase(std::unique(p.begin(), p.end()), p.end());
  int n = (int)p.size();
  if (n <= 2) return p;
  // 左から右へ下側を、右から左へ上側を積む。左に曲がらない点（一直線も）は捨てる
  std::vector<std::pair<T, T>> h(2 * n);
  int k = 0;
  for (int i = 0; i < n; i++) {
    while (k >= 2 && convex_hull_internal::cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
    h[k++] = p[i];
  }
  for (int i = n - 2, lo = k + 1; i >= 0; i--) {
    while (k >= lo && convex_hull_internal::cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
    h[k++] = p[i];
  }
  h.resize(k - 1);  // 最後に積んだ点は始点と同じ
  return h;
}

template <class T> T area2(const std::vector<std::pair<T, T>>& h) {
  using W = convex_hull_internal::wide<T>;
  W s = 0;
  for (int i = 0, n = (int)h.size(); i < n; i++) {
    auto& a = h[i];
    auto& b = h[i + 1 == n ? 0 : i + 1];
    s += W(a.first) * W(b.second) - W(b.first) * W(a.second);
  }
  return T(s);
}
