#include <numeric>
#include <utility>

// https://github.com/yuuki1n/cp-library/blob/main/math/crt.hpp

/*
 * 1 次合同式と中国剰余定理
 *
 *   linear_congruence(a, b, m)
 *     a x ≡ b (mod m) の解をすべて x ≡ r (mod m') の形で返す。m' = m / gcd(a, m)、0 <= r < m'。
 *     解が無ければ {0, 0}。O(log m)
 *   crt_merge(r1, m1, r2, m2)
 *     x ≡ r1 (mod m1) かつ x ≡ r2 (mod m2) を x ≡ r (mod m) の 1 本にまとめる。
 *     m = lcm(m1, m2)、0 <= r < m。m1, m2 は互いに素でなくてよい。解が無ければ {0, 0}。O(log m)
 *
 *   どちらも a, b, r1, r2 は負でも法以上でもよい。法は 1 以上。
 *   T は long long か __int128。m と m2 は long long に収まること。crt_merge は lcm(m1, m2) も T に収まること。
 *   法を増やしていくときは、新しく足すほうを m2 に渡す。
 *   ACL の crt と違い、T = __int128 なら法の積が 10^18 を超えても使え、1 本ずつ足しながら途中で判定もできる。
 *
 *   法を足していくと lcm はすぐ大きくなる。答えの範囲が [l, r] と分かっているなら、
 *   m > r - l になった時点で候補は 1 点だけなので、そこで打ち切ってその点を直接調べるとよい。
 *
 * 使用例:
 *   linear_congruence(4LL, 6LL, 10LL);              // {4, 5}（x = 4, 9）
 *   auto [r, m] = crt_merge(2LL, 3LL, 3LL, 5LL);    // {8, 15}
 *   crt_merge(1LL, 4LL, 2LL, 6LL);                  // {0, 0}（偶奇が合わない）
 *
 *   // 合同式の列をまとめる（ACL の crt の __int128 版）
 *   __int128 r = 0, m = 1;
 *   rep(i, N) {
 *     tie(r, m) = crt_merge<__int128>(r, m, R[i], M[i]);
 *     if (m == 0) return print("No");
 *   }
 */

namespace crt_internal {
// 0 <= 返り値 < m
template <class T> T safe_mod(T a, T m) {
  a %= m;
  return a < 0 ? a + m : a;
}
// a * x ≡ 1 (mod n) となる 0 <= x < n。gcd(a, n) = 1、1 <= n
inline long long inv(long long a, long long n) {
  long long b = n, x = 1, y = 0;
  while (b) {
    long long q = a / b;
    a -= q * b, std::swap(a, b);
    x -= q * y, std::swap(x, y);
  }
  return x < 0 ? x + n : x;
}
}  // namespace crt_internal

template <class T> std::pair<T, T> linear_congruence(T a, T b, T m) {
  using namespace crt_internal;
  long long a2 = (long long)safe_mod(a, m), b2 = (long long)safe_mod(b, m), m2 = (long long)m;
  long long g = std::gcd(a2, m2);
  if (b2 % g) return {0, 0};
  // 両辺と法を g で割ると a / g は n の中で逆元を持つ
  long long n = m2 / g;
  return {(T)((__int128)(b2 / g) * inv(a2 / g % n, n) % n), (T)n};
}

template <class T> std::pair<T, T> crt_merge(T r1, T m1, T r2, T m2) {
  using namespace crt_internal;
  r1 = safe_mod(r1, m1), r2 = safe_mod(r2, m2);
  // x = r1 + m1 t とおくと m1 t ≡ r2 - r1 (mod m2)
  auto [t, n] = linear_congruence(m1, r2 - r1, m2);
  if (n == 0) return {0, 0};
  return {r1 + m1 * t, m1 * n};
}
