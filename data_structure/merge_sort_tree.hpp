#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// https://github.com/yuuki1n/cp-library/blob/main/data_structure/merge_sort_tree.hpp

/*
 * merge_sort_tree : 区間 × 値の範囲で数える / 足す。構築後は変更できない
 *
 *   merge_sort_tree(a)          列 a から作る
 *   size()                      要素数
 *   count_in(l, r, lo, hi)      [l, r) で値が [lo, hi) に入る個数
 *   sum_in(l, r, lo, hi)        同じ範囲の総和
 *   kth(l, r, k)                [l, r) で小さい方から k 番目（0 始まり）
 *
 *   count / sum は O(log^2 n)、kth は O(log^3 n)。構築は O(n log n)。
 *   オンラインで答えられるので、クエリが前の答えに依存する問題にも使える。
 *   オフラインでよければ、値でソートして BIT に載せる方が速い（O((n + q) log n)）。
 *
 *   マージソートの途中経過をそのまま持つ。段 d には深さ d のノードの区間が
 *   それぞれソートされて並ぶので、1 段がちょうど n 個になる。
 *   ノードごとに vector を持つと確保回数とヘッダで数十 MB 無駄になるため、
 *   段ごとの 1 本の配列にしてある。メモリは要素 2 本ぶんの O(n log n)。
 *
 *   T は比較と + ができること（総和を使わなくても累積和は作る）。
 *   オーバーフローに注意。値が 10^9 で n が 2*10^5 なら総和は 2*10^14 で、
 *   long long が要る。
 *
 * 使用例:
 *   // 区間 [l, r) のうち x 以下の総和（ABC339 G。値は 0 以上）
 *   merge_sort_tree<ll> t(A);
 *   print(t.sum_in(l, r, 0, x + 1));
 *
 *   // 区間の中央値
 *   print(t.kth(l, r, (r - l) / 2));
 */
template <class T> struct merge_sort_tree {
 private:
  int n = 0, lg = 0;
  std::vector<T> dat;  // lg 段 * n。段 d はその深さのノードごとにソート済み
  std::vector<T> pre;  // lg 段 * (n + 1)。段ごとに先頭からの通し累積和

  void build(int d, int l, int r, const std::vector<T>& a) {
    if (r - l == 1) {
      dat[(std::size_t)d * n + l] = a[l];
      return;
    }
    int mid = (l + r) / 2;
    build(d + 1, l, mid, a), build(d + 1, mid, r, a);
    auto c = dat.begin() + (std::size_t)(d + 1) * n, p = dat.begin() + (std::size_t)d * n;
    std::merge(c + l, c + mid, c + mid, c + r, p + l);
  }

  // [l, r) で x 未満の個数と総和。ノード [nl, nr) から段を下りながら集める
  std::pair<int, T> scan(int d, int nl, int nr, int l, int r, const T& x) const {
    if (r <= nl || nr <= l) return {0, T()};
    if (l <= nl && nr <= r) {
      auto b = dat.begin() + (std::size_t)d * n;
      int k = int(std::lower_bound(b + nl, b + nr, x) - (b + nl));
      std::size_t o = (std::size_t)d * (n + 1) + nl;
      return {k, pre[o + k] - pre[o]};
    }
    int mid = (nl + nr) / 2;
    auto [c1, s1] = scan(d + 1, nl, mid, l, r, x);
    auto [c2, s2] = scan(d + 1, mid, nr, l, r, x);
    return {c1 + c2, s1 + s2};
  }

  std::pair<int, T> scan(int l, int r, const T& x) const {
    assert(0 <= l && l <= r && r <= n);
    if (n == 0) return {0, T()};
    return scan(0, 0, n, l, r, x);
  }

 public:
  merge_sort_tree() = default;

  explicit merge_sort_tree(const std::vector<T>& a) : n((int)a.size()) {
    if (n == 0) return;
    lg = 1;
    while ((1 << (lg - 1)) < n) lg++;  // 深さは ceil(log2 n) まで要る
    dat.assign((std::size_t)lg * n, T());
    build(0, 0, n, a);
    pre.assign((std::size_t)lg * (n + 1), T());
    for (int d = 0; d < lg; d++) {
      std::size_t o = (std::size_t)d * (n + 1), q = (std::size_t)d * n;
      for (int i = 0; i < n; i++) pre[o + i + 1] = pre[o + i] + dat[q + i];
    }
  }

  int size() const { return n; }

  // 値が [lo, hi) に入るものだけ
  int count_in(int l, int r, const T& lo, const T& hi) const { return scan(l, r, hi).first - scan(l, r, lo).first; }
  T sum_in(int l, int r, const T& lo, const T& hi) const { return scan(l, r, hi).second - scan(l, r, lo).second; }

  // [l, r) で小さい方から k 番目（0 始まり）。段 0 は全体がソート済みなので、
  // x 未満が k 個以下になる最大の x をそこから二分探索する
  T kth(int l, int r, int k) const {
    assert(0 <= l && l <= r && r <= n);
    assert(0 <= k && k < r - l);
    int lo = 0, hi = n - 1;
    while (lo < hi) {
      int mid = (lo + hi + 1) / 2;
      if (scan(l, r, dat[mid]).first <= k) lo = mid;
      else hi = mid - 1;
    }
    return dat[lo];
  }
};
