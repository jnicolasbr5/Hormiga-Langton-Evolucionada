#pragma once 

#include <iostream>
#include <vector>
#include <print>
#include "svexception.hpp"

template <typename T>
class SlidingVector {
private: 
  std::vector<T> vec_;
  int index_min_;
  int index_max_;

public:
  SlidingVector() : index_min_(0), index_max_(-1) {}
  SlidingVector(int i, int j);

  void insert(T data);
  void push_back(const T data);
  int get_size() {return vec_.size();}

  T& operator[](int index);
  const T& operator[](int index) const;
};

template <typename T>
SlidingVector<T>::SlidingVector(int i, int j) : index_min_(i), index_max_(j) {
  int capacity = j - i + 1;
  if (capacity < 0) SVException();
  vec_.resize(capacity);
}

template <typename T>
void SlidingVector<T>::insert(T data) {
  vec_.insert(vec_.begin(), data);
  index_min_--;
}

template <typename T>
void SlidingVector<T>::push_back(const T data) {
  vec_.push_back(data);
  index_max_++;
}

template <typename T>
T& SlidingVector<T>::operator[](int index) {
  int indice_real = index - index_min_;
  if (indice_real < 0 || indice_real >= static_cast<int>(vec_.size())) {
    throw SVException();
  }
  return vec_[indice_real];
}

template <typename T>
const T& SlidingVector<T>::operator[](int index) const {
  int indice_real = index - index_min_;
  if (indice_real < 0 || indice_real >= static_cast<int>(vec_.size())) {
    throw SVException();
  }
  return vec_[indice_real];
}