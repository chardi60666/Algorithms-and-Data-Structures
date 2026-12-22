// Copyright 2026 ADS student project
#include "lib_dsu/dsu.h"

#include <memory>
#include <stdexcept>
#include <utility>

DSU::DSU(std::size_t size) : _parent(nullptr), _size(size), _rank(nullptr) {
  std::unique_ptr<std::size_t[]> parent(new std::size_t[size]);
  std::unique_ptr<std::size_t[]> rank(new std::size_t[size]{});
  for (std::size_t i = 0; i < size; ++i) {
    parent[i] = i;
  }
  _parent = parent.release();
  _rank = rank.release();
}

DSU::~DSU() {
  delete[] _parent;
  delete[] _rank;
}

void DSU::check_element(std::size_t element) const {
  if (element == 0 || element > _size) {
    throw std::out_of_range("DSU element is out of range");
  }
}

std::size_t DSU::find_root(std::size_t index) {
  if (_parent[index] != index) {
    _parent[index] = find_root(_parent[index]);
  }
  return _parent[index];
}

std::size_t DSU::find(std::size_t element) {
  check_element(element);
  return find_root(element - 1) + 1;
}

void DSU::unite(std::size_t first, std::size_t second) {
  check_element(first);
  check_element(second);
  std::size_t first_root = find_root(first - 1);
  std::size_t second_root = find_root(second - 1);
  if (first_root == second_root) {
    return;
  }
  if (_rank[first_root] > _rank[second_root]) {
    std::swap(first_root, second_root);
  }
  _parent[first_root] = second_root;
  if (_rank[first_root] == _rank[second_root]) {
    ++_rank[second_root];
  }
}
