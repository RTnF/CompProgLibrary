#pragma once
#include "template/small_template.hpp"

/**
 * @brief 最長狭義増加部分列（LIS）の要素位置別候補インデックス一覧
 * i_0 < i_1 < ... < i_{L-1}）の j 番目に現れる添字 i を昇順に並べた配列を返す
 * 各行 cand[j] 上では値 a[i] が広義単調減少になる
 * 時間計算量: O(n log L)、追加空間計算量: O(n)（n = a.size()）
 * https://miscalc.hatenablog.com/entry/2024/07/25/212618
 *
 * @tparam T 要素の型 operator< が必要
 * @param a
 * @return vector<vector<int>> LIS の位置 j ごとに現れ得る添字の昇順リスト
 */
template<class T>
vector<vector<int>> lis(const vector<T> &a) {
  int n = a.size();
  vector<T> tail;
  tail.reserve(n);
  vector<int> layer(n);
  for (int i = 0; i < n; i++) {
    int len = tail.size();
    if (len == 0 || tail[len - 1] < a[i]) {
      layer[i] = len;
      tail.push_back(a[i]);
    } else {
      int lo = 0;
      int w = len;
      while (w > 1) {
        int h = w / 2;
        lo = tail[lo + h - 1] < a[i] ? lo + h : lo;
        w -= h;
      }
      layer[i] = lo;
      tail[lo] = a[i];
    }
  }
  int len = tail.size();
  vector<int> cnt(len);
  for (int i = n - 1; i >= 0; i--) {
    int k = layer[i];
    if (k == len - 1 || (cnt[k + 1] > 0 && a[i] < tail[k + 1])) {
      tail[k] = a[i];
      cnt[k]++;
    } else {
      layer[i] = -1;
    }
  }
  vector<vector<int>> cand(len);
  for (int k = 0; k < len; k++) {
    cand[k].resize(cnt[k]);
  }
  for (int i = n - 1; i >= 0; i--) {
    int k = layer[i];
    if (k >= 0) {
      cnt[k]--;
      cand[k][cnt[k]] = i;
    }
  }
  return cand;
}