// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/ordered_set
#include "set/set.hpp"

int main() {
  cin.tie(0);
  ios::sync_with_stdio(false);
  int n, q;
  cin >> n >> q;
  TreeSet<int> ts;
  for (int i = 0; i < n; i++) {
    int a;
    cin >> a;
    ts.add(a);
  }
  while (q--) {
    int t, x;
    cin >> t >> x;
    switch (t) {
      case 0: ts.add(x); break;
      case 1: ts.remove(x); break;
      case 2:
        if (ts.size() < x) {
          cout << -1 << '\n';
        } else {
          cout << ts.get_kth(x - 1) << '\n';
        }
        break;
      case 3: cout << ts.rank(x).second << '\n'; break;
      case 4: cout << ts.find_lower(x).value_or(-1) << '\n'; break;
      case 5: cout << ts.find_upper(x).value_or(-1) << '\n'; break;
    }
  }
}