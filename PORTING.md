# 移植状況

Java 版の資産を C++ に移し替えていく。このファイルはコミット・プッシュのたびに更新する。

移植元は 2 か所ある。

1. ライブラリディレクトリ `C:\pleiades\workspace\library\src\main\java\library`（58 ファイル）
2. Eclipse のテンプレート（スニペット）
   `C:\pleiades\workspace\.metadata\.plugins\org.eclipse.core.runtime\.settings\org.eclipse.jdt.ui.prefs`
   の `org.eclipse.jdt.ui.text.custom_templates` キー。全 212 件のうち `java` context が 90 件で、
   その大半は 1 のファイルと同じもの。**1 に無いものが 19 件**あり、それを母数に加えている
   （Eclipse 標準のテンプレートと、デバッグ用の `log` は数えない）

移植の進み具合と verify の進み具合は別物なので、それぞれ分けて数えている。
ジャッジを通したかどうかは [VERIFY.md](VERIFY.md) を参照。

- **移植済み** 26 / 77（うち verify 済み **8**）
- **移植不要** 31 / 77（ACL 16・標準ライブラリ 10・対象外 5）
- **残り** 20 / 77（高 2・中 11・低 7）

---

## 移植済み

| Java | C++ | verify | 備考 |
|---|---|---|---|
| `dataStructure/rangeData/PrefixSum` | `data_structure/cumsum.hpp` | 未 | |
| `dataStructure/rectangleData/Sum2D` | `data_structure/cumsum2d.hpp` | 未 | |
| `dataStructure/rangeData/RangeSet` | `data_structure/interval_set.hpp` | 未 | 名前を `IntervalSet` に変更 |
| `math/Prime` | `math/prime.hpp` | **一部済** | SPF 篩 + Pollard's rho。n 以下の素数列挙 `primes` と、重複込みの `prime_factors` を追加 |
| `graph/unionfind/UnionFind` | `graph/union_find/union_find.hpp` | **済** | `getGroup` にあたる `group(x)` を持つ。ACL の `dsu` には無い |
| `graph/unionfind/RollbackUnionFind` | 同上（`rollback_union_find` の別名） | **済** | 巻き戻しをテンプレート引数で切り替える |
| `graph/unionfind/MonoidUnionFind` | 同上（`union_find<S, op, e>`） | 未 | 値の有無もテンプレート引数。旧版と違い巻き戻せる |
| `graph/unionfind/RelationalUnionFind` | `graph/union_find/relational_union_find.hpp` | **済** | 巻き戻す版は `rollback_relational_union_find`（同ファイルの別名） |
| （新規） | `graph/union_find/keyed_union_find.hpp` | 未 | Java 版に対応なし。任意の Union-Find をキーで引けるようにする |
| スニペット `mo`（`Mo`） | `util/mo.hpp` | **済** | ジグザグ順。左右を区別する版も持つ |
| `graph/tree/HLD` | `graph/tree/hld.hpp` | **済** | LCA も兼ねる。`auxiliary`（仮想木）は未移植 |
| `graph/Edge` `graph/Graph` | `graph/graph.hpp` | 未 | 隣接リスト。2 ファイルを 1 つにまとめた |
| `graph/Dijkstra` | `graph/dijkstra.hpp` | 未 | `graph.hpp` と組で使う |
| `dataStructure/Trie` | `string/trie.hpp` | 未 | 文字列のトライ。接頭辞の本数を数える |
| `dataStructure/BinaryTrie` | `data_structure/binary_trie.hpp` | 未 | xor 最小 / k 番目。xor_all は O(1) |
| スニペット `invCnt` | `util/inversion_count.hpp` | 未 | 転倒数。マージソート版 |
| スニペット `rle` | `util/rle.hpp` | 未 | ランレングス圧縮。`rle_decode` も持つ |
| `dataStructure/.../AVLSegmentTree` | `data_structure/avl_segtree.hpp` | **済** | 挿入・削除・区間作用・区間反転・区間巡回シフト・葉のランレングス圧縮・Beats |
| `math/Combin` | `math/combin.hpp` | 未 | 階乗・逆階乗テーブル。2 倍ずつ伸びるので大きさを決めなくてよい |
| `string/RollingHash` | `string/rolling_hash.hpp` | 未 | 法 2^61-1。逆向き・回文・lcp・1 点更新つき |
| `other/DigitDp` | `util/digit_dp.hpp` | 未 | 桁 DP。tight と先頭ゼロはライブラリが持つ |
| `dataStructure/rangeData/SparseTable` | `data_structure/disjoint_sparse_table.hpp` | **済** | Java 版も中身は DST。左向きの累積の順が逆で非可換な op が壊れていたのを直した |
| スニペット `SegmentTree2D` | `data_structure/segtree2d.hpp` | 未 | 1 点更新・長方形の積。Java 版の `upd`（`map` で更新）は `set(i, j, op 済みの値)` で書く |
| スニペット `Matrix` | `math/matrix.hpp` | 未 | Java 版は mod 積と `pow` だけ。C++ 版は `det` / `rank` / `inv` / `solve` を足した上位互換 |
| `dataStructure/.../PersistentSegmentTree` | `data_structure/persistent_segtree.hpp` | **済** | 版は int の根。Java 版の時刻つき `TreeMap` は持たず、根の配列は使う側が持つ。版 0 は全部 e() で build 不要 |
| `dataStructure/SWAG` | `data_structure/swag.hpp` | **済** | 両端に出し入れできる版。`pollFirst` / `pollLast` は `pop_front` / `pop_back` で、取り出した値を返す |

Java に無い追加分（verify の状況は VERIFY.md）:

| C++ | 内容 |
|---|---|
| `math/maxplus_matrix.hpp` | (max, +) 半環の行列。k 辺での最長路など |
| `graph/tree/tree_mo.hpp` | 木のパスに対する Mo。オイラーツアーで 1 本の列に落とす。`hld` と `mo` を使う |
| `data_structure/merge_sort_tree.hpp` | 区間 × 値の範囲で数える / 足す。オンラインで答えられる。verify 済み |
| `graph/bfs.hpp` | 重み 0 / 1 の最短路（0-1 BFS）。`dijkstra` と同じ形で使える。verify 済み |
| `geometry/convex_hull.hpp` | 凸包（Andrew 法）と多角形の面積の 2 倍。verify 済み |
| `math/crt.hpp` | 1 次合同式と中国剰余定理。`__int128` で法の積が 10^18 を超えても使える |

---

## 移植不要

### ACL にあるもの

| Java | ACL |
|---|---|
| `dataStructure/rangeData/BIT` | `atcoder::fenwick_tree` |
| `dataStructure/rangeData/DualBIT` | `atcoder::fenwick_tree` + 差分配列 |
| `.../segmentTree/SegmentTree` `Seg` `SegmentTreeLong` `SegLong` | `atcoder::segtree` |
| `.../segmentTree/LazySegmentTree` `LazySegmentTreeLong` | `atcoder::lazy_segtree` |
| `.../segmentTree/DualSegmentTree` `DualSegmentTreeLong` | `atcoder::lazy_segtree`（取得を 1 点に） |
| `graph/MaxFlow` | `atcoder::mf_graph` |
| `graph/MinCostFlow` | `atcoder::mcf_graph` |
| `graph/SCC` | `atcoder::scc_graph` |
| `math/FloorSum` | `atcoder::floor_sum` |
| `math/NTT` | `atcoder::convolution` |
| `string/SuffixArray` | `atcoder::suffix_array` / `lcp_array` |

### 標準ライブラリ・テンプレートで足りるもの

| Java | 代替 |
|---|---|
| `dataStructure/collection/BitSet` | `std::bitset` |
| `dataStructure/collection/MyList` | `std::vector` / `std::deque` |
| `util/Util` | テンプレートの `SUM` / `MAX` / `MIN` / `std::swap` など |
| `math/Permutation`（`increment` / `decrement`） | `std::next_permutation` / `prev_permutation` |
| スニペット `Deque`（`MyDeque`。リングバッファ） | `std::deque` |
| スニペット `lcm` | `std::lcm` |
| スニペット `zaatu`（座標圧縮） | テンプレートの `compress` |
| スニペット `reverse` | `std::reverse` / `views::reverse` |
| スニペット `addId`（各行に添字を付ける） | `rep` で 1 行。ライブラリにするほどではない |
| スニペット `for`（部分集合列挙） | テンプレートの `fore_subset` マクロ |

### 対象外

| Java | 理由 |
|---|---|
| `graph/unionfind/PersistentUnionFind` | 移植しない方針 |
| `graph/unionfind/DynamicUnionFind` | 一度移植したが削除。`keyed_union_find<K, union_find<>>` が同じもの |
| `dataStructure/rangeData/base/BaseV` | Java の抽象クラス基盤。C++ ではテンプレート引数で済む |
| `dataStructure/.../AVLSegmentTreeLong` | `AVLSegmentTree` の long 特殊化。C++ ではテンプレートで型を切り替えられる |
| `dataStructure/rectangleData/SparseTable2D` | 出番が少なく `segtree2d` で足りる。O(1) 版は 2 次元 DST として一度作った（f3a3254 の `data_structure/disjoint_sparse_table2d.hpp`）。要るときは履歴から戻す |

---

## 残り

優先度は、競プロでの出番の多さで付けた目安。
「元」がスニペットのものは、ライブラリディレクトリには無く Eclipse のテンプレートにしかない。

### 高

| 元 | 想定ファイル名 | 内容 |
|---|---|---|
| `other/Grid` | `util/grid.hpp` | 2 次元グリッドの添字変換と 4/8 近傍 |
| スニペット `zAlgo` | `string/z_algorithm.hpp` | Z-algorithm。ACL に無い |

### 中

| 元 | 想定ファイル名 | 内容 |
|---|---|---|
| `graph/tree/ReRootingDp` | `graph/tree/rerooting.hpp` | 全方位木 DP |
| `graph/LowLink` | `graph/lowlink.hpp` | 橋・関節点 |
| `dataStructure/FastSet` | `data_structure/fast_set.hpp` | 64 分木の整数集合。`floor` / `ceiling` が速い |
| `dataStructure/.../DynamicSegmentTree` | `data_structure/dynamic_segtree.hpp` | 座標が大きいときのセグ木 |
| `dataStructure/cuboidData/Sum3D` | `data_structure/cumsum3d.hpp` | 3 次元累積和 |
| スニペット `BIT2D` | `data_structure/bit2d.hpp` | 2 次元 BIT。点加算・矩形和 |
| スニペット `FFT` | `math/fft.hpp` | 浮動小数の FFT。ACL の `convolution` は NTT なので任意 mod / 実数はこちら |
| スニペット `lcs` | `string/lcs.hpp` | 最長共通部分列 |
| スニペット `cross` | `geometry/geometry.hpp` | 線分交差判定 |
| スニペット `angleSort` | `geometry/geometry.hpp` | 偏角ソート |
| スニペット `kika`（`gaisin`） | `geometry/geometry.hpp` | 三角形の外心 |

### 低

| 元 | 想定ファイル名 | 内容 |
|---|---|---|
| `dataStructure/AVLTree` | `data_structure/avl_tree.hpp` | 順序統計木。`std::set` + BIT で代用できることが多い |
| `dataStructure/PersistentArray` | `data_structure/persistent_array.hpp` | |
| `dataStructure/PriorityDeque` | `data_structure/priority_deque.hpp` | 両端優先度付きキュー |
| `dataStructure/collection/DeletablePQue` | `data_structure/deletable_pque.hpp` | 削除できる優先度付きキュー。ヒープ 2 本 |
| `dataStructure/rangeData/RangeTree` | `data_structure/range_tree.hpp` | |
| `math/RelaxedNTT` | `math/relaxed_convolution.hpp` | オンライン畳み込み |
| スニペット `trans` | `util/transpose.hpp` | 行列の転置。4 つの型ごとにオーバーロードされている |

---
