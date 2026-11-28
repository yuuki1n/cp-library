// data_structure/persistent_segtree.hpp の検証。版ごとに配列を丸ごと持つ素朴な実装と突き合わせる。
//   g++ -std=gnu++20 -O2 -Wall -Wextra -I.. persistent_segtree_test.cpp -o persistent_segtree_test
#include "../../data_structure/persistent_segtree.hpp"

#include <chrono>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

using ll = long long;
using namespace std;

int ng = 0, ng_total = 0;
void check(bool ok, const string& msg) {
  if (!ok && ng < 5) printf("  NG: %s\n", msg.c_str());
  if (!ok) ng++, ng_total++;
}
void report(const string& name) {
  printf("%-38s : %s\n", name.c_str(), ng ? "NG" : "OK");
  ng = 0;
}

ll add(ll a, ll b) { return a + b; }
ll zero() { return 0; }
// 非可換: 1 次関数 x -> a x + b の合成（左を先に作用）。mod で丸める
constexpr ll M = 998244353;
struct F {
  ll a, b;
  bool operator==(const F& o) const { return a == o.a && b == o.b; }
};
F comp(F f, F g) { return {f.a * g.a % M, (f.b * g.a + g.b) % M}; }
F fid() { return {1, 0}; }

int main() {
  mt19937_64 rng(20261123);

  {  // 和。版を枝分かれさせながら、全版を素朴な配列と照合する
    for (int t = 0; t < 200; t++) {
      int n = 1 + (int)(rng() % 20);
      persistent_segtree<ll, add, zero> seg(n);
      vector<vector<ll>> arr;
      vector<int> root;
      if (rng() % 2) {
        vector<ll> v(n);
        for (auto& x : v) x = (ll)(rng() % 21) - 10;
        root.push_back(seg.build(v)), arr.push_back(v);
      } else {
        root.push_back(0), arr.push_back(vector<ll>(n, 0));
      }
      for (int q = 0; q < 40; q++) {
        int k = (int)(rng() % root.size()), p = (int)(rng() % n);
        ll x = (ll)(rng() % 21) - 10;
        auto v = arr[k];
        v[p] = x;
        root.push_back(seg.set(root[k], p, x)), arr.push_back(v);
      }
      for (int k = 0; k < (int)root.size(); k++) {
        ll tot = 0;
        for (int i = 0; i < n; i++) check(seg.get(root[k], i) == arr[k][i], "get"), tot += arr[k][i];
        check(seg.all_prod(root[k]) == tot, "all_prod");
        for (int l = 0; l <= n; l++) {
          ll s = 0;
          for (int r = l; r <= n; r++) {
            if (r > l) s += arr[k][r - 1];
            check(seg.prod(root[k], l, r) == s, "prod n=" + to_string(n) + " [" + to_string(l) + "," + to_string(r) + ")");
          }
        }
      }
    }
    report("和: 全版・全区間");
  }

  {  // 非可換な op（1 次関数の合成）で並び順を確かめる
    for (int t = 0; t < 200; t++) {
      int n = 1 + (int)(rng() % 20);
      persistent_segtree<F, comp, fid> seg(n);
      vector<F> v(n);
      for (auto& f : v) f = {(ll)(rng() % M), (ll)(rng() % M)};
      vector<vector<F>> arr{v};
      vector<int> root{seg.build(v)};
      for (int q = 0; q < 30; q++) {
        int k = (int)(rng() % root.size()), p = (int)(rng() % n);
        auto w = arr[k];
        w[p] = {(ll)(rng() % M), (ll)(rng() % M)};
        root.push_back(seg.set(root[k], p, w[p])), arr.push_back(w);
      }
      for (int k = 0; k < (int)root.size(); k++)
        for (int l = 0; l <= n; l++) {
          F s = fid();
          for (int r = l; r <= n; r++) {
            if (r > l) s = comp(s, arr[k][r - 1]);
            check(seg.prod(root[k], l, r) == s, "非可換 prod");
          }
        }
    }
    report("非可換な op");
  }

  {  // 版 0 から始めれば n が 10^9 でも build なしで使える
    int n = 1000000000;
    persistent_segtree<ll, add, zero> seg(n);
    check(seg.size() == n, "size");
    check(seg.prod(0, 0, n) == 0 && seg.get(0, n - 1) == 0, "版 0 は全部 e()");
    int a = seg.set(0, 0, 5), b = seg.set(a, n - 1, 7), c = seg.set(a, 123456789, -2);
    check(seg.prod(b, 0, n) == 12 && seg.prod(c, 0, n) == 3 && seg.prod(a, 0, n) == 5, "大きい n の和");
    check(seg.prod(b, 1, n - 1) == 0 && seg.prod(c, 123456789, 123456790) == -2, "大きい n の区間");
    check(seg.get(b, n - 1) == 7 && seg.get(c, n - 1) == 0, "大きい n の get");

    persistent_segtree<ll, add, zero> emp(0), def;
    check(emp.build({}) == 0 && emp.prod(0, 0, 0) == 0 && emp.all_prod(0) == 0, "n = 0");
    check(def.size() == 0, "既定構築");
    report("端のケース");
  }

  {  // 速度。n = 2e5 で set と prod を 2e5 回ずつ
    int n = 200000, q = 200000;
    persistent_segtree<ll, add, zero> seg(n);
    vector<int> root(n, 0);
    auto st = chrono::steady_clock::now();
    ll s = 0;
    for (int i = 0; i < q; i++) {
      int x = (int)(rng() % n), y = (int)(rng() % n);
      if (i % 3 == 0) root[x] = root[y];
      else if (i % 3 == 1) root[x] = seg.set(root[x], (int)(rng() % n), (ll)(rng() % 1000000000));
      else {
        int l = (int)(rng() % n), r = (int)(rng() % n);
        if (l > r) swap(l, r);
        s += seg.prod(root[x], l, r + 1);
      }
    }
    auto t = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - st).count();
    printf("%-38s : %lld ms (s=%lld)\n", "n=Q=2e5", (ll)t, s);
    check(t < 1000, "2e5 クエリが 1 秒以内");
    report("速度");
  }

  printf("\n合計 NG: %d\n", ng_total);
  return ng_total ? 1 : 0;
}
