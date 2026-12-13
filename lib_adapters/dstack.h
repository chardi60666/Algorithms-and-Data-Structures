// Copyright 2026 chardi

#ifndef LIB_ADAPTERS_DSTACK_H_
#define LIB_ADAPTERS_DSTACK_H_

#include <cstddef>
#include "lib_dlinkedlist/dlinkedlist.h"

template <class T>
class DStack {
 public:
  bool empty() const { return items_.empty(); }
  std::size_t size() const { return items_.size(); }
  void push(const T& value) { items_.push_front(value); }
  const T& top() const { return items_.front(); }
  void pop() { items_.pop_front(); }

 private:
  DLinkedList<T> items_;
};

#endif  // LIB_ADAPTERS_DSTACK_H_
