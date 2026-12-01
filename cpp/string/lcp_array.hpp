#pragma once
#include "template/small_template.hpp"

/**
 * @brief LCP Array
 *        aaa
 * 
 * @tparam T 
 * @param s 文字配列 |S| >= 1
 * @param sa Suffix Array
 * @return vector<int> r と r+1 の共通接頭辞の長さ
 */
template<class T>
inline vector<int> lcp_array(const vector<T> &s, const vector<int> &sa) {
  int n = s.size();
  vector<int> rank(n);
  for (int r = 0; r < n; r++) {
    rank[sa[r]] = r;
  }
  vector<int> lcp(n - 1);
  int h = 0;
  for (int i = 0; i < n; i++) {
    int r = rank[i];
    if (r == 0) {
      h = 0;
    } else {
      int j = sa[r - 1];
      while (i + h < n && j + h < n && s[i + h] == s[j + h]) {
        h++;
      }
      lcp[r - 1] = h;
      if (h > 0) {
        h--;
      }
    }
  }
  return lcp;
}

/**
 * @brief LCP Array
 * 
 * @param s 文字列 |S| >= 1
 * @param sa Suffix Array
 * @return vector<int> r と r+1 の共通接頭辞の長さ
 */
inline vector<int> lcp_array(const string &s, const vector<int> &sa) {
  int n = s.size();
  vector<int> symbols(n);
  for (int i = 0; i < n; i++) {
    int byte = s[i];
    if (byte < 0) {
      byte += 256;
    }
    symbols[i] = byte;
  }
  return lcp_array(symbols, sa);
}