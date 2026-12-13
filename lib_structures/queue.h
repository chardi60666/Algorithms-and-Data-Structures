// Copyright 2026 chardi

#ifndef LIB_STRUCTURES_QUEUE_H_
#define LIB_STRUCTURES_QUEUE_H_

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

template <class T>
class Queue {
 public:
  Queue() = default;
  Queue(const Queue& other) {
    if (other.capacity_) {
      data_.reset(new T[other.capacity_]);
      capacity_ = other.capacity_;
      for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[(other.head_ + i) % other.capacity_];
      }
      size_ = other.size_;
    }
  }
  Queue(Queue&& other) noexcept { swap(other); }
  Queue& operator=(const Queue& other) {
    if (this != &other) {
      Queue duplicate(other);
      swap(duplicate);
    }
    return *this;
  }
  Queue& operator=(Queue&& other) noexcept {
    if (this != &other) {
      Queue moved(std::move(other));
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
      data_[(head_ + size_) % capacity_] = saved;
    } else {
      data_[(head_ + size_) % capacity_] = value;
    }
    ++size_;
  }
  const T& front() const {
    check_not_empty();
    return data_[head_];
  }
  void pop() {
    check_not_empty();
    head_ = (head_ + 1) % capacity_;
    --size_;
    if (empty()) head_ = 0;
  }

 private:
  void check_not_empty() const {
    if (empty()) throw std::out_of_range("Queue is empty");
  }
  void grow() {
    if (capacity_ > static_cast<std::size_t>(-1) / 2 / sizeof(T)) {
      throw std::length_error("Queue is too large");
    }
    std::size_t capacity = capacity_ ? capacity_ * 2 : 4;
    std::unique_ptr<T[]> data(new T[capacity]);
    for (std::size_t i = 0; i < size_; ++i) {
      data[i] = data_[(head_ + i) % capacity_];
    }
    data_.swap(data);
    capacity_ = capacity;
    head_ = 0;
  }
  void swap(Queue& other) noexcept {
    data_.swap(other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(head_, other.head_);
  }
  std::unique_ptr<T[]> data_;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
  std::size_t head_ = 0;
};

#endif  // LIB_STRUCTURES_QUEUE_H_
