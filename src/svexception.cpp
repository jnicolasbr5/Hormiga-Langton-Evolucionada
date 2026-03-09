#include <iostream>
#include "svexception.hpp"


void SVException::exception_der() {
  std::cerr << "LA " << std::endl;
}

void SVException::exception_izq() {
  std::cerr << "" << std::endl;
}