#pragma once
#include "graph/graph_list.hpp"

// Builds the CSR arrays used by the graph algorithms of this library from an edge list (the arcs of ListGraph::add_edge;
// for ListGraph::add_bidirectional_edge list both directions). Arc i goes from from[i] to to[i]. Afterwards the arcs
// leaving v are target[head[v] .. head[v + 1]), in the order of the input.
// Preconditions: from.size() == to.size() == target.size() == m, head.size() == n + 1 and every entry of head is 0,
// pos.size() == n (scratch), every from[i] and to[i] is in [0, n), n < 2^31 - 2, m < 2^31 - 1.
// Result: head[0] == 0, head is non-decreasing, head[n] == m, and for all u, w: there is an arc u -> w in the CSR
// arrays if and only if some i has from[i] == u and to[i] == w.
// Time O(n + m), extra space O(1) beyond `pos`.
void csr_build(const vector<int> &from,
               const vector<int> &to,
               vector<int> &head,
               vector<int> &target,
               vector<int> &pos,
               int n) {
  int m = from.size();
  for (int i = 0; i < m; i++) {
    int f = from[i];
    head[f + 1]++;
  }
  for (int v = 0; v < n; v++) {
    head[v + 1] += head[v];
  }
  for (int v = 0; v < n; v++) {
    pos[v] = head[v];
  }
  for (int i = 0; i < m; i++) {
    int f = from[i];
    int p = pos[f];
    target[p] = to[i];
    pos[f] = p + 1;
  }
}

// Strongly connected components of a directed graph (the AtCoder Library's scc_graph::scc contract) by Tarjan's
// algorithm with an explicit stack. scc(n, edges) returns the components as lists of vertices; every vertex is in
// exactly one list, two vertices are in the same list iff each reaches the other, and the lists are in topological
// order: for every edge (u, v), the list of u comes no later than the list of v. Within a list the vertices are in
// increasing order. Self-loops and parallel edges are allowed.
// Preconditions: 0 <= n, every edge has both ends in [0, n), n + edges.size() < 2^31.
// Time O(n + m), extra space O(n + m) (m = edges.size()).
template<class Cost, class E>
vector<vector<int>> ListGraph<Cost, E>::scc() {
  vector<int> from, to, head(n_ + 1, 0), target(m_), pos(n_), ord(n_, -1), low(n_, 0), ids(n_, 0),
    it(n_, 0), visited, stk;
  from.reserve(m_);
  to.reserve(m_);
  for (auto &&v: adj) {
    for (auto &&e: v) {
      from.emplace_back(e.from);
      to.emplace_back(e.to);
    }
  }
  csr_build(from, to, head, target, pos, n_);
  int now = 0;
  int groups = 0;
  for (int r = 0; r < n_; r++) {
    if (ord[r] != -1)
      continue;
    ord[r] = now;
    low[r] = now;
    now++;
    visited.emplace_back(r);
    it[r] = head[r];
    stk.emplace_back(r);
    while (!stk.empty()) {
      int v = stk.back();
      if (it[v] < head[v + 1]) {
        int w = target[it[v]];
        it[v]++;
        if (ord[w] == -1) {
          ord[w] = now;
          low[w] = now;
          now++;
          visited.emplace_back(w);
          it[w] = head[w];
          stk.emplace_back(w);
        } else if (ord[w] < low[v]) {
          low[v] = ord[w];
        }
      } else {
        stk.pop_back();
        if (low[v] == ord[v]) {
          while (true) {
            int u = visited.back();
            visited.pop_back();
            ord[u] = n_;
            ids[u] = groups;
            if (u == v)
              break;
          }
          groups++;
        }
        if (!stk.empty()) {
          int p = stk.back();
          if (low[v] < low[p]) {
            low[p] = low[v];
          }
        }
      }
    }
  }
  vector<int> cnt(groups, 0);
  for (int v = 0; v < n_; v++) {
    cnt[groups - 1 - ids[v]]++;
  }
  vector<vector<int>> res(groups);
  for (int g = 0; g < groups; g++) {
    res[g].reserve(cnt[g]);
  }
  for (int v = 0; v < n_; v++) {
    res[groups - 1 - ids[v]].emplace_back(v);
  }
  return res;
}