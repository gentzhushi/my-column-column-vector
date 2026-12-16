// MiniVector
#pragma once
#include <cstddef>
#include <memory>

namespace my {
template <typename T>
class vector;
}

template <typename T>
class my::vector {
public:
  vector() noexcept = default;
  vector(std::size_t initial_capacity);
  vector(std::size_t initial_capacity, const T& fill);
  vector(std::initializer_list<T> list);
  vector(const vector& v);     // copy constructor
  vector(vector&& v) noexcept; // move constructor
  ~vector();

  vector& operator=(const vector& v);     // copy assignment
  vector& operator=(vector&& v) noexcept; // move assignment

  const T* begin() const;
  const T* end() const;
  T* begin();
  T* end();

  std::size_t size() const;

  void push_back(const T& value);
  T& pop_back();

private:
  void grow();

  std::allocator<T> m_allocator;
  std::size_t m_count = 0;
  std::size_t m_capacity = 0;
  T* m_data = nullptr;
};

#include "7.4-minivec.tpp"
