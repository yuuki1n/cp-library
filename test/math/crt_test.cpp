// math/crt.hpp の検証。総当たりと突き合わせる。
//   g++ -std=gnu++20 -O2 -Wall -Wextra -I.. crt_test.cpp -o crt_test
#include "../../math/crt.hpp"

#include <cstdio>
#include <numeric>
#include <random>

using ll = long long;
using i128 = __int128;
using namespace std;

int failed = 0;
void check(bool ok, const char* what) {
  if (!ok) printf("  NG: %s\n", what), failed++;
}
ll md(ll a, ll m) { return (a % m + m) % m; }
i128 md(i128 a, i128 m) { return (a % m + m) % m; }

int main() {
  mt19937_64 rng(1);
  auto rnd = [&](ll lo, ll hi) { return lo + (ll)(rng() % (unsigned long long)(hi - lo + 1)); };

  // linear_congruence: 0 <= x < m の解を全部数えて、x ≡ r (mod m') の形と一致するか
  for (int it = 0; it < 20000; it++) {
    ll m = rnd(1, 40), a = rnd(-100, 100), b = rnd(-100, 100);
    auto [r, n] = linear_congruence(a, b, m);
    bool any = false, ok = true;
    for (ll x = 0; x < m; x++) {
      bool sol = md(a * x - b, m) == 0;
      any |= sol;
      if (n != 0 && sol != (x % n == r)) ok = false;
    }
    check(any ? (n == m / gcd(md(a, m), m) && 0 <= r && r < n && ok) : (r == 0 && n == 0), "linear_congruence small");
  }

  // crt_merge: 0 <= x < lcm の解を全部数える
  for (int it = 0; it < 20000; it++) {
    ll m1 = rnd(1, 30), m2 = rnd(1, 30), r1 = rnd(-100, 100), r2 = rnd(-100, 100);
    ll L = lcm(m1, m2);
    auto [r, m] = crt_merge(r1, m1, r2, m2);
    ll cnt = 0, x0 = -1;
    for (ll x = 0; x < L; x++)
      if (md(x - r1, m1) == 0 && md(x - r2, m2) == 0) cnt++, x0 = x;
    check(cnt <= 1, "crt brute: 解は lcm の中で高々 1 つ");
    check(cnt ? (r == x0 && m == L) : (r == 0 && m == 0), "crt_merge small");
  }

  // __int128 で法の積が 10^18 を超える。1 本ずつ足していき、毎回全部の式を満たすか見る
  for (int it = 0; it < 2000; it++) {
    i128 x = (i128)(rng() >> 1) * (i128)(rng() >> 8);  // 解の 1 つ。r - x が溢れないよう 2^119 未満
    i128 r = 0, m = 1;
    for (int k = 0; k < 6; k++) {
      ll mk = rnd(1, 2000000000);
      ll rk = (ll)md(x, (i128)mk) + mk * rnd(-3, 3);
      if (m > ((i128)1 << 120) / mk) break;  // lcm が 2^120 を超えうるなら打ち切る（掛ける前に判定する）
      i128 L = m / gcd((ll)(m % mk), mk) * mk;
      tie(r, m) = crt_merge<i128>(r, m, rk, mk);
      check(m == L && 0 <= r && r < m && md(r - x, m) == 0, "crt_merge i128");
    }
  }

  // 矛盾する式を足すと {0, 0}
  {
    auto [r, m] = crt_merge<i128>((i128)5, (i128)1000000000000000000LL * 10, (i128)6, (i128)4);
    check(r == 0 && m == 0, "crt_merge i128 矛盾");
  }
  // 端: 法 1、long long の上限近く
  {
    auto [r, m] = crt_merge(7LL, 1LL, -3LL, 1LL);
    check(r == 0 && m == 1, "法 1");
    ll big = 4000000000000000037LL;  // 素数でなくてよい
    auto [r2, m2] = crt_merge(-1LL, big, 0LL, 2LL);
    check(m2 == (big % 2 ? 2 * big : big) || m2 == 0, "上限近く");
    auto [r3, m3] = linear_congruence(-1LL, 1LL, 9000000000000000000LL);
    check(m3 == 9000000000000000000LL && r3 == 9000000000000000000LL - 1, "linear_congruence 上限近く");
  }

  if (failed)
    printf("FAILED %d\n", failed);
  else
    puts("all OK");
}
