#pragma once
#include "graph/strongly_connected_components.hpp"

/**
 * @brief 2-SAT
 */
class TwoSat {
  vector<bool> answer_;
  int n_;
  ListGraph<int> g_;

public:
  TwoSat(int n): n_(n), g_(2 * n) {}
  /**
   * @brief 条件 (x_i == f) || (x_j == g) を追加する
   *   O(1) amortized
   */
  void add_clause(int i, bool f, int j, bool g) {
    g_.add_edge(2 * i + (f ? 0 : 1), 2 * j + (g ? 1 : 0));
    g_.add_edge(2 * j + (g ? 0 : 1), 2 * i + (f ? 1 : 0));
  }
  /**
   * @brief 充足可能なら構築し、不可能ならnulloptを返す
   *   O(n + m) m: 条件式の数
   */
  optional<vector<bool>> build() {
    vector<vector<int>> groups = g_.scc();
    int k = groups.size();
    vector<int> id(2 * n_, 0);
    for (int c = 0; c < k; c++) {
      int len = groups[c].size();
      for (int t = 0; t < len; t++)
        id[groups[c][t]] = c;
    }
    for (int i = 0; i < n_; i++) {
      if (id[2 * i] == id[2 * i + 1])
        return nullopt;
    }
    answer_.resize(n_);
    for (int i = 0; i < n_; i++) {
      answer_[i] = id[2 * i] < id[2 * i + 1];
    }
    return answer_;
  }
};
