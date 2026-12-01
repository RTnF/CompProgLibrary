// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/zalgorithm
#include "string/z_algorithm.hpp"

int main() {
  cin.tie(0);
  ios::sync_with_stdio(false);
  string S;
  cin >> S;
  auto Z = z_algorithm(S);
  for (int i = 0; i < (int)Z.size(); i++) {
    cout << Z[i] << " \n"[i + 1 == (int)Z.size()];
  }
}