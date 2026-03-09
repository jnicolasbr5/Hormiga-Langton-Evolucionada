#pragma once

#include "tape.hpp"

class TapePeriodic: public Tape {
  public:
    using Tape::Tape;

    bool posicion_correcta(Ant *ant) override;
};