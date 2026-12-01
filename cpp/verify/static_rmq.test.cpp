// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/staticrmq
#include "algebraic_structure/monoid.hpp"
#include "segment_tree/disjoint_sparse_table.hpp"

int main() {
  cin.tie(0);
  ios::sync_with_stdio(false);
  int N, Q;
  cin >> N >> Q;
  vector<MonoidMin<int>> a(N);
  for (int i = 0; i < N; i++) {
    cin >> a[i].x;
  }
  DisjointSparseTable<MonoidMin<int>> dst(a);
  while (Q--) {
    int l, r;
    cin >> l >> r;
    cout << dst.product(l, r).x << '\n';
  }
}