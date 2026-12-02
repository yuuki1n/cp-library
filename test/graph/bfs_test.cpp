// bfs.hpp の検証。重み 0 / 1 の Bellman-Ford と突き合わせる。
//   g++ -std=gnu++20 -O2 -Wall -Wextra -I.. bfs_test.cpp -o bfs_test
#include "../../graph/bfs.hpp"

#include <array>
#include <chrono>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

#include "../../graph/graph.hpp"

using ll = long long;
using namespace std;

int ng = 0;        // 今のブロックの NG 件数（report のたびに 0 に戻す）
int ng_total = 0;  // 全体の NG 件数
void check(bool ok, const string& msg) {
  if (!ok && ng < 5) printf("  NG: %s\n", msg.c_str());
  if (!ok) ng++, ng_total++;
}
void report(const string& name) {
  printf("%-30s : %s\n", name.c_str(), ng ? "NG" : "OK");
  ng = 0;
}

constexpr ll INF = 2002003004005006007LL;  // bfs の既定 inf と同じ値

// 参照実装: Bellman-Ford（多始点対応）。辺は {from, to, w}
vector<ll> bellman(int n, const vector<array<int, 3>>& es, const vector<int>& src) {
  vector<ll> d(n, INF);
  for (int s : src) d[s] = 0;
  for (int it = 0; it < n; it++)
    for (auto& e : es)
      if (d[e[0]] < INF && d[e[0]] + e[2] < d[e[1]]) d[e[1]] = d[e[0]] + e[2];
  return d;
}

// dist・reachable・path・par_edge をまとめて確かめる
template <class G> void check_all(const G& g, const bfs<G>& b, const vector<ll>& want, const vector<int>& src) {
  int n = g.size();
  for (int v = 0; v < n; v++) {
    check(b.dist[v] == want[v], "dist");
    check(b.reachable(v) == (want[v] < INF), "reachable");
  }
  for (int t = 0; t < n; t++) {
    auto p = b.path(t);
    if (!b.reachable(t)) {
      check(p.empty() && b.par[t] == -1 && b.par_edge[t] == -1, "未到達なら path は空で par は -1");
      continue;
    }
    bool is_src = false;
    for (int s : src) is_src |= p.front() == s;
    check(is_src && p.back() == t, "path の両端");
    ll sum = 0;
    for (size_t i = 0; i + 1 < p.size(); i++) {
      int v = p[i + 1], id = b.par_edge[v];
      bool ok = false;
      for (auto& e : g[p[i]])
        if (e.to == v && e.id == id) ok = true, sum += e.w;
      check(ok, "par_edge が p[i] から p[i+1] への実在する辺");
    }
    check(sum == b.dist[t], "par_edge の重みの合計が dist と一致");
  }
}

// n 頂点 m 辺のランダムなグラフ。w01 なら重みは 0 / 1、そうでなければ既定の 1
template <class W> pair<graph<W>, vector<array<int, 3>>> random_graph(mt19937& rng, int n, int m, bool directed, bool w01) {
  graph<W> g(n, directed);
  vector<array<int, 3>> es;
  for (int i = 0; i < m; i++) {
    int u = (int)(rng() % n), v = (int)(rng() % n), w = w01 ? (int)(rng() % 2) : 1;
    w01 ? g.add_edge(u, v, W(w)) : g.add_edge(u, v);
    es.push_back({u, v, w});
    if (!directed) es.push_back({v, u, w});
  }
  return {g, es};
}

int main() {
  mt19937 rng(20261202);

  for (bool w01 : {false, true}) {
    string tag = w01 ? "（重み 0 / 1）" : "（重みなし）";
    for (int iter = 0; iter < 400; iter++) {  // ---- 無向グラフ ----
      int n = 1 + (int)(rng() % 12), m = (int)(rng() % 20);
      auto [g, es] = random_graph<ll>(rng, n, m, false, w01);
      int s = (int)(rng() % n);
      check_all(g, bfs(g, s), bellman(n, es, {s}), {s});
    }
    report("無向グラフ" + tag);

    for (int iter = 0; iter < 400; iter++) {  // ---- 有向グラフ ----
      int n = 1 + (int)(rng() % 12), m = (int)(rng() % 25);
      auto [g, es] = random_graph<int>(rng, n, m, true, w01);
      int s = (int)(rng() % n);
      check_all(g, bfs(g, s), bellman(n, es, {s}), {s});
    }
    report("有向グラフ" + tag);

    for (int iter = 0; iter < 300; iter++) {  // ---- 多始点（重複あり） ----
      int n = 1 + (int)(rng() % 12), m = (int)(rng() % 25);
      auto [g, es] = random_graph<ll>(rng, n, m, true, w01);
      int k = 1 + (int)(rng() % n);
      vector<int> src;
      for (int i = 0; i < k; i++) src.push_back((int)(rng() % n));
      bfs b(g, src);
      check_all(g, b, bellman(n, es, src), src);
      for (int s : src) check(b.dist[s] == 0 && b.par[s] == -1, "始点の距離は 0 で par は -1");
    }
    report("多始点" + tag);
  }

  {  // ---- 端のケース ----
    graph<ll> z(4, true);
    z.add_edge(0, 0);     // 自己ループ
    z.add_edge(0, 1);     // 重み 1 で先に届く
    z.add_edge(0, 2, 0);  // 重み 0
    z.add_edge(2, 1, 0);  // 0 + 0 で 1 に届き直す
    z.add_edge(1, 3, 1);
    bfs bz(z, 0);
    check(bz.dist[0] == 0 && bz.dist[1] == 0 && bz.dist[2] == 0 && bz.dist[3] == 1, "自己ループ / 重み 0 で縮む");
    check(bz.par[0] == -1, "自己ループで始点の par が変わらない");
    check(bz.par_edge[1] == 3 && bz.path(3) == vector<int>{0, 2, 1, 3}, "縮んだら par_edge を書き換える");

    graph<ll> iso(3, true);
    bfs bi(iso, 0);
    check(bi.inf == INF && bi.dist[1] == INF && !bi.reachable(1), "既定の inf は LINF");
    check(bi.path(1).empty(), "未到達の path は空");
    check(bi.path(0) == vector<int>{0}, "始点自身の path");

    graph<ll> one(1);
    check(bfs(one, 0).dist[0] == 0, "頂点 1 個");

    bfs bx(iso, 0, (1LL << 40) - 1);
    check(bx.inf == (1LL << 40) - 1 && bx.dist[2] == bx.inf && !bx.reachable(2), "inf を指定できる");
    report("端のケース");
  }

#ifdef _GLIBCXX_DEBUG
  puts("速度計測                       : _GLIBCXX_DEBUG のため省略");
#else
  {  // ---- 速度 ----
    const int N = 200000, M = 400000;
    for (bool w01 : {false, true}) {
      graph<int> g(N, true);
      for (int i = 0; i < M; i++) g.add_edge((int)(rng() % N), (int)(rng() % N), w01 ? (int)(rng() % 2) : 1);
      auto st = chrono::steady_clock::now();
      bfs b(g, 0);
      ll cnt = 0;
      for (int v = 0; v < N; v++) cnt += b.reachable(v);
      printf("%-30s : %lld ms  (到達 %lld / %d)\n", w01 ? "速度 N=2e5 M=4e5 重み 0/1" : "速度 N=2e5 M=4e5 重みなし",
             (long long)chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - st).count(), cnt, N);
    }
  }
#endif

  printf(ng_total ? "\nNG %d 件\n" : "\nすべて OK\n", ng_total);
  return ng_total ? 1 : 0;
}
