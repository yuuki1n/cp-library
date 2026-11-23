// merge_sort_tree の verify 用。
// https://atcoder.jp/contests/abc339/tasks/abc339_g
//   g++ -std=gnu++20 -O2 -I../../.. FILE.cpp
//
// 区間 [L, R] のうち X 以下の要素の総和。クエリは前の答えと xor して復号するので
// 強制オンライン。オフライン + BIT が使えないため merge_sort_tree をそのまま当てる。
// 復号後の L, R, X は答え（最大 2*10^14）と xor されているので 64bit で読む。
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
unsigned long long read_ull() {
  int c = getc_();
  while (c < '0') c = getc_();
  unsigned long long x = 0;
  while (c >= '0') x = x * 10 + (unsigned long long)(c - '0'), c = getc_();
  return x;
}
std::vector<char> out;
void put(long long x) {
  char tmp[20];
  int k = 0;
  do tmp[k++] = char('0' + x % 10), x /= 10;
  while (x);
  while (k) out.push_back(tmp[--k]);
  out.push_back('\n');
}
}  // namespace

int main() {
  int n = (int)read_ull();
  std::vector<long long> a(n);
  for (int i = 0; i < n; i++) a[i] = (long long)read_ull();

  merge_sort_tree<long long> t(a);

  int q = (int)read_ull();
  out.reserve(1 << 22);
  unsigned long long b = 0;  // 直前の答え
  for (int i = 0; i < q; i++) {
    unsigned long long al = read_ull(), be = read_ull(), ga = read_ull();
    long long l = (long long)(al ^ b), r = (long long)(be ^ b), x = (long long)(ga ^ b);
    b = (unsigned long long)t.sum_in((int)l - 1, (int)r, 0, x + 1);  // L, R は 1 始まりの閉区間。A_i >= 0
    put((long long)b);
  }
  fwrite(out.data(), 1, out.size(), stdout);
  return 0;
}
