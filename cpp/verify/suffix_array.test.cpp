// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/suffixarray
#include "string/suffix_array.hpp"

int main() {
  cin.tie(0);
  ios::sync_with_stdio(false);
  string S;
  cin >> S;
  auto SA = suffix_array(S);
  for (int i = 0; i < (int)SA.size(); i++) {
    cout << SA[i] << " \n"[i + 1 == (int)SA.size()];
  }
}