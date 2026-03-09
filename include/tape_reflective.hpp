#pragma once

#include "tape.hpp"

class TapeReflective: public Tape {
  public:
    using Tape::Tape;

    bool posicion_correcta(Ant *ant) override;

};