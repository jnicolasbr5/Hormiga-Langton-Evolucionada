#include <iostream>
#include "svexception.hpp"

const char* SVException::what() const noexcept {
  return "SVException: Error de rango.\n";
}