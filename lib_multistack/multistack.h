// Copyright 2026 ADS student project

#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_

#include <cstddef>
#include <stdexcept>
#include <vector>

template <class T>
class MultiStack {
 public:
  MultiStack(std::size_t count, std::size_t capacity)
      : items_(capacity), starts_(count), sizes_(count, 0),
        capacities_(count) {
    if (count == 0 || capacity < count) {
      throw std::invalid_argument("Invalid stack count or capacity");
    }
    std::size_t start = 0;
    for (std::size_t i = 0; i < count; ++i) {
      starts_[i] = start;
      capacities_[i] = capacity / count + (i < capacity % count);
      start += capacities_[i];
    }
  }

  bool empty(std::size_t index) const { return size(index) == 0; }

  std::size_t size(std::size_t index) const {
    check_index(index);
    return sizes_[index];
  }

  std::size_t capacity(std::size_t index) const {
    check_index(index);
    return capacities_[index];
  }

  void push(std::size_t index, const T& value) {
    check_index(index);
    if (sizes_[index] == capacities_[index]) {
      T saved = value;
      repack(index);
      items_[starts_[index] + sizes_[index]] = saved;
    } else {
      items_[starts_[index] + sizes_[index]] = value;
    }
    ++sizes_[index];
  }

  const T& top(std::size_t index) const {
    check_not_empty(index);
    return items_[starts_[index] + sizes_[index] - 1];
  }

  void pop(std::size_t index) {
    check_not_empty(index);
    --sizes_[index];
  }

 private:
  void check_index(std::size_t index) const {
    if (index >= sizes_.size()) {
      throw std::out_of_range("Invalid stack index");
    }
  }

  void check_not_empty(std::size_t index) const {
    check_index(index);
    if (sizes_[index] == 0) {
      throw std::out_of_range("Stack is empty");
    }
  }

  void repack(std::size_t index) {
    std::size_t used = 0;
    for (std::size_t size : sizes_) {
      used += size;
    }
    if (used == items_.size()) {
      throw std::overflow_error("MultiStack is full");
    }
    std::size_t free = items_.size() - used;
    std::size_t weight = used + sizes_.size();
    std::vector<std::size_t> spaces(sizes_.size());
    for (std::size_t i = 0; i < sizes_.size(); ++i) {
      // An empty stack has weight 1 so it can receive free memory too.
      spaces[i] = static_cast<std::size_t>(
          static_cast<long double>(free) * (sizes_[i] + 1) / weight);
      free -= spaces[i];
      weight -= sizes_[i] + 1;
    }
    if (spaces[index] == 0) {
      for (std::size_t i = 0; i < spaces.size(); ++i) {
        if (spaces[i] > 0) {
          --spaces[i];
          ++spaces[index];
          break;
        }
      }
    }
    std::vector<T> packed(items_.size());
    std::vector<std::size_t> starts(sizes_.size());
    std::vector<std::size_t> capacities(sizes_.size());
    std::size_t start = 0;
    for (std::size_t i = 0; i < sizes_.size(); ++i) {
      starts[i] = start;
      capacities[i] = sizes_[i] + spaces[i];
      for (std::size_t j = 0; j < sizes_[i]; ++j) {
        packed[start + j] = items_[starts_[i] + j];
      }
      start += capacities[i];
    }
    items_.swap(packed);
    starts_.swap(starts);
    capacities_.swap(capacities);
  }

  std::vector<T> items_;
  std::vector<std::size_t> starts_;
  std::vector<std::size_t> sizes_;
  std::vector<std::size_t> capacities_;
};

#endif  // LIB_MULTISTACK_MULTISTACK_H_
