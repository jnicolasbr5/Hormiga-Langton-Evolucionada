#include "ant_h_ddii.hpp"

void Ant_H_DDII::elegir_giro(Colours color) {
	switch (color) {
	case Colours::Blanco:
		girar_der();
		break;
	case Colours::Negro:
		girar_der();
		break;
	case Colours::Rojo:
		girar_izq();
		break;
	case Colours::Amarillo:
		girar_izq();
		break;
	default:
		break;
	}
}


// PRACTICA 3
void Ant_H_DDII::aumentar_vida(Colours color) {
	lifetime_ += color_to_number(color);
}