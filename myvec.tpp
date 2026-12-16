// MiniVector
#pragma once
#include "7.4-minivec.hpp"
#include <cstddef>
#include <memory>

template <typename T>
my::vector<T>::vector(std::size_t n)
    : m_count{0}, m_capacity{n}, m_data{m_allocator.allocate(n)} {
}

template <typename T>
my::vector<T>::vector(std::size_t n, const T& fill)
    : m_count{n}, m_capacity{n}, m_data{m_allocator.allocate(n)} {
  std::uninitialized_fill_n(m_data, n, fill);
}

template <typename T>
my::vector<T>::vector(std::initializer_list<T> l)
    : m_count{l.size()}, m_capacity{l.size()} {
  std::uninitialized_copy(l.begin(), l.end(), m_data);
}

// copy constructor
template <typename T>
my::vector<T>::vector(const vector& v)
    : m_allocator{v.m_allocator}, m_count{v.m_count}, m_capacity{v.m_capacity},
      m_data{m_allocator.allocate(v.size())} {
  std::uninitialized_copy(v.begin(), v.end(), m_data);
}

// copy assignment
template <typename T>
auto my::vector<T>::operator=(const my::vector<T>& v) -> vector& {
}

// move constructor
template <typename T>
my::vector<T>::vector(vector&& v) noexcept {
}

// move assignment
template <typename T>
auto my::vector<T>::operator=(my::vector<T>&& v) noexcept -> vector& {
}

template <typename T>
my::vector<T>::~vector() {
}

template <typename T>
std::size_t my::vector<T>::size() const {
  return m_count;
}

template <typename T>
const T* my::vector<T>::begin() const {
  return m_data;
}

template <typename T>
const T* my::vector<T>::end() const {
  return m_data + m_count;
}

template <typename T>
T* my::vector<T>::begin() {
  return m_data;
}

template <typename T>
T* my::vector<T>::end() {
  return m_data + m_count;
}

template <typename T>
void my::vector<T>::push_back(const T& value) {
  if (m_count >= m_capacity)
    grow();

  m_data[m_count++] = value;
}

template <typename T>
T& my::vector<T>::pop_back() {
  return m_data[--m_count];
}

template <typename T>
void my::vector<T>::grow() {
  std::size_t new_capacity = (m_capacity == 0) ? 1 : m_capacity * 2;
  T* new_data = m_allocator.allocate(new_capacity);
  std::uninitialized_move(begin(), end(), new_data);

  for (T& item : *this)
    std::allocator_traits<std::allocator<T>>::destroy(m_allocator, &item);
  m_allocator.deallocate(m_data, m_capacity);

  m_capacity = new_capacity;
  m_data = new_data;
}
