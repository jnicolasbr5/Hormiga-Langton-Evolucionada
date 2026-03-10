#pragma once

#include <iostream>
#include <vector>

#include "ant.hpp"
#include "colours.hpp"

class Ant; 

typedef std::vector<std::vector<Colours>> cinta_colores;

class Tape {
	public:
		// Constructor
		Tape(int size, int col, unsigned colors, cinta_colores celdas);

		// Getters y setters
		unsigned get_size() const {return cinta_.size();}
		unsigned get_col() const { return col_; }
		unsigned get_num_colors() const { return num_colors_; }

		const cinta_colores& get_cinta() const {return cinta_;}

		// Consultar celda
		virtual Colours consultar_celda(int i, int j) const;

		// Cambiar celda
		virtual void modificar_celda(int i, int j);

		// Comprobar posicion
		virtual bool posicion_correcta(Ant *hormiga);

		// Visualizacion
		virtual void mostrar_cinta(const std::vector<Ant*>& hormigas);

	private:
	// Blanco -> 0, Negro -> 1
		cinta_colores cinta_;
		int size_;
		int col_;
		unsigned num_colors_;
};

Colours number_to_color(unsigned num);

unsigned color_to_number(Colours color);
