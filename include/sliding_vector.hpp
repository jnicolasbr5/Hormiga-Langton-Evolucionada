#include <vector>

template <typename T>
class SlidingVector {
  private: 
    std::vector<T> vec_;

  public:
  SlidingVector(int i, int j);

  // Operaciones
  void insert(T data);
  void push_back(T data);


  // Sobrecarga
  T operator[]();
};