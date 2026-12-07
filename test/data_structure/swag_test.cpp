// data_structure/swag.hpp の検証。std::deque を使った総当たりと突き合わせる。
//   g++ -std=gnu++20 -O2 -Wall -Wextra -I.. swag_test.cpp -o swag_test
#include "../../data_structure/swag.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <deque>
#include <random>
#include <string>

using ll = long long;
using namespace std;

int failed = 0;
void check(bool ok, const char* what) {
  if (!ok) printf("  NG: %s\n", what), failed++;
}

ll add(ll a, ll b) { return a + b; }
ll zero() { return 0; }
ll mn(ll a, ll b) { return min(a, b); }
ll inf() { return 1LL << 62; }
// 非可換：一次関数の合成。左を先に通す
constexpr ll M = 998244353;
struct F {
  ll a, b;
  bool operator==(const F&) const = default;
};
F comp(F l, F r) { return F{r.a * l.a % M, (r.a * l.b + r.b) % M}; }
F id() { return F{1, 0}; }
// 非可換で冪等でもない：文字列の連結
string cat(string a, string b) { return a + b; }
string emp() { return ""; }

// 4 種の操作をランダムに混ぜ、毎回 prod と size と取り出した値を比べる
template <class S, S (*op)(S, S), S (*e)(), class Gen> bool random_ops(mt19937_64& rng, int steps, int push_rate, Gen gen) {
  swag<S, op, e> sw;
  deque<S> dq;
  for (int t = 0; t < steps; t++) {
    int k = int(rng() % 100);
    if (dq.empty() || k < push_rate) {
      S x = gen();
      if (rng() & 1) sw.push_front(x), dq.push_front(x);
      else sw.push_back(x), dq.push_back(x);
    } else if (rng() & 1) {
      if (!(sw.pop_front() == dq.front())) return false;
      dq.pop_front();
    } else {
      if (!(sw.pop_back() == dq.back())) return false;
      dq.pop_back();
    }
    S want = e();
    for (auto& x : dq) want = op(want, x);
    if (sw.size() != (int)dq.size() || !(sw.prod() == want)) return false;
  }
  return true;
}

int main() {
  mt19937_64 rng(20261207);

  {  // ---- ランダムな操作列（増える・釣り合う・減る の 3 通りの比率）----
    int bad = 0;
    for (int rate : {30, 50, 70})
      for (int t = 0; t < 30; t++) {
        bad += !random_ops<ll, add, zero>(rng, 300, rate, [&] { return ll(rng() % 2001) - 1000; });
        bad += !random_ops<ll, mn, inf>(rng, 300, rate, [&] { return ll(rng() % 2001) - 1000; });
        bad += !random_ops<F, comp, id>(rng, 300, rate, [&] { return F{ll(rng() % M), ll(rng() % M)}; });
        bad += !random_ops<string, cat, emp>(rng, 300, rate, [&] { return string(1, char('a' + rng() % 26)); });
      }
    check(bad == 0, "ランダムな操作列（和 / min / 一次関数の合成 / 文字列連結）");
    printf("ランダムな操作列   : %s\n", bad ? "NG" : "OK");
  }

  {  // ---- 空と 1 個のときの出入り ----
    swag<string, cat, emp> sw;
    bool ok = sw.size() == 0 && sw.prod() == "";
    sw.push_back("a");
    ok &= sw.prod() == "a" && sw.pop_front() == "a" && sw.size() == 0;
    sw.push_front("b");
    ok &= sw.prod() == "b" && sw.pop_back() == "b" && sw.prod() == "";
    sw.push_back("c"), sw.push_front("b"), sw.push_back("d"), sw.push_front("a");
    ok &= sw.prod() == "abcd";
    ok &= sw.pop_back() == "d" && sw.pop_back() == "c" && sw.pop_back() == "b" && sw.prod() == "a";
    check(ok, "空と 1 個");
    printf("空と 1 個          : %s\n", ok ? "OK" : "NG");
  }

  {  // ---- 速度：片側に積んでから両端交互に取り出す（積み直しが偏ると O(n^2) になる形）----
    int n = 200000;
    auto t0 = chrono::steady_clock::now();
    swag<F, comp, id> sw;
    ll s = 0;
    for (int r = 0; r < 5; r++) {
      for (int i = 0; i < n; i++) sw.push_back(F{ll(i % M), 1});
      while (sw.size()) {
        s += sw.pop_front().a, s += sw.prod().b;
        if (sw.size()) s += sw.pop_back().a, s += sw.prod().b;
      }
    }
    auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
    check(ms < 2000, "両端交互の取り出しが遅い");
    printf("速度 両端交互 1e6  : %lld ms  (%lld)\n", (ll)ms, s % 10);
  }

  printf(failed ? "\nNG %d 件\n" : "\nすべて OK\n", failed);
  return failed ? 1 : 0;
}
