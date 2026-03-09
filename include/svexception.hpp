#include <exception>

class SVException: public std::exception {
  private: 
  SVException() = default;

  public:
  void exception_izq(); 
  void exception_der(); 
};