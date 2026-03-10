#pragma once

#include "tape.hpp"
#include "sliding_vector.hpp"

typedef SlidingVector<SlidingVector<Colours>> vector_slide;

class TapeSliding: public Tape {
  private:
    vector_slide vec_;
    int minX_;
    int minY_;
    int maxY_;
    int maxX_;

  public:
    TapeSliding(int rows, int col, unsigned colours, cinta_colores celdas);
    bool posicion_correcta(Ant *ant) override;
    void modificar_celda(int i, int j) override;
		Colours consultar_celda(int i, int j) const override;
    int ajuste(int index) const {return index - minX_;}

    void mostrar_cinta(const std::vector<Ant*>& hormigas) override;
};