// Copyright 2026 ADS student project

#ifndef LIB_DLINKEDLIST_DLINKEDLIST_H_
#define LIB_DLINKEDLIST_DLINKEDLIST_H_

#include <cstddef>
#include <stdexcept>
#include <utility>

template <class T>
struct DNode {
  T data;
  DNode* next;
  DNode* prev;
};

template <class T>
class DLinkedList {
 public:
  class Iterator {
   public:
    explicit Iterator(DNode<T>* node = nullptr, DNode<T>* tail = nullptr)
        : node_(node), tail_(tail) {}
    T& operator*() const {
      if (!node_) {
        throw std::out_of_range("Cannot dereference end");
      }
      return node_->data;
    }
    bool operator==(const Iterator& other) const {
      return node_ == other.node_;
    }
    bool operator!=(const Iterator& other) const { return !(*this == other); }

    Iterator& operator++() {
      if (!node_) {
        throw std::out_of_range("Cannot increment end");
      }
      node_ = node_->next;
      return *this;
    }
    Iterator operator++(int) {
      Iterator old = *this;
      ++*this;
      return old;
    }
    Iterator& operator+=(std::size_t count) {
      while (count--) {
        ++*this;
      }
      return *this;
    }
    Iterator operator+(std::size_t count) const {
      Iterator result = *this;
      result += count;
      return result;
    }

    Iterator& operator--() {
      DNode<T>* previous = node_ ? node_->prev : tail_;
      if (!previous) {
        throw std::out_of_range("Cannot decrement begin");
      }
      node_ = previous;
      return *this;
    }
    Iterator operator--(int) {
      Iterator old = *this;
      --*this;
      return old;
    }
    Iterator& operator-=(std::size_t count) {
      while (count--) {
        --*this;
      }
      return *this;
    }
    Iterator operator-(std::size_t count) const {
      Iterator result = *this;
      result -= count;
      return result;
    }

   private:
    DNode<T>* node_;
    DNode<T>* tail_;
  };

  Iterator begin() { return Iterator(_head, _tail); }
  Iterator end() { return Iterator(nullptr, _tail); }

  DLinkedList() = default;

  DLinkedList(const DLinkedList& other) {
    DLinkedList duplicate;
    for (const DNode<T>* node = other._head; node; node = node->next) {
      duplicate.push_back(node->data);
    }
    swap(duplicate);
  }

  DLinkedList(DLinkedList&& other) noexcept { swap(other); }

  DLinkedList& operator=(const DLinkedList& other) {
    if (this != &other) {
      DLinkedList duplicate(other);
      swap(duplicate);
    }
    return *this;
  }

  DLinkedList& operator=(DLinkedList&& other) noexcept {
    if (this != &other) {
      clear();
      swap(other);
    }
    return *this;
  }

  ~DLinkedList() { clear(); }

  bool empty() const noexcept { return _size == 0; }
  std::size_t size() const noexcept { return _size; }

  const T& front() const {
    check_not_empty();
    return _head->data;
  }

  const T& back() const {
    check_not_empty();
    return _tail->data;
  }

  void push_front(const T& value) {
    DNode<T>* old_head = _head;
    _head = new DNode<T>{value, old_head, nullptr};
    if (old_head != nullptr) {
      old_head->prev = _head;
    }
    if (!_tail) {
      _tail = _head;
    }
    ++_size;
  }

  void push_back(const T& value) {
    DNode<T>* old_tail = _tail;
    DNode<T>* node = new DNode<T>{value, nullptr, old_tail};
    if (old_tail != nullptr) {
      old_tail->next = node;
    } else {
      _head = node;
    }
    _tail = node;
    ++_size;
  }

  void pop_front() {
    check_not_empty();
    DNode<T>* old_head = _head;
    _head = _head->next;
    if (_head) {
      _head->prev = nullptr;
    }
    delete old_head;
    --_size;
    if (!_head) {
      _tail = nullptr;
    }
  }

  void pop_back() {
    check_not_empty();
    DNode<T>* old_tail = _tail;
    _tail = _tail->prev;
    if (_tail) {
      _tail->next = nullptr;
    } else {
      _head = nullptr;
    }
    delete old_tail;
    --_size;
  }

  void clear() noexcept {
    while (_head) {
      DNode<T>* old_head = _head;
      _head = _head->next;
      delete old_head;
    }
    _tail = nullptr;
    _size = 0;
  }

 private:
  void check_not_empty() const {
    if (empty()) {
      throw std::out_of_range("DLinkedList is empty");
    }
  }

  void swap(DLinkedList& other) noexcept {
    std::swap(_head, other._head);
    std::swap(_tail, other._tail);
    std::swap(_size, other._size);
  }

  DNode<T>* _head = nullptr;
  DNode<T>* _tail = nullptr;
  std::size_t _size = 0;
};

#endif  // LIB_DLINKEDLIST_DLINKEDLIST_H_
