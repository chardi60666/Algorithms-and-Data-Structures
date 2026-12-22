// Copyright 2026 ADS student project
#ifndef LIB_DSU_DSU_H_
#define LIB_DSU_DSU_H_

#include <cstddef>

class DSU {
 public:
  explicit DSU(std::size_t size);
  ~DSU();
  DSU(const DSU&) = delete;
  DSU& operator=(const DSU&) = delete;

  std::size_t find(std::size_t element);
  void unite(std::size_t first, std::size_t second);

 private:
  std::size_t find_root(std::size_t index);
  void check_element(std::size_t element) const;

  std::size_t* _parent;
  std::size_t _size;
  std::size_t* _rank;
};

#endif  // LIB_DSU_DSU_H_
