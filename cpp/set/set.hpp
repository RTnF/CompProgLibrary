#pragma once
#include "random/xorshift.hpp"
#include "template/small_template.hpp"

/**
 * @brief 重複なしの集合
 * 挿入 O(log n)
 * 削除 O(log n)
 * 検索 O(log n)
 * 実装：AVL木
 * @tparam T 要素の型
 */
template<class T = int64_t>
class TreeSet {
  static const size_t none;

  struct Slot {
    mutable optional<T> key;
    size_t left;
    size_t right;
    size_t height;
    size_t size;
    size_t first;
    size_t last;
  };

  unique_ptr<deque<Slot>> slots;
  size_t root;
  size_t free_head;

  size_t subtree_size(size_t index) const { return index == none ? 0 : (*slots)[index].size; }

  size_t subtree_height(size_t index) const { return index == none ? 0 : (*slots)[index].height; }

  size_t allocate(T key) {
    if (free_head == none) {
      if (slots.get() == nullptr)
        slots = make_unique<deque<Slot>>();
      (*slots).emplace_back();
      free_head = (slots.get() == nullptr ? 0 : (*slots).size()) - 1;
      (*slots)[free_head].left = none;
    }
    const size_t index = free_head;
    (*slots)[index].key.emplace(key);
    free_head = (*slots)[index].left;
    (*slots)[index].left = none;
    (*slots)[index].right = none;
    (*slots)[index].height = 1;
    (*slots)[index].size = 1;
    (*slots)[index].first = index;
    (*slots)[index].last = index;
    return index;
  }

  void release(size_t index) {
    (*slots)[index].key.reset();
    (*slots)[index].left = free_head;
    free_head = index;
  }

  void refresh(size_t index) {
    const size_t left = (*slots)[index].left;
    const size_t right = (*slots)[index].right;
    const size_t a = subtree_height(left);
    const size_t b = subtree_height(right);
    (*slots)[index].height = 1 + (a < b ? b : a);
    (*slots)[index].size = 1 + subtree_size(left) + subtree_size(right);
    (*slots)[index].first = left == none ? index : (*slots)[left].first;
    (*slots)[index].last = right == none ? index : (*slots)[right].last;
  }

  size_t rotate_left(size_t index) {
    const size_t pivot = (*slots)[index].right;
    (*slots)[index].right = (*slots)[pivot].left;
    (*slots)[pivot].left = index;
    refresh(index);
    refresh(pivot);
    return pivot;
  }

  size_t rotate_right(size_t index) {
    const size_t pivot = (*slots)[index].left;
    (*slots)[index].left = (*slots)[pivot].right;
    (*slots)[pivot].right = index;
    refresh(index);
    refresh(pivot);
    return pivot;
  }

  size_t rebalance(size_t index) {
    const size_t left = (*slots)[index].left;
    const size_t right = (*slots)[index].right;
    const size_t a = subtree_height(left);
    const size_t b = subtree_height(right);
    if (b + 1 < a) {
      const size_t outer = subtree_height((*slots)[left].left);
      const size_t inner = subtree_height((*slots)[left].right);
      if (outer < inner)
        (*slots)[index].left = rotate_left(left);
      return rotate_right(index);
    }
    if (a + 1 < b) {
      const size_t outer = subtree_height((*slots)[right].right);
      const size_t inner = subtree_height((*slots)[right].left);
      if (outer < inner)
        (*slots)[index].right = rotate_right(right);
      return rotate_left(index);
    }
    refresh(index);
    return index;
  }

  size_t insert(size_t index, T key) {
    if (index == none)
      return allocate(key);
    if (key < (*slots)[index].key.value()) {
      (*slots)[index].left = insert((*slots)[index].left, key);
    } else if ((*slots)[index].key.value() < key) {
      (*slots)[index].right = insert((*slots)[index].right, key);
    } else {
      return index;
    }
    return rebalance(index);
  }

  // Detach the minimum by index so deleting a key never assigns a stored T.
  pair<size_t, size_t> detach_first(size_t index) {
    const size_t left = (*slots)[index].left;
    if (left == none)
      return {index, (*slots)[index].right};
    auto [first, replacement] = detach_first(left);
    (*slots)[index].left = replacement;
    const size_t top = rebalance(index);
    return {first, top};
  }

  size_t erase(size_t index, T key) {
    if (index == none)
      return none;
    if (key < (*slots)[index].key.value()) {
      (*slots)[index].left = erase((*slots)[index].left, key);
      return rebalance(index);
    }
    if ((*slots)[index].key.value() < key) {
      (*slots)[index].right = erase((*slots)[index].right, key);
      return rebalance(index);
    }
    const size_t left = (*slots)[index].left;
    const size_t right = (*slots)[index].right;
    release(index);
    if (left == none)
      return right;
    if (right == none)
      return left;
    auto [first, replacement] = detach_first(right);
    (*slots)[first].left = left;
    (*slots)[first].right = replacement;
    return rebalance(first);
  }

  void copy_contents(const TreeSet &other) {
    root = other.root;
    free_head = other.free_head;
    for (size_t i = 0; i < (other.slots.get() == nullptr ? 0 : (*other.slots).size()); ++i) {
      if (slots.get() == nullptr)
        slots = make_unique<deque<Slot>>();
      (*slots).emplace_back();
      if ((*other.slots)[i].key.has_value())
        (*slots)[i].key.emplace((*other.slots)[i].key.value());
      (*slots)[i].left = (*other.slots)[i].left;
      (*slots)[i].right = (*other.slots)[i].right;
      (*slots)[i].height = (*other.slots)[i].height;
      (*slots)[i].size = (*other.slots)[i].size;
      (*slots)[i].first = (*other.slots)[i].first;
      (*slots)[i].last = (*other.slots)[i].last;
    }
  }

  void swap_contents(TreeSet &other) {
    slots.swap(other.slots);
    const size_t old_root = root;
    const size_t old_free = free_head;
    root = other.root;
    free_head = other.free_head;
    other.root = old_root;
    other.free_head = old_free;
  }

public:
  TreeSet() noexcept: slots(), root(none), free_head(none) {}

  TreeSet(const TreeSet &other): slots(), root(none), free_head(none) { copy_contents(other); }

  TreeSet(TreeSet &&other) noexcept: slots(), root(other.root), free_head(other.free_head) {
    slots.swap(other.slots);
    other.root = none;
    other.free_head = none;
  }

  TreeSet &operator=(const TreeSet &other) {
    TreeSet copy {};
    copy.copy_contents(other);
    swap_contents(copy);
    return *this;
  }

  TreeSet &operator=(TreeSet &&other) noexcept {
    slots.swap(other.slots);
    const size_t old_root = root;
    const size_t old_free = free_head;
    root = other.root;
    free_head = other.free_head;
    other.root = old_root;
    other.free_head = old_free;
    return *this;
  }

  void add(T key) { root = insert(root, key); }
  void remove(T key) { root = erase(root, key); }

  bool find(T key) {
    size_t index = root;
    while (index != none) {
      if (key < (*slots)[index].key.value())
        index = (*slots)[index].left;
      else if ((*slots)[index].key.value() < key)
        index = (*slots)[index].right;
      else
        return true;
    }
    return false;
  }

  T min() {
    assert(root != none);
    const size_t index = (*slots)[root].first;
    return (*slots)[index].key.value();
  }

  T max() {
    assert(root != none);
    const size_t index = (*slots)[root].last;
    return (*slots)[index].key.value();
  }

  int size() { return static_cast<int>(subtree_size(root)); }

  /**
   * @brief 要素がある位置を返す
   * 
   * @param key 
   * @return pair<int, int> {i, i+1} (i = 0, 1, ..., n-1) なければ {-1, -1}
   */
  pair<int, int> rank(T key) const {
    size_t index = root;
    size_t before = 0;
    while (index != none) {
      if (key < (*slots)[index].key.value()) {
        index = (*slots)[index].left;
      } else if ((*slots)[index].key.value() < key) {
        before += 1 + subtree_size((*slots)[index].left);
        index = (*slots)[index].right;
      } else {
        const size_t first = before + subtree_size((*slots)[index].left);
        return {static_cast<int>(first), static_cast<int>(first + 1)};
      }
    }
    return {-1, -1};
  }

  /**
   * @brief k番目の要素を返す
   * 
   * @param position 0-indexed
   * @return T 
   */
  T get_kth(size_t position) const {
    assert(position < subtree_size(root));
    size_t index = root;
    for (;;) {
      const size_t left_size = subtree_size((*slots)[index].left);
      if (position < left_size) {
        index = (*slots)[index].left;
      } else if (position == left_size) {
        return (*slots)[index].key.value();
      } else {
        position -= left_size + 1;
        index = (*slots)[index].right;
      }
    }
  }

  /**
   * @brief key以下の要素の個数を数える
   * 
   * @param key 
   * @return optional<T> 
   */
  size_t count_lower(T key) const {
    size_t index = root;
    size_t cnt = 0;
    while (index != none) {
      if (key < (*slots)[index].key.value()) {
        index = (*slots)[index].left;
      } else {
        cnt += 1 + subtree_size((*slots)[index].left);
        index = (*slots)[index].right;
      }
    }
    return cnt;
  }

  /**
   * @brief key以下で最大の要素を探す
   * 
   * @param key 
   * @return optional<T> 
   */
  optional<T> find_lower(T key) const {
    size_t index = root;
    size_t candidate = none;
    while (index != none) {
      if (key < (*slots)[index].key.value()) {
        index = (*slots)[index].left;
      } else {
        candidate = index;
        index = (*slots)[index].right;
      }
    }
    if (candidate == none)
      return optional<T>();
    return optional<T>((*slots)[candidate].key.value());
  }

  /**
   * @brief key以上で最小の要素を探す
   * 
   * @param key 
   * @return optional<T> 
   */
  optional<T> find_upper(T key) const {
    size_t index = root;
    size_t candidate = none;
    while (index != none) {
      if ((*slots)[index].key.value() < key) {
        index = (*slots)[index].right;
      } else {
        candidate = index;
        index = (*slots)[index].left;
      }
    }
    if (candidate == none)
      return optional<T>();
    return optional<T>((*slots)[candidate].key.value());
  }
};

template<class T>
const size_t TreeSet<T>::none = ~size_t(0);
