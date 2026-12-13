# verify 状況

`test/verify/` のコードをジャッジに通した記録。移植そのものの進み具合は
[PORTING.md](PORTING.md) を参照。

**12 / 30 が verify 済み。** `test/` のテストは総当たりとの突き合わせなので、
実装の正しさはある程度見ているが、公開ジャッジを通したものはまだ少ない。
Library Checker の問題は、手元で全ケース AC（`tools/verify_local.py`）なら提出せずに「済」とする。

| ライブラリ | 状態 | verify 先 |
|---|---|---|
| `cumsum` | 未 | [static_range_sum](https://judge.yosupo.jp/problem/static_range_sum) |
| `cumsum2d` | 未 | 未定。Library Checker に密な 2 次元累積和そのものの問題は無い |
| `interval_set` | 未 | 未定 |
| `prime` | **一部済** | [enumerate_primes](https://judge.yosupo.jp/problem/enumerate_primes)（`primes`）。[factorize](https://judge.yosupo.jp/problem/factorize) は未 |
| `inversion_count` | 未 | 未定。[static_range_inversions_query](https://judge.yosupo.jp/problem/static_range_inversions_query) は Mo's algorithm 前提で、配列全体の転倒数だけでは通らない |
| `rle` | 未 | 未定。Library Checker に該当する問題は無い |
| `set_search` | **済** | [predecessor_problem](https://judge.yosupo.jp/problem/predecessor_problem)（`ceiling` / `floor`）。手元の全 22 ケースが AC（最大 2.1 秒 / 制限 10 秒）。map 用の `*_key` は `test/` の総当たりのみ |
| `mo` | **済** | [static_range_count_distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) / [static_range_inversions_query](https://judge.yosupo.jp/problem/static_range_inversions_query)（左右を区別する版） |
| `avl_segtree` | **済** | [dynamic_sequence_range_affine_range_sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) / [range_chmin_chmax_add_range_sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum)（Beats） / [range_affine_range_sum_large_array](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array)（N ≤ 10^9） / [point_set_range_composite](https://judge.yosupo.jp/problem/point_set_range_composite)（非可換な op） / [range_reverse_range_sum](https://judge.yosupo.jp/problem/range_reverse_range_sum)（区間反転） / [range_affine_point_get](https://judge.yosupo.jp/problem/range_affine_point_get)（get） / [deque](https://judge.yosupo.jp/problem/deque)（両端の挿入削除） |
| `union_find` | **済** | [unionfind](https://judge.yosupo.jp/problem/unionfind) / `Undoable = true`（`rollback_union_find`）は [dynamic_graph_vertex_add_component_sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum)（Offline Dynamic Connectivity）。値つき（`union_find<S, op, e>`）は `test/` の総当たりのみ |
| `relational_union_find` | **済** | [unionfind_with_potential](https://judge.yosupo.jp/problem/unionfind_with_potential) / [非可換版](https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group)。`Undoable = true`（`rollback_relational_union_find`）は `test/` の総当たりのみ |
| `keyed_union_find` | 未 | 未定。`test/union_find_test.cpp` で 4 通り（巻き戻しの有無 × ポテンシャルの有無）すべてにかぶせて総当たりと突き合わせている |
| `trie` | 未 | 未定。[aho_corasick](https://judge.yosupo.jp/problem/aho_corasick) は別物（AC 自動機） |
| `binary_trie` | 未 | [set_xor_min](https://judge.yosupo.jp/problem/set_xor_min) |
| `matrix` | 未 | [matrix_product](https://judge.yosupo.jp/problem/matrix_product) / [pow_of_matrix](https://judge.yosupo.jp/problem/pow_of_matrix) / [matrix_det](https://judge.yosupo.jp/problem/matrix_det) / [matrix_rank](https://judge.yosupo.jp/problem/matrix_rank) / [inverse_matrix](https://judge.yosupo.jp/problem/inverse_matrix) / [system_of_linear_equations](https://judge.yosupo.jp/problem/system_of_linear_equations) |
| `maxplus_matrix` | 未 | 未定 |
| `crt` | 未 | 未定。Library Checker に該当する問題は無い。`test/` の総当たりと、AtCoder の [awc0105_e](https://atcoder.jp/contests/awc0105/tasks/awc0105_e) の入力例で確認 |
| `graph` | 未 | `dijkstra` と一緒に検証される |
| `hld` | **済** | [vertex_set_path_composite](https://judge.yosupo.jp/problem/vertex_set_path_composite)（非可換な合成）。[lca](https://judge.yosupo.jp/problem/lca) / [vertex_add_path_sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) / [vertex_add_subtree_sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) / [jump_on_tree](https://judge.yosupo.jp/problem/jump_on_tree) は未 |
| `tree_mo` | 未（提出待ち） | [ABC477 G - Frequency Query on Tree](https://atcoder.jp/contests/abc477/tasks/abc477_g)。Library Checker に木上 Mo の問題が無いので AtCoder から取る。手元ではサンプル 2 つと総当たり 521 ケースで確認済み |
| `merge_sort_tree` | **済** | [static_range_sum_with_upper_bound](https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound)（`count_in` / `sum_in`、手元の全 10 ケースが AC）と [range_kth_smallest](https://judge.yosupo.jp/problem/range_kth_smallest)（`kth`、手元の全 24 ケースが AC）。強制オンラインの [ABC339 G](https://atcoder.jp/contests/abc339/tasks/abc339_g) 用のコードも残してある |
| `persistent_segtree` | **済** | [ABC453 G - Copy Query](https://atcoder.jp/contests/abc453/tasks/abc453_g)（AtCoder で AC）。列の丸ごとコピーを根の代入で行う。版 0 から build なしで始める形 |
| `digit_dp` | 未 | 未定。Library Checker に桁 DP そのものの問題は無い。[AWC0043 E](https://atcoder.jp/contests/awc0043/tasks/awc0043_e) で使って通る形は確認済み |
| `rolling_hash` | 未 | 未定。[zalgorithm](https://judge.yosupo.jp/problem/zalgorithm) は別物。AtCoder の文字列検索系から取る |
| `disjoint_sparse_table` | **済** | [staticrmq](https://judge.yosupo.jp/problem/staticrmq)（手元の全 27 ケースが AC）。非可換な op は `test/` の総当たりのみ |
| `segtree2d` | 未 | 未定。Library Checker の長方形クエリは座標が 10^9 まであり、密な格子の問題は無い |
| `dijkstra` | 未 | [shortest_path](https://judge.yosupo.jp/problem/shortest_path) |
| `swag` | **済** | [deque_operate_all_composite](https://judge.yosupo.jp/problem/deque_operate_all_composite)（両端の出し入れと非可換な合成、手元の全 16 ケースが AC）。min / 和 / 文字列連結は `test/` の総当たりのみ |
| `bfs` | **済** | [ABC007 C - 幅優先探索](https://atcoder.jp/contests/abc007/tasks/abc007_3)（重みなし）と [ARC005 C - 器物損壊！高橋君](https://atcoder.jp/contests/arc005/tasks/arc005_3)（重み 0 / 1）。どちらも AtCoder で AC。Library Checker に該当する問題が無いので AtCoder から取った |
| `convex_hull` | **済** | [static_convex_hull](https://judge.yosupo.jp/problem/static_convex_hull)（重なった点・一直線・空の入力を含む、手元の全 25 ケースが AC、最大 350 ms）。`area2` は `test/` の総当たりのみ |

verify を通したら、この表の状態を「済」にしてリンクを残す。記録はここだけにまとめる
（ヘッダのコメントには書かない）。
手元で全ケースを回すには `python tools/verify_local.py test/<階層>/verify/foo.cpp`。
これは Library Checker 専用なので、AtCoder のものはサンプルと総当たりで見る。
提出するときは `python tools/bundle.py test/<階層>/verify/foo.cpp` で 1 ファイルにまとめる。
