// Copyright 2026 chardi

#ifndef LIB_STRUCTURES_STACK_H_
#define LIB_STRUCTURES_STACK_H_

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

template <class T>
class Stack {
 public:
  Stack() = default;
  Stack(const Stack& other) {
    if (other.capacity_) {
      data_.reset(new T[other.capacity_]);
      capacity_ = other.capacity_;
      for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
      }
      size_ = other.size_;
    }
  }
  Stack(Stack&& other) noexcept { swap(other); }
  Stack& operator=(const Stack& other) {
    if (this != &other) {
      Stack duplicate(other);
      swap(duplicate);
    }
    return *this;
  }
  Stack& operator=(Stack&& other) noexcept {
    if (this != &other) {
      Stack moved(std::move(other));
      swap(moved);
    }
    return *this;
  }
  bool empty() const { return size_ == 0; }
  std::size_t size() const { return size_; }
  void push(const T& value) {
    if (size_ == capacity_) {
      T saved = value;
      grow();
      data_[size_] = saved;
    } else {
      data_[size_] = value;
    }
    ++size_;
  }
  const T& top() const {
    check_not_empty();
    return data_[size_ - 1];
  }
  void pop() {
    check_not_empty();
    --size_;
  }

 private:
  void check_not_empty() const {
    if (empty()) throw std::out_of_range("Stack is empty");
  }
  void grow() {
    if (capacity_ > static_cast<std::size_t>(-1) / 2 / sizeof(T)) {
      throw std::length_error("Stack is too large");
    }
    std::size_t capacity = capacity_ ? capacity_ * 2 : 4;
    std::unique_ptr<T[]> data(new T[capacity]);
    for (std::size_t i = 0; i < size_; ++i) {
      data[i] = data_[i];
    }
    data_.swap(data);
    capacity_ = capacity;
  }
  void swap(Stack& other) noexcept {
    data_.swap(other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }
  std::unique_ptr<T[]> data_;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

#endif  // LIB_STRUCTURES_STACK_H_
