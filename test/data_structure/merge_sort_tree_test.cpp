// data_structure/merge_sort_tree.hpp の検証。素朴な走査と突き合わせる。
//   g++ -std=gnu++20 -O2 -Wall -Wextra -I.. merge_sort_tree_test.cpp -o merge_sort_tree_test
#include "../../data_structure/merge_sort_tree.hpp"

#include <algorithm>
#include <chrono>
#include <climits>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

using ll = long long;
const ll MN = LLONG_MIN;  // 下限なし
using namespace std;

int ng = 0;        // 今のブロックの NG 件数（report のたびに 0 に戻す）
int ng_total = 0;  // 全体の NG 件数
void check(bool ok, const string& msg) {
  if (!ok && ng < 5) printf("  NG: %s\n", msg.c_str());
  if (!ok) ng++, ng_total++;
}
void report(const string& name) {
  printf("%-38s : %s\n", name.c_str(), ng ? "NG" : "OK");
  ng = 0;
}

int main() {
  mt19937 rng(20261003);

  {  // 個数と総和を素朴な走査と突き合わせる
    for (int t = 0; t < 400; t++) {
      int n = 1 + (int)(rng() % 40), lim = 1 + (int)(rng() % 20);
      vector<ll> a(n);
      for (auto& v : a) v = (ll)(rng() % (unsigned)lim) - lim / 2;
      merge_sort_tree<ll> mt(a);
      check(mt.size() == n, "size");

      for (int q = 0; q < 30; q++) {
        int l = (int)(rng() % (unsigned)(n + 1)), r = (int)(rng() % (unsigned)(n + 1));
        if (l > r) swap(l, r);
        ll x = (ll)(rng() % (unsigned)(lim + 4)) - lim / 2 - 2;

        int clt = 0, cle = 0;
        ll slt = 0, sle = 0;
        for (int i = l; i < r; i++) {
          if (a[i] < x) clt++, slt += a[i];
          if (a[i] <= x) cle++, sle += a[i];
        }
        string w = " n=" + to_string(n) + " [" + to_string(l) + "," + to_string(r) + ") x=" + to_string(x);
        check(mt.count_in(l, r, MN, x) == clt, "count_in(-inf, x)" + w);
        check(mt.count_in(l, r, MN, x + 1) == cle, "count_in(-inf, x+1)" + w);
        check(mt.sum_in(l, r, MN, x) == slt, "sum_in(-inf, x)" + w);
        check(mt.sum_in(l, r, MN, x + 1) == sle, "sum_in(-inf, x+1)" + w);
      }
    }
    report("count / sum が素朴な走査と一致");
  }

  {  // 値の範囲 [lo, hi) で絞る版
    for (int t = 0; t < 300; t++) {
      int n = 1 + (int)(rng() % 40), lim = 1 + (int)(rng() % 20);
      vector<ll> a(n);
      for (auto& v : a) v = (ll)(rng() % (unsigned)lim);
      merge_sort_tree<ll> mt(a);

      for (int q = 0; q < 20; q++) {
        int l = (int)(rng() % (unsigned)(n + 1)), r = (int)(rng() % (unsigned)(n + 1));
        if (l > r) swap(l, r);
        ll lo = (ll)(rng() % (unsigned)(lim + 2)), hi = (ll)(rng() % (unsigned)(lim + 2));
        if (lo > hi) swap(lo, hi);

        int c = 0;
        ll s = 0;
        for (int i = l; i < r; i++)
          if (lo <= a[i] && a[i] < hi) c++, s += a[i];
        check(mt.count_in(l, r, lo, hi) == c, "count_in n=" + to_string(n));
        check(mt.sum_in(l, r, lo, hi) == s, "sum_in n=" + to_string(n));
      }
    }
    report("count_in / sum_in");
  }

  {  // k 番目
    for (int t = 0; t < 300; t++) {
      int n = 1 + (int)(rng() % 40), lim = 1 + (int)(rng() % 10);
      vector<ll> a(n);
      for (auto& v : a) v = (ll)(rng() % (unsigned)lim);
      merge_sort_tree<ll> mt(a);

      for (int q = 0; q < 20; q++) {
        int l = (int)(rng() % (unsigned)n), r = l + 1 + (int)(rng() % (unsigned)(n - l));
        vector<ll> b(a.begin() + l, a.begin() + r);
        sort(b.begin(), b.end());
        int k = (int)(rng() % (unsigned)(r - l));
        check(mt.kth(l, r, k) == b[k],
              "kth n=" + to_string(n) + " [" + to_string(l) + "," + to_string(r) + ") k=" + to_string(k));
      }
      // 全部の k を端から端まで
      vector<ll> b = a;
      sort(b.begin(), b.end());
      for (int k = 0; k < n; k++) check(mt.kth(0, n, k) == b[k], "kth 全体 k=" + to_string(k));
    }
    report("kth");
  }

  {  // 端のケース
    merge_sort_tree<ll> empty_(vector<ll>{});
    check(empty_.size() == 0, "空の size");
    check(empty_.count_in(0, 0, MN, 6) == 0, "空の count_in");
    check(empty_.sum_in(0, 0, MN, 6) == 0, "空の sum_in");

    merge_sort_tree<ll> def_;
    check(def_.size() == 0, "既定構築の size");

    merge_sort_tree<ll> one(vector<ll>{7});
    check(one.count_in(0, 1, MN, 8) == 1 && one.count_in(0, 1, MN, 7) == 0, "1 要素");
    check(one.sum_in(0, 1, MN, 8) == 7 && one.sum_in(0, 1, MN, 7) == 0, "1 要素の和");
    check(one.kth(0, 1, 0) == 7, "1 要素の kth");
    check(one.count_in(0, 0, MN, 8) == 0 && one.sum_in(0, 0, MN, 8) == 0, "空区間");

    merge_sort_tree<ll> same(vector<ll>(10, 3));
    check(same.count_in(2, 8, MN, 4) == 6 && same.count_in(2, 8, MN, 3) == 0, "全部同じ値");
    check(same.sum_in(2, 8, MN, 4) == 18, "全部同じ値の和");
    check(same.kth(2, 8, 5) == 3, "全部同じ値の kth");

    // 2 冪でない長さでも段数が足りているか
    for (int n = 1; n <= 40; n++) {
      vector<ll> a(n);
      for (int i = 0; i < n; i++) a[i] = n - i;
      merge_sort_tree<ll> mt(a);
      check(mt.count_in(0, n, MN, n + 1) == n, "2 冪でない n=" + to_string(n));
      check(mt.sum_in(0, n, MN, n + 1) == (ll)n * (n + 1) / 2, "2 冪でない和 n=" + to_string(n));
      check(mt.kth(0, n, 0) == 1, "2 冪でない kth n=" + to_string(n));
      check(mt.kth(0, n, n - 1) == n, "2 冪でない kth 末尾 n=" + to_string(n));
    }
    report("端のケース");
  }

  {  // 負の値と大きい値
    int n = 200;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) a[i] = (ll)(rng() % 2000000000u) - 1000000000;
    merge_sort_tree<ll> mt(a);
    for (int q = 0; q < 300; q++) {
      int l = (int)(rng() % (unsigned)(n + 1)), r = (int)(rng() % (unsigned)(n + 1));
      if (l > r) swap(l, r);
      ll x = (ll)(rng() % 2000000000u) - 1000000000;
      int c = 0;
      ll s = 0;
      for (int i = l; i < r; i++)
        if (a[i] <= x) c++, s += a[i];
      check(mt.count_in(l, r, MN, x + 1) == c, "負の値 count");
      check(mt.sum_in(l, r, MN, x + 1) == s, "負の値 sum");
    }
    report("負の値と大きい値");
  }

#ifdef _GLIBCXX_DEBUG
  puts("速度計測                               : _GLIBCXX_DEBUG のため省略");
#else
  {  // 速度。N = Q = 2e5
    int n = 200000, q = 200000;
    vector<ll> a(n);
    for (auto& v : a) v = (ll)(rng() % 1000000000u);

    auto st = chrono::steady_clock::now();
    merge_sort_tree<ll> mt(a);
    auto bt = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - st).count();

    st = chrono::steady_clock::now();
    ll s = 0;
    for (int i = 0; i < q; i++) {
      int l = (int)(rng() % (unsigned)n), r = l + 1 + (int)(rng() % (unsigned)(n - l));
      s += mt.sum_in(l, r, MN, (ll)(rng() % 1000000000u));
    }
    auto qt = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - st).count();

    st = chrono::steady_clock::now();
    ll s2 = 0;
    for (int i = 0; i < q; i++) {
      int l = (int)(rng() % (unsigned)n), r = l + 1 + (int)(rng() % (unsigned)(n - l));
      s2 += mt.kth(l, r, (int)(rng() % (unsigned)(r - l)));
    }
    auto kt = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - st).count();

    printf("%-38s : 構築 %lld ms / sum_in %lld ms / kth %lld ms (s=%lld %lld)\n", "N=Q=2e5", (ll)bt, (ll)qt, (ll)kt,
           s, s2);
    check(bt < 1000, "構築 1 秒以内");
    check(qt < 1500, "sum_in 2e5 回が 1.5 秒以内");
    check(kt < 3000, "kth 2e5 回が 3 秒以内");
    report("速度");
  }
#endif

  printf("\n合計 NG: %d\n", ng_total);
  return ng_total ? 1 : 0;
}
