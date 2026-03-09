#include <cmath>
#include "sliding_vector.hpp"
#include "svexception.hpp"

template <typename T>
SlidingVector<T>::SlidingVector(int i, int j) : index_min_(i), index_max_(j) {
  capacity_ = std::fabs(i) + std::fabs(j) + 1;
  vec_.resize(capacity_, 0);
}

template <typename T>
void SlidingVector<T>::insert(T data) {
  if (vec_.size() == capacity_) {
    ++capacity_;
    
  }
  vec_.insert(vec_.begin(), data);
}

template <typename T>
void SlidingVector<T>::push_back(T data) {
  if (vec_.size() == capacity_) {
    ++capacity_;
    vec_.resize(capacity_);
  } 
  vec_.push_back(T);
}

template <typename T>
T& SlidingVector<T>::operator[](int index) {
  int indice = index - index_min_;
  if (indice >= 0 && indice < size_) {
    return vec_[index - index_min_];
  } else {
    
  }
}
