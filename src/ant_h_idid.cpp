#include "ant_h_idid.hpp"

void Ant_H_IDID::elegir_giro(Colours color) {
	switch (color) {
	case Colours::Blanco:
		girar_izq();
		break;
	case Colours::Negro:
		girar_der();
		break;
	case Colours::Rojo:
		girar_izq();
		break;
	case Colours::Amarillo:
		girar_der();
		break;
	default:
		break;
	}
}

// PRACTICA 3
void Ant_H_IDID::aumentar_vida(Colours color) {
	lifetime_ += color_to_number(color);
}