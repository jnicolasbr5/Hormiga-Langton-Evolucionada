#include <vector>

template <typename T>
class SlidingVector {
  private: 
    std::vector<T> vec_;
    int index_min_;
    int index_max_;
    unsigned capacity_;

  public:
  SlidingVector(int i, int j);

  // Operaciones
  void insert(T data);
  void push_back(T data);


  // Sobrecarga
  T& operator[](int index);
};