// data_structure/segtree2d.hpp の検証。総当たりと突き合わせる。
//   g++ -std=gnu++20 -O2 -Wall -Wextra -I.. segtree2d_test.cpp -o segtree2d_test
#include "../../data_structure/segtree2d.hpp"

#include <algorithm>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>

using ll = long long;
using ull = unsigned long long;
using namespace std;

int failed = 0;
void check(bool ok, const char* what) {
  if (!ok) printf("  NG: %s\n", what), failed++;
}

ll add(ll a, ll b) { return a + b; }
ll zero() { return 0; }
ll mx(ll a, ll b) { return max(a, b); }
ll mx_e() { return -(1LL << 60); }
ll gc(ll a, ll b) { return gcd(a, b); }
constexpr ll M = 998244353;
ll mul(ll a, ll b) { return a * b % M; }
ll one() { return 1; }

// g を総当たりの正解として、全長方形（空も含む）と all_prod を照合する
template <ll (*op)(ll, ll), ll (*e)()> bool all_rects(const segtree2d<ll, op, e>& s, const vector<vector<ll>>& g) {
  int h = (int)g.size(), w = h ? (int)g[0].size() : 0;
  if (s.h() != h || s.w() != w) return false;
  ll tot = e();
  for (int i = 0; i < h; i++)
    for (int j = 0; j < w; j++) {
      if (s.get(i, j) != g[i][j]) return false;
      tot = op(tot, g[i][j]);
    }
  if (s.all_prod() != tot) return false;
  for (int i0 = 0; i0 <= h; i0++)
    for (int j0 = 0; j0 <= w; j0++) {
      vector<ll> col(w, e());  // col[j] = 列 j の [i0, i1) の積
      for (int i1 = i0; i1 <= h; i1++) {
        if (i1 > i0)
          for (int j = j0; j < w; j++) col[j] = op(col[j], g[i1 - 1][j]);
        ll acc = e();
        for (int j1 = j0; j1 <= w; j1++) {
          if (j1 > j0) acc = op(acc, col[j1 - 1]);
          if (s.prod(i0, j0, i1, j1) != acc) return false;
        }
      }
    }
  return true;
}

template <ll (*op)(ll, ll), ll (*e)()> int run(int h, int w, mt19937_64& rng, ll lo, ll hi) {
  auto rnd = [&] { return lo + ll(rng() % ull(hi - lo + 1)); };
  vector<vector<ll>> g(h, vector<ll>(w));
  for (auto& r : g)
    for (auto& x : r) x = rnd();
  segtree2d<ll, op, e> s(g);
  int bad = !all_rects(s, g);
  // 1 点更新を混ぜる（最後に全長方形で照合）
  for (int t = 0; h && w && t < 10; t++) {
    int i = int(rng() % h), j = int(rng() % w);
    g[i][j] = rnd(), s.set(i, j, g[i][j]);
    bad += !all_rects(s, g);
  }
  // 全部 e() で作ってから set で埋めても同じになる
  segtree2d<ll, op, e> z(h, w);
  for (int i = 0; i < h; i++)
    for (int j = 0; j < w; j++) z.set(i, j, g[i][j]);
  bad += !all_rects(z, g);
  return bad;
}

int main() {
  mt19937_64 rng(20261116);

  {  // ---- 0〜12 の全サイズで、全長方形・1 点更新・e() からの構築 ----
    int bad = 0;
    for (int h = 0; h <= 12; h++)
      for (int w = 0; w <= 12; w++) {
        if (h == 0 && w) continue;
        bad += run<add, zero>(h, w, rng, -1000, 1000);
        bad += run<mx, mx_e>(h, w, rng, -1000, 1000);
        bad += run<gc, zero>(h, w, rng, 1, 36);
        bad += run<mul, one>(h, w, rng, 0, M - 1);
      }
    check(bad == 0, "全長方形（和 / max / gcd / mod 積）");
    printf("全長方形           : %s\n", bad ? "NG" : "OK");
  }

  {  // ---- 大きめの配列でランダムな更新と質問 ----
    int bad = 0;
    for (auto [h, w] : vector<pair<int, int>>{{1, 300}, {300, 1}, {37, 53}, {64, 64}, {65, 63}}) {
      vector<vector<ll>> g(h, vector<ll>(w));
      for (auto& r : g)
        for (auto& x : r) x = ll(rng() % 2001) - 1000;
      segtree2d<ll, add, zero> s(g);
      for (int q = 0; q < 3000; q++) {
        if (rng() % 3 == 0) {
          int i = int(rng() % h), j = int(rng() % w);
          g[i][j] = ll(rng() % 2001) - 1000, s.set(i, j, g[i][j]);
          continue;
        }
        int i0 = int(rng() % (h + 1)), i1 = int(rng() % (h + 1)), j0 = int(rng() % (w + 1)), j1 = int(rng() % (w + 1));
        if (i0 > i1) swap(i0, i1);
        if (j0 > j1) swap(j0, j1);
        ll acc = 0;
        for (int i = i0; i < i1; i++)
          for (int j = j0; j < j1; j++) acc += g[i][j];
        bad += s.prod(i0, j0, i1, j1) != acc;
      }
    }
    check(bad == 0, "ランダムな更新と質問");
    printf("ランダム           : %s\n", bad ? "NG" : "OK");
  }

  {  // ---- 既定構築 ----
    segtree2d<ll, add, zero> s;
    bool ok = s.h() == 0 && s.w() == 0 && s.all_prod() == 0;
    check(ok, "既定構築は空");
    printf("既定構築           : %s\n", ok ? "OK" : "NG");
  }

  printf(failed ? "\nNG %d 件\n" : "\nすべて OK\n", failed);
  return failed ? 1 : 0;
}
