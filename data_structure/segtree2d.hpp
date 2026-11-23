#include <cassert>
#include <cstddef>
#include <vector>

// https://github.com/yuuki1n/cp-library/blob/main/data_structure/segtree2d.hpp

/*
 * segtree2d<S, op, e> : 2 次元セグ木。1 点更新と長方形の積
 *
 *   segtree2d(h, w)             全部 e() で作る        O(HW)
 *   segtree2d(g)                H x W の g から作る    O(HW)
 *   set(i, j, x)                g[i][j] = x            O(log H log W)
 *   get(i, j)                   g[i][j]                O(1)
 *   prod(i0, j0, i1, j1)        [i0, i1) x [j0, j1) の積   O(log H log W)。空なら e()
 *   all_prod()                  全体の積               O(1)
 *   h() / w()                   大きさ
 *
 *   op は結合法則と交換法則を満たし、e はその単位元であること（和・積・min・max・
 *   gcd・xor など）。長方形を行のまとまりごとに切って合わせるので、並び順は決まらない。
 *   加算は seg.set(i, j, seg.get(i, j) + x) と書く。
 *
 *   行方向のセグ木の各節点が、列方向のセグ木を 1 本ずつ持つ。どちらもボトムアップで
 *   大きさを 2 の冪に切り上げないので、メモリは S が 2H x 2W = 4HW 個。
 *   H x W = 10^6 なら long long で 32MB、10^7 なら 320MB。
 *
 * 使用例:
 *   ll op(ll a, ll b) { return max(a, b); }
 *   ll e() { return -LINF; }
 *   segtree2d<ll, op, e> seg(G);
 *   seg.set(i, j, x);
 *   seg.prod(i0, j0, i1, j1);
 */
template <class S, S (*op)(S, S), S (*e)()> struct segtree2d {
 private:
  int H = 0, W = 0;
  std::vector<S> dat;  // 節点 (i, j) は dat[i * 2W + j]。葉は i in [H, 2H), j in [W, 2W)

  S& at(int i, int j) { return dat[(std::size_t)i * 2 * W + j]; }
  const S& at(int i, int j) const { return dat[(std::size_t)i * 2 * W + j]; }

  // 行方向の節点 i が持つ列方向のセグ木で、葉の番号 [j0, j1) の積
  S prod_row(int i, int j0, int j1) const {
    S l = e(), r = e();
    for (; j0 < j1; j0 >>= 1, j1 >>= 1) {
      if (j0 & 1) l = op(l, at(i, j0++));
      if (j1 & 1) r = op(at(i, --j1), r);
    }
    return op(l, r);
  }

 public:
  segtree2d() = default;
  // 全部 e() なら内部の節点も op(e, e) = e なので、埋めるだけでよい
  segtree2d(int h, int w) : H(h), W(h ? w : 0), dat((std::size_t)4 * H * W, e()) {}
  explicit segtree2d(const std::vector<std::vector<S>>& g) : H((int)g.size()), W(H ? (int)g[0].size() : 0) {
    dat.assign((std::size_t)4 * H * W, e());
    for (int i = 0; i < H; i++)
      for (int j = 0; j < W; j++) at(i + H, j + W) = g[i][j];
    // 葉の列について縦に、続いてすべての行について横にまとめる
    for (int i = H - 1; i > 0; i--)
      for (int j = W; j < 2 * W; j++) at(i, j) = op(at(2 * i, j), at(2 * i + 1, j));
    for (int i = 1; i < 2 * H; i++)
      for (int j = W - 1; j > 0; j--) at(i, j) = op(at(i, 2 * j), at(i, 2 * j + 1));
  }

  int h() const { return H; }
  int w() const { return W; }

  void set(int i, int j, const S& x) {
    assert(0 <= i && i < H && 0 <= j && j < W);
    i += H, j += W;
    at(i, j) = x;
    for (int a = i >> 1; a > 0; a >>= 1) at(a, j) = op(at(2 * a, j), at(2 * a + 1, j));
    for (int a = i; a > 0; a >>= 1)
      for (int b = j >> 1; b > 0; b >>= 1) at(a, b) = op(at(a, 2 * b), at(a, 2 * b + 1));
  }
  S get(int i, int j) const {
    assert(0 <= i && i < H && 0 <= j && j < W);
    return at(i + H, j + W);
  }
  // [i0, i1) x [j0, j1) の積。空なら e()
  S prod(int i0, int j0, int i1, int j1) const {
    assert(0 <= i0 && i0 <= i1 && i1 <= H && 0 <= j0 && j0 <= j1 && j1 <= W);
    S l = e(), r = e();
    j0 += W, j1 += W;
    for (i0 += H, i1 += H; i0 < i1; i0 >>= 1, i1 >>= 1) {
      if (i0 & 1) l = op(l, prod_row(i0++, j0, j1));
      if (i1 & 1) r = op(prod_row(--i1, j0, j1), r);
    }
    return op(l, r);
  }
  // 全体の積。根 (1, 1) が全要素をまとめている（H, W が 2 の冪でなくても）
  S all_prod() const { return H && W ? at(1, 1) : e(); }
};
