// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/two_sat
#include "graph/two_sat.hpp"

void string_ignore() {
  string s;
  cin >> s;
}

int main() {
  cin.tie(0);
  ios::sync_with_stdio(false);
  string_ignore();
  string_ignore();
  int n, m;
  cin >> n >> m;
  TwoSat ts(n);
  for (int i = 0; i < m; i++) {
    int x, y;
    cin >> x >> y;
    string_ignore();
    ts.add_clause(abs(x) - 1, x > 0, abs(y) - 1, y > 0);
  }
  auto sat = ts.build();
  if (sat.has_value()) {
    cout << "s SATISFIABLE\nv ";
    for (int i = 0; i < n; i++) {
      cout << ' ' << (sat.value()[i] ? i + 1 : -i - 1);
    }
    cout << " 0\n";

  } else {
    cout << "s UNSATISFIABLE\n";
  }
}