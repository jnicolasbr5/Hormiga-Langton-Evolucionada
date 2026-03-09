#include "tape_periodic.hpp"

bool TapePeriodic::posicion_correcta(Ant *ant) {
	Coordenada posicion = ant->get_posicion();
	bool modificado = false;

	if (posicion.x < 0) {
		posicion.x = get_size() - 1;
		modificado = true;
	}

	if (posicion.x >= get_size()) {
		posicion.x = 0;
		modificado = true;
	}

	if (posicion.y < 0) {
		posicion.y = get_col() - 1;
		modificado = true;
	}

	if (posicion.y >= get_col()) {
		posicion.y = 0;
		modificado = true;
	}
	 
 	if (modificado) {
		ant->set_posicion(posicion);
		std::println("Hormiga reaparece en ({}, {})", posicion.x, posicion.y);
	}
	return true;
}
