#include <math>
#include "sliding_vector.hpp"

template <typename T>
SlidingVector<T>::SlidingVector(int i, int j) {
  unsigned size = std::fabs(i + j);
  vec_.resize(size);
}

template <typename T>
void SlidingVector<T>::insert(T data) {
  
}

template <typename T>
void SlidingVector<T>::push_back(T data) {
  vec_.push_back(T);
}