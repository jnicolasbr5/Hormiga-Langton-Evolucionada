#include "ant_c_idid.hpp"

void Ant_C_IDID::elegir_giro(Colours color) {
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
Ant_C_IDID::Ant_C_IDID(Coordenada coordenada, Orientation orientacion) :
	Ant(coordenada, orientacion), voracity_(0.3) {}


void Ant_C_IDID::avanzar() {
	switch (orientacion_) {
		case Orientation::arriba: // (x-1, y-1)
			posicion_.x--;
			posicion_.y--;
			break;
		case Orientation::izquierda: // (x+1 , y-1)
			posicion_.y--;
			posicion_.x++;
			break;
		case Orientation::abajo: // (x+1, y+1)
			posicion_.x++;
			posicion_.y++;
			break;
		case Orientation::derecha: // (x-1 , y+1)
			posicion_.y++;
			posicion_.x--;
			break;
		default:
			break;
	}
}