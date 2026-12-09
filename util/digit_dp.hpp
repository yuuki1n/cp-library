#include <cassert>
#include <string>
#include <type_traits>
#include <vector>

// https://github.com/yuuki1n/cp-library/blob/main/util/digit_dp.hpp

/*
 * digit_dp : 上限以下の整数を、桁を左から読む状態機械で数える。O(桁数 * m * base)
 *
 *   digit_dp<T>(n, m, s0, nxt, add, base)      [0, n] を数える
 *   digit_dp<T>(l, r, m, s0, nxt, add, base)   [l, r] を数える。T に -= が要る
 *   戻り値は長さ m の列で、res[s] = 最後に状態 s で終わった数の合計
 *
 *   T       状態ごとに持つ値。個数なら ll や mint。T() が 0、T(1) が 1 通り、+= で合流
 *   n, l, r 範囲の端。桁を並べた文字列
 *   m       状態の個数。状態は 0 .. m-1 の整数。多次元なら a * B + b のように 1 つにまとめる
 *   s0      数がまだ始まっていない（先頭のゼロの間の）状態
 *   nxt     次の状態を返す関数。置けない桁なら -1
 *   add     値の足し込み。省略すると +=。総和など個数以外を数えるときだけ書く
 *   base    基数（2 .. 10）。省略すると 10
 *
 *   nxt(s, d, first, k)            引数は後ろから省ける：(s, d) / (s, d, first)
 *   add(dst, src, s, d, first, k)  dst に src を足し込む。引数は 6 個とも受け取る
 *     s      今の状態
 *     d      置く桁
 *     first  その数の 1 桁目なら true。このとき s は s0 で、直前の桁は無い
 *     k      右から数えた位置で、d の重みは base^k。上限の桁数が基準で、上限 54321 の
 *            もとでの 5 は 00005 と見るので k = 0
 *
 *   先頭のゼロでは nxt も add も呼ばれず、状態は s0 のまま進む。数 0 は res[s0] に
 *   1 個残る。答えに使う状態と s0 が重なるなら、1 を引くか、m を 1 増やして空いた
 *   番号を s0 にする（このとき 1 桁目は first を見て初期値から始める）。
 *
 * 使用例:
 *   // N 以下で桁和が 3 の倍数の個数。状態は桁和 mod 3
 *   auto r = digit_dp<mint>(S, 3, 0, [](int s, int d) { return (s + d) % 3; });
 *   print(r[0]);   // 数 0 も含む
 *
 *   // N 以下で桁積が M の倍数（0 を含まない）。0 .. M-1 が積、M が 0 を含んだ、M+1 が始まる前
 *   auto r = digit_dp<ll>(S, M + 2, M + 1, [&](int s, int d, bool first) {
 *     return d == 0 || s == M ? M : (first ? 1 : s) * d % M;
 *   });
 *   print(r[0]);
 *
 *   // 隣り合う桁の差の総和。状態は直前の桁で、値は {個数, 総和}
 *   struct V {
 *     mint cnt, sum;
 *     V() = default;
 *     explicit V(int o) : cnt(o) {}
 *     V& operator+=(const V& o) { return cnt += o.cnt, sum += o.sum, *this; }
 *   };
 *   auto r = digit_dp<V>(S, 10, 0, [](int, int d) { return d; },
 *                        [](V& a, const V& b, int s, int d, bool first, int) {
 *                          a.cnt += b.cnt, a.sum += b.sum;
 *                          if (!first) a.sum += b.cnt * abs(s - d);
 *                        });
 */
namespace digit_dp_internal {
// 既定の足し込み。桁は見ずにただ合流する
struct plus_ {
  template <class T> void operator()(T& a, const T& b, int, int, bool, int) const { a += b; }
};

template <class F> int call(F& f, int s, int d, bool first, int k) {
  if constexpr (std::is_invocable_v<F, int, int, bool, int>) return f(s, d, first, k);
  else if constexpr (std::is_invocable_v<F, int, int, bool>) return f(s, d, first);
  else return f(s, d);
}

// 文字列を 1 減らす。桁数は変えない（"100" -> "099"）。"0" は渡さないこと
inline std::string dec(std::string s, int base) {
  int i = (int)s.size() - 1;
  while (i >= 0 && s[i] == '0') s[i--] = char('0' + base - 1);
  assert(i >= 0 && "0 より小さくはできない");
  s[i]--;
  return s;
}
}  // namespace digit_dp_internal

template <class T = long long, class F, class G = digit_dp_internal::plus_>
std::vector<T> digit_dp(const std::string& n, int m, int s0, F nxt, G add = {}, int base = 10) {
  assert(2 <= base && base <= 10);
  assert(0 <= s0 && s0 < m);
  int len = (int)n.size();
  // cur[tight][lead][s]。tight は上限に張り付いているか、lead はまだ先頭のゼロか
  std::vector<std::vector<T>> cur(4, std::vector<T>(m)), nx(4, std::vector<T>(m));
  cur[3][s0] = T(1);  // 3 = tight かつ lead
  for (int i = 0; i < len; i++) {
    int t = n[i] - '0', k = len - 1 - i;
    assert(0 <= t && t < base && "桁が基数に収まっていない");
    for (auto& v : nx) std::fill(v.begin(), v.end(), T());
    for (int b = 0; b < 4; b++) {
      bool tight = b & 2, lead = b & 1;
      for (int s = 0; s < m; s++) {
        const T& v = cur[b][s];
        int hi = tight ? t : base - 1;
        for (int d = 0; d <= hi; d++) {
          int nt = tight && d == t ? 2 : 0;
          // 先頭のゼロの間は数がまだ始まっていない。状態も値もそのまま運ぶ
          if (lead && d == 0) {
            nx[nt | 1][s] += v;
            continue;
          }
          // ここまで来たら d は実際の桁。lead が立っていればこの数の 1 桁目
          int ns = digit_dp_internal::call(nxt, s, d, lead, k);
          if (ns < 0) continue;
          add(nx[nt][ns], v, s, d, lead, k);
        }
      }
    }
    cur.swap(nx);
  }
  std::vector<T> res(m);
  for (int b = 0; b < 4; b++)
    for (int s = 0; s < m; s++) res[s] += cur[b][s];
  return res;
}

// [l, r] を数える。f(r) - f(l-1) なので T に -= が要る
template <class T = long long, class F, class G = digit_dp_internal::plus_>
std::vector<T> digit_dp(const std::string& l, const std::string& r, int m, int s0, F nxt, G add = {}, int base = 10) {
  assert(l.size() <= r.size() && "l <= r であること");
  std::vector<T> res = digit_dp<T>(r, m, s0, nxt, add, base);
  if (l == "0") return res;
  std::vector<T> sub = digit_dp<T>(digit_dp_internal::dec(l, base), m, s0, nxt, add, base);
  for (int s = 0; s < m; s++) res[s] -= sub[s];
  return res;
}
