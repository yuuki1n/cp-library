#include <algorithm>
#include <cassert>
#include <deque>
#include <vector>

// https://github.com/yuuki1n/cp-library/blob/main/graph/bfs.hpp

/*
 * bfs : 単一始点最短路（辺の重みが 0 か 1 のとき。0-1 BFS）。O(n + m)
 *
 *   bfs(g, s)        始点 s から
 *   bfs(g, src)      多始点（src は vector<int>）
 *   bfs(g, s, inf)   未到達を表す値を指定する
 *
 *   dist[v]        最短距離。未到達なら inf
 *   reachable(v)   dist[v] < inf
 *   par[v]         最短路木での直前の頂点。始点と未到達は -1
 *   par_edge[v]    そこへ来るのに使った辺番号。始点と未到達は -1
 *   path(t)        始点から t への頂点列。未到達なら空
 *
 *   dijkstra.hpp と同じ形で使える。重みが 0 / 1 以外なら assert で止まる。
 *   graph の add_edge は重みの既定が 1 なので、重みなしで作れば普通の BFS になる。
 *   dist は常に long long。inf の既定はテンプレートの LINF と同じ 2002003004005006007。
 *   graph.hpp の graph を渡す前提だが include はしない。size() と g[u]
 *   （辺が to / w / id を持つ）があれば何でも渡せる。
 *
 * 使用例:
 *   bfs b(g, 0);
 *   print(b.reachable(N - 1) ? b.dist[N - 1] : -1);
 *   print(b.path(N - 1));
 *
 *   bfs b2(g, vi{0, 3, 5});     // 多始点
 */
template <class G> struct bfs {
  std::vector<long long> dist;
  std::vector<int> par;       // 直前の頂点
  std::vector<int> par_edge;  // そこへ来るのに使った辺番号
  long long inf;

  bfs(const G& g, int s, long long inf_ = 2002003004005006007LL) : bfs(g, std::vector<int>{s}, inf_) {}

  bfs(const G& g, const std::vector<int>& src, long long inf_ = 2002003004005006007LL)
      : dist(g.size(), inf_), par(g.size(), -1), par_edge(g.size(), -1), inf(inf_) {
    std::deque<int> dq;
    std::vector<char> done(g.size());
    for (int s : src) {
      assert(0 <= s && s < g.size());
      dist[s] = 0;
      dq.push_back(s);
    }
    while (!dq.empty()) {
      int u = dq.front();
      dq.pop_front();
      if (done[u]) continue;  // 先に短い距離で取り出し済み
      done[u] = 1;
      for (const auto& e : g[u]) {
        assert(e.w == 0 || e.w == 1);
        long long nd = dist[u] + (e.w ? 1 : 0);
        if (nd >= dist[e.to]) continue;
        dist[e.to] = nd;
        par[e.to] = u;
        par_edge[e.to] = e.id;
        if (e.w) dq.push_back(e.to);
        else dq.push_front(e.to);
      }
    }
  }

  bool reachable(int v) const { return dist[v] < inf; }

  // s から t への頂点列。未到達なら空
  std::vector<int> path(int t) const {
    if (!reachable(t)) return {};
    std::vector<int> ret;
    for (int v = t; v != -1; v = par[v]) ret.push_back(v);
    std::reverse(ret.begin(), ret.end());
    return ret;
  }
};
