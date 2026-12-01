#pragma once
#include "template/small_template.hpp"

/**
 * @brief Z-Algorithm O(n)
 *        S と S[i, n) の最長共通接頭辞の長さ
 * 
 * @tparam T 
 * @param s 
 * @return vector<int> 
 */
template<class T>
inline vector<int> z_algorithm(const vector<T> &s) {
  int n = s.size();
  vector<int> z(n, 0);
  if (n == 0) {
    return z;
  }
  z[0] = n;
  int left = 0;
  int right = 0;
  for (int i = 1; i < n; i++) {
    int h = i < right ? min(right - i, z[i - left]) : 0;
    while (i + h < n && s[h] == s[i + h]) {
      h++;
    }
    z[i] = h;
    if (right < i + h) {
      left = i;
      right = i + h;
    }
  }
  return z;
}

inline vector<int> z_algorithm(const string &s) {
  int n = s.size();
  vector<int> symbols(n);
  for (int i = 0; i < n; i++) {
    symbols[i] = s[i];
  }
  return z_algorithm(symbols);
}