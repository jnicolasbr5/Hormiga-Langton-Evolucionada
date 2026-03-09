#pragma once

#include <iostream>
#include <print>
#include <vector>

#include "tape.hpp"
#include "colours.hpp"

enum Orientation {
	izquierda,
	derecha,
	arriba,
	abajo
};

struct Coordenada {
	int x;
	int	y;
};

class Ant {
	public:
	// Constructor
		Ant(Coordenada coordenada, Orientation orientacion);

	// Destructor
		virtual ~Ant() {};

		// Setters y getters
		Coordenada get_posicion() const {return posicion_;}
		Orientation get_orientacion() const { return orientacion_; }
		void set_posicion(Coordenada pos) {posicion_ = pos;}
		char get_char_mov();
		

		// Métodos
		void girar_izq();
		void girar_der();
		virtual void avanzar();

		// Práctica 2
		virtual void elegir_giro(Colours color) {}
		virtual std::string get_tipo() {return "";}

		// Práctica 3
		void orientacion_opuesta();
		void decrementar_vida();
		virtual void aumentar_vida(Colours color) {}
		virtual float get_voracity() {return 0.0;}
		int get_lifetime() {return lifetime_;}
		void set_lifetime(float num) {lifetime_ = num;}

	protected:
		Coordenada posicion_;
		Orientation orientacion_;
		int lifetime_;
};

Orientation num_to_orientacion(unsigned num);
unsigned orientacion_to_num(Orientation orientacion);

std::ostream& operator<<(std::ostream& os, const Ant& hormiga);
 //((mov == ' ') ? mov : ' ') 