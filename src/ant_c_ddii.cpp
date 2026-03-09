#include "ant_c_ddii.hpp"

void Ant_C_DDII::elegir_giro(Colours color) {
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
Ant_C_DDII::Ant_C_DDII(Coordenada coordenada, Orientation orientacion)
	  : Ant(coordenada, orientacion), voracity_(0.3) {}


void Ant_C_DDII::avanzar() {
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