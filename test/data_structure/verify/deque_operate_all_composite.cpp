// swag の verify 用。Library Checker に提出するコード。
// https://judge.yosupo.jp/problem/deque_operate_all_composite
//   g++ -std=gnu++20 -O2 -I../../.. FILE.cpp
//
// 両端の push / pop と、非可換な op（一次関数の合成）での prod を突く。
#include <cstdio>
#include <vector>

#include "../../../data_structure/swag.hpp"

constexpr unsigned long long MOD = 998244353;
struct F {
  unsigned long long a, b;
};
// 左を先に通す：r(l(x))
F op(F l, F r) { return F{r.a * l.a % MOD, (r.a * l.b + r.b) % MOD}; }
F e() { return F{1, 0}; }

namespace {
char buf[1 << 16];
int bl = 0, br = 0;
int getc_() {
  if (bl == br) {
    br = (int)fread(buf, 1, sizeof(buf), stdin);
    bl = 0;
    if (br <= 0) return -1;
  }
  return buf[bl++];
}
unsigned read_uint() {
  int c = getc_();
  while (c < '0') c = getc_();
  unsigned x = 0;
  while (c >= '0') {
    x = x * 10 + unsigned(c - '0');
    c = getc_();
  }
  return x;
}
}  // namespace

int main() {
  int q = (int)read_uint();
  swag<F, op, e> sw;

  std::vector<char> out;
  out.reserve(1 << 23);
  while (q--) {
    int t = (int)read_uint();
    if (t == 0 || t == 1) {
      unsigned a = read_uint(), b = read_uint();
      if (t == 0) sw.push_front(F{a, b});
      else sw.push_back(F{a, b});
    } else if (t == 2) {
      sw.pop_front();
    } else if (t == 3) {
      sw.pop_back();
    } else {
      unsigned long long x = read_uint();
      F f = sw.prod();
      x = (f.a * x + f.b) % MOD;
      char tmp[12];
      int k = 0;
      do tmp[k++] = char('0' + x % 10), x /= 10;
      while (x);
      while (k) out.push_back(tmp[--k]);
      out.push_back('\n');
    }
  }
  fwrite(out.data(), 1, out.size(), stdout);
  return 0;
}
