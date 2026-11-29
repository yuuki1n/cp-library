// set_search の verify 用。Library Checker に提出するコード。
// https://judge.yosupo.jp/problem/predecessor_problem
//   g++ -std=gnu++20 -O2 -I../../.. FILE.cpp
#include <cstdio>
#include <set>
#include <vector>

#include "../../../util/set_search.hpp"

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
int read_int() {
  int c = getc_();
  while (c < '0') c = getc_();
  int x = 0;
  while (c >= '0') x = x * 10 + (c - '0'), c = getc_();
  return x;
}
std::vector<char> out;
void write_int(int x) {
  if (x < 0) out.push_back('-'), x = -x;
  char tmp[12];
  int k = 0;
  do tmp[k++] = char('0' + x % 10), x /= 10;
  while (x);
  while (k) out.push_back(tmp[--k]);
  out.push_back('\n');
}
}  // namespace

int main() {
  int n = read_int(), q = read_int();
  std::set<int> s;
  int c = getc_();
  while (c != '0' && c != '1') c = getc_();
  for (int i = 0; i < n; i++, c = getc_())
    if (c == '1') s.insert(s.end(), i);  // 昇順に入れるので末尾ヒントで O(1)
  out.reserve(1 << 23);

  while (q--) {
    int t = read_int(), k = read_int();
    if (t == 0) s.insert(k);
    else if (t == 1) s.erase(k);
    else if (t == 2) out.push_back(char('0' + s.count(k))), out.push_back('\n');
    else if (t == 3) write_int(ceiling(s, k, -1));
    else write_int(floor(s, k, -1));
  }
  fwrite(out.data(), 1, out.size(), stdout);
  return 0;
}
