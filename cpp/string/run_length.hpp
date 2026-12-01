#pragma once
#include "template/small_template.hpp"

/**
 * @brief ランレングス圧縮
 * 
 * @tparam T 
 * @param v 配列
 * @param values 文字
 * @param counts その文字の連長
 * @return values, countsの長さ
 */
template<class T>
inline int run_length(const vector<T> &v, vector<T> &values, vector<int> &counts) {
  int n = (int)v.size();
  if (n == 0) {
    return 0;
  }
  T pre = v[0];
  int cnt = 0;
  int m = 0;
  for (int i = 0; i < n; i++) {
    if (pre == v[i]) {
      cnt++;
    } else {
      values[m] = pre;
      counts[m] = cnt;
      m++;
      pre = v[i];
      cnt = 1;
    }
  }
  values[m] = pre;
  counts[m] = cnt;
  m++;
  return m;
}