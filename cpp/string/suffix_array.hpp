#pragma once
#include "template/small_template.hpp"

namespace sa_in {

  // S-type suffixes are smaller than the suffix starting one position later.
  // The final symbol is the unique sentinel, smaller than every input symbol.
  inline vector<bool> s_types(const vector<int> &text) {
    int n = text.size();
    vector<bool> type(n, false);
    type[n - 1] = true;
    for (int i = n - 2; i >= 0; i--) {
      type[i] = text[i] < text[i + 1] || (text[i] == text[i + 1] && type[i + 1]);
    }
    return type;
  }

  // Place the supplied LMS suffixes at the ends of their buckets.
  inline vector<int>
    seed_buckets(const vector<int> &text, const vector<int> &boundaries, const vector<int> &lms) {
    int n = text.size();
    int m = lms.size();
    vector<int> sa(n, -1);
    vector<int> tail = boundaries;
    for (int q = m - 1; q >= 0; q--) {
      int i = lms[q];
      int c = text[i];
      tail[c + 1]--;
      sa[tail[c + 1]] = i;
    }
    return sa;
  }

  // Induce L-type predecessors toward the right.
  inline void induce_l(const vector<int> &text,
                       const vector<bool> &type,
                       const vector<int> &boundaries,
                       vector<int> &sa) {
    int n = text.size();
    vector<int> head = boundaries;
    for (int q = 0; q < n; q++) {
      int i = sa[q] - 1;
      if (i >= 0 && !type[i]) {
        int c = text[i];
        sa[head[c]] = i;
        head[c]++;
      }
    }
  }

  // Induce S-type predecessors toward the left.
  inline void induce_s(const vector<int> &text,
                       const vector<bool> &type,
                       const vector<int> &boundaries,
                       vector<int> &sa) {
    int n = text.size();
    vector<int> tail = boundaries;
    for (int q = n - 1; q >= 0; q--) {
      int i = sa[q] - 1;
      if (i >= 0 && type[i]) {
        int c = text[i];
        tail[c + 1]--;
        sa[tail[c + 1]] = i;
      }
    }
  }

  inline vector<int> induce(const vector<int> &text,
                            const vector<bool> &type,
                            const vector<int> &boundaries,
                            const vector<int> &lms) {
    vector<int> sa = seed_buckets(text, boundaries, lms);
    induce_l(text, type, boundaries, sa);
    induce_s(text, type, boundaries, sa);
    return sa;
  }

  // Compare two LMS substrings, including their terminating LMS symbols.
  inline bool same_lms(const vector<int> &text, int a, int a_end, int b, int b_end) {
    int distance = a_end - a;
    if (distance != b_end - b) {
      return false;
    }
    for (int d = 0; d <= distance; d++) {
      if (text[a + d] != text[b + d]) {
        return false;
      }
    }
    return true;
  }

  inline int lms_end(const vector<int> &lms, int id) {
    int m = lms.size();
    if (id + 1 < m) {
      return lms[id + 1];
    }
    return lms[id];
  }

  inline vector<int> bucket_boundaries(const vector<int> &text, int upper) {
    int n = text.size();
    vector<int> boundaries(upper + 2, 0);
    for (int i = 0; i < n; i++) {
      boundaries[text[i] + 1]++;
    }
    for (int i = 1; i < upper + 2; i++) {
      boundaries[i] += boundaries[i - 1];
    }
    return boundaries;
  }

  inline vector<int> lms_positions(const vector<bool> &type, vector<int> &lms_id) {
    int n = type.size();
    vector<int> lms;
    for (int i = 1; i < n; i++) {
      if (!type[i - 1] && type[i]) {
        lms_id[i] = lms.size();
        lms.push_back(i);
      }
    }
    return lms;
  }

  inline vector<int> collect_lms(const vector<int> &sa, const vector<int> &lms_id) {
    int n = sa.size();
    vector<int> order;
    for (int q = 0; q < n; q++) {
      int i = sa[q];
      if (i >= 0 && lms_id[i] >= 0) {
        order.push_back(i);
      }
    }
    return order;
  }

  inline bool
    equal_lms(const vector<int> &text, const vector<int> &lms, const vector<int> &lms_id, int a, int b) {
    int ae = lms_end(lms, lms_id[a]);
    int be = lms_end(lms, lms_id[b]);
    return same_lms(text, a, ae, b, be);
  }

  inline vector<int> name_lms(const vector<int> &text,
                              const vector<int> &order,
                              const vector<int> &lms,
                              const vector<int> &lms_id,
                              int &name) {
    int m = lms.size();
    vector<int> reduced(m, 0);
    name = 0;
    for (int q = 0; q < m; q++) {
      int i = order[q];
      int id = lms_id[i];
      if (q > 0) {
        int last = order[q - 1];
        bool equal = equal_lms(text, lms, lms_id, last, i);
        if (!equal) {
          name++;
        }
      }
      reduced[id] = name;
    }

    return reduced;
  }

  inline vector<int> reorder_lms(const vector<int> &lms, const vector<int> &reduced_sa) {
    int m = lms.size();
    vector<int> ordered_lms(m);
    for (int i = 0; i < m; i++) {
      ordered_lms[i] = lms[reduced_sa[i]];
    }
    return ordered_lms;
  }

  // SA-IS on a sequence ending in zero whose earlier symbols are in [1, upper].
  inline vector<int> sort_suffixes(const vector<int> &text, int upper) {
    int n = text.size();
    if (n == 1) {
      return vector<int>(1, 0);
    }
    vector<bool> type = s_types(text);
    vector<int> boundaries = bucket_boundaries(text, upper);
    vector<int> lms_id(n, -1);
    vector<int> lms = lms_positions(type, lms_id);

    // The first induced pass orders LMS substrings. Name them in that
    // order and recursively sort the suffixes of the sequence of names.
    vector<int> sa = induce(text, type, boundaries, lms);
    vector<int> order = collect_lms(sa, lms_id);
    int name = 0;
    vector<int> reduced = name_lms(text, order, lms, lms_id, name);
    vector<int> reduced_sa = sort_suffixes(reduced, name);
    vector<int> ordered_lms = reorder_lms(lms, reduced_sa);
    return induce(text, type, boundaries, ordered_lms);
  }

  inline vector<int> drop_sentinel(const vector<int> &with_sentinel) {
    int n = with_sentinel.size() - 1;
    vector<int> answer(n);
    for (int i = 0; i < n; i++) {
      answer[i] = with_sentinel[i + 1];
    }
    return answer;
  }

  inline vector<int> without_sentinel(const vector<int> &text, int upper) {
    vector<int> with_sentinel = sort_suffixes(text, upper);
    return drop_sentinel(with_sentinel);
  }

} // namespace sa_in

/**
 * @brief Suffix Array (SA-IS) O(n + upper)
 * 
 * @tparam T [0, upper]
 * @param s 
 * @return vector<int> 
 */
inline vector<int> suffix_array(const vector<int> &s, int upper) {
  int n = s.size();
  if (n == 0) {
    return vector<int>();
  }
  vector<int> text(n + 1, 0);
  for (int i = 0; i < n; i++) {
    text[i] = s[i] + 1;
  }
  return sa_in::without_sentinel(text, upper + 1);
}

/**
 * @brief Suffix Array (SA-IS) O(n log n)
 * 
 * @param s 文字列
 * @return vector<int> 
 */
inline vector<int> suffix_array(const string &s) {
  int n = s.size();
  vector<int> text(n + 1, 0);
  for (int i = 0; i < n; i++) {
    int byte = s[i];
    if (byte < 0) {
      byte += 256;
    }
    text[i] = byte + 1;
  }
  return sa_in::without_sentinel(text, 256);
}

/**
 * @brief Suffix Array O(n log n)
 * 
 * @tparam T 範囲を問わない（座標圧縮）
 * @param s 
 * @return vector<int> 
 */
template<class T>
inline vector<int> suffix_array(const vector<T> &s) {
  int n = s.size();
  vector<T> alphabet = s;
  sort(alphabet.begin(), alphabet.end());
  alphabet.erase(unique(alphabet.begin(), alphabet.end()), alphabet.end());
  vector<int> text(n + 1, 0);
  for (int i = 0; i < n; i++) {
    int rank = lower_bound(alphabet.begin(), alphabet.end(), s[i]) - alphabet.begin();
    text[i] = rank + 1;
  }
  int upper = alphabet.size();
  return sa_in::without_sentinel(text, upper);
}
