// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/longest_increasing_subsequence
#include "array/longest_increasing_subsequence.hpp"

int main() {
  cin.tie(0);
  ios::sync_with_stdio(false);
  int n;
  cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }
  auto ls = lis(a);
  int s = ls.size();
  cout << s << '\n';
  for (int i = 0; i < s; i++) {
    cout << ls[i][0] << " \n"[i == s - 1];
  }
}