#include <cassert>
#include <vector>

// https://github.com/yuuki1n/cp-library/blob/main/data_structure/swag.hpp

/*
 * swag<S, op, e> : 両端に出し入れできる列の総積（Sliding Window Aggregation）
 *
 *   push_front(x) / push_back(x)   端に足す       O(1)
 *   pop_front() / pop_back()       端を取り出して返す   ならし O(1)。空でないこと
 *   prod()                         op(先頭, ..., 末尾)。空なら e()   O(1)
 *   size()                         要素数
 *
 *   op は結合法則さえ満たせばよい。逆元は要らないので、min / max / gcd や
 *   一次関数の合成（非可換）も乗る。並びは先頭から末尾の順に掛ける。
 *
 *   前半と後半を 2 本のスタックで持ち、それぞれ「底からその位置まで」の積を
 *   積んでおく。取り出す側が空になったら、残っている側を半分に分けて積み直す。
 *   半分ずつにするので、両端から交互に取り出してもならし O(1) に収まる。
 *
 * 使用例:
 *   ll op(ll a, ll b) { return min(a, b); }
 *   ll e() { return LINF; }
 *   swag<ll, op, e> sw;
 *   rep(i, N) {
 *     sw.push_back(A[i]);
 *     if (sw.size() > K) sw.pop_front();
 *     if (sw.size() == K) print(sw.prod());   // 長さ K の窓の最小値
 *   }
 */
template <class S, S (*op)(S, S), S (*e)()> struct swag {
 private:
  // fv は前半の値で、末尾が列の先頭。fs[i] = op(fv[i], ..., fv[0])（列の並び順に掛けた積）
  // bv は後半の値で、末尾が列の末尾。  bs[i] = op(bv[0], ..., bv[i])
  std::vector<S> fv, fs, bv, bs;

  void push_f(const S& x) {
    fs.push_back(fs.empty() ? x : op(x, fs.back()));
    fv.push_back(x);
  }
  void push_b(const S& x) {
    bs.push_back(bs.empty() ? x : op(bs.back(), x));
    bv.push_back(x);
  }
  // 列を先頭から並べ直し、先頭の k 個を前半、残りを後半に積み直す
  void rebuild(int k) {
    std::vector<S> a(fv.rbegin(), fv.rend());
    a.insert(a.end(), bv.begin(), bv.end());
    fv.clear(), fs.clear(), bv.clear(), bs.clear();
    for (int i = k - 1; i >= 0; i--) push_f(a[i]);
    for (int i = k; i < (int)a.size(); i++) push_b(a[i]);
  }

 public:
  int size() const { return (int)(fv.size() + bv.size()); }

  void push_front(const S& x) { push_f(x); }
  void push_back(const S& x) { push_b(x); }

  S pop_front() {
    assert(size() > 0);
    if (fv.empty()) rebuild((size() + 1) / 2);
    S x = fv.back();
    fv.pop_back(), fs.pop_back();
    return x;
  }
  S pop_back() {
    assert(size() > 0);
    if (bv.empty()) rebuild(size() / 2);
    S x = bv.back();
    bv.pop_back(), bs.pop_back();
    return x;
  }

  S prod() const { return op(fs.empty() ? e() : fs.back(), bs.empty() ? e() : bs.back()); }
};
