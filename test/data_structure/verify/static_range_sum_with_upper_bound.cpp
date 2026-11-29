// merge_sort_tree の verify 用（count_in / sum_in）。Library Checker に提出するコード。
// https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound
//   g++ -std=gnu++20 -O2 -I../../.. FILE.cpp
#include <cstdio>
#include <vector>

#include "../../../data_structure/merge_sort_tree.hpp"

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
long long read_ll() {
  int c = getc_();
  while (c < '0') c = getc_();
  long long x = 0;
  while (c >= '0') x = x * 10 + (c - '0'), c = getc_();
  return x;
}
std::vector<char> out;
void write_ll(long long x, char end) {
  char tmp[20];
  int k = 0;
  do tmp[k++] = char('0' + x % 10), x /= 10;
  while (x);
  while (k) out.push_back(tmp[--k]);
  out.push_back(end);
}
}  // namespace

int main() {
  int n = (int)read_ll(), q = (int)read_ll();
  std::vector<long long> a(n);
  for (auto& x : a) x = read_ll();
  merge_sort_tree<long long> t(a);
  out.reserve(1 << 24);

  while (q--) {
    int l = (int)read_ll(), r = (int)read_ll();
    long long x = read_ll();
    write_ll(t.count_in(l, r, 0, x + 1), ' ');
    write_ll(t.sum_in(l, r, 0, x + 1), '\n');
  }
  fwrite(out.data(), 1, out.size(), stdout);
  return 0;
}
