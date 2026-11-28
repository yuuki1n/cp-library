#include <cassert>
#include <vector>

// https://github.com/yuuki1n/cp-library/blob/main/data_structure/persistent_segtree.hpp

/*
 * persistent_segtree<S, op, e> : 永続セグ木。更新のたびに新しい版の根を返し、古い版も残る
 *
 *   persistent_segtree(n)       長さ n。版 0 は全部 e()（節点を作らないので O(1)）
 *   build(v)                    v から版を作って根を返す   O(n)
 *   set(t, p, x)                版 t の p 番目を x にした版を返す。t は変わらない   O(log n)
 *   get(t, p)                   版 t の p 番目   O(log n)
 *   prod(t, l, r)               版 t の [l, r) の積   O(log n)
 *   all_prod(t)                 版 t の全体の積   O(1)
 *   size()                      長さ
 *
 *   版は int の根の番号で、ただの値としてコピーできる。版 t を丸ごと複製するのは
 *   u = t の代入だけで O(1)（ABC453 G）。
 *   op は結合法則を満たし、e はその単位元であること（交換法則は要らない）。
 *
 *   節点は 3 本の配列に積む。set 1 回で ceil(log2 n) + 1 個増え、消えることはない。
 *   n = 2*10^5、set 2*10^5 回なら約 380 万個。S が long long なら 1 個 16 バイトで 60MB。
 *   節点 0 は「全部 e()」の木で、子も自分自身を指す。版 0 を起点にすれば
 *   n が 10^9 でも build なしで使える（動的セグ木の代わりになる）。
 *
 * 使用例:
 *   ll op(ll a, ll b) { return a + b; }
 *   ll e() { return 0; }
 *   persistent_segtree<ll, op, e> seg(M);
 *   vector<int> root(N, 0);                  // 全部の列が版 0
 *   root[x] = root[y];                       // 列 y を列 x に複製
 *   root[x] = seg.set(root[x], p, z);        // 列 x だけ書き換える
 *   seg.prod(root[x], l, r);
 */
template <class S, S (*op)(S, S), S (*e)()> struct persistent_segtree {
 private:
  int n = 0;
  std::vector<S> d{e()};
  std::vector<int> lc{0}, rc{0};

  int make(const S& x, int a, int b) {
    d.push_back(x), lc.push_back(a), rc.push_back(b);
    return (int)d.size() - 1;
  }
  int build(int l, int r, const std::vector<S>& v) {
    if (r - l == 1) return make(v[l], 0, 0);
    int m = l + (r - l) / 2, a = build(l, m, v), b = build(m, r, v);
    return make(op(d[a], d[b]), a, b);
  }
  // 根から p までの道だけ作り直す。外れた側の子は元の版と共有する
  int set(int t, int l, int r, int p, const S& x) {
    if (r - l == 1) return make(x, 0, 0);
    int m = l + (r - l) / 2, a = lc[t], b = rc[t];
    if (p < m) a = set(a, l, m, p, x);
    else b = set(b, m, r, p, x);
    return make(op(d[a], d[b]), a, b);
  }
  S prod(int t, int l, int r, int ql, int qr) const {
    if (t == 0 || qr <= l || r <= ql) return e();
    if (ql <= l && r <= qr) return d[t];
    int m = l + (r - l) / 2;
    return op(prod(lc[t], l, m, ql, qr), prod(rc[t], m, r, ql, qr));
  }

 public:
  persistent_segtree() = default;
  explicit persistent_segtree(int n_) : n(n_) { assert(0 <= n); }

  int size() const { return n; }

  int build(const std::vector<S>& v) {
    assert((int)v.size() == n);
    return n ? build(0, n, v) : 0;
  }
  int set(int t, int p, const S& x) {
    assert(0 <= p && p < n);
    return set(t, 0, n, p, x);
  }
  S get(int t, int p) const {
    assert(0 <= p && p < n);
    for (int l = 0, r = n; r - l > 1;) {
      int m = l + (r - l) / 2;
      if (p < m) t = lc[t], r = m;
      else t = rc[t], l = m;
    }
    return d[t];
  }
  S prod(int t, int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    return prod(t, 0, n, l, r);
  }
  S all_prod(int t) const { return d[t]; }
};
