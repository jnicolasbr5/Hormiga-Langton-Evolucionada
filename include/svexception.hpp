#pragma once

#include <exception>

class SVException: public std::exception {
  public:
    const char* what() const noexcept override;
};
