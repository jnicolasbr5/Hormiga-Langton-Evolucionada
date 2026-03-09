#pragma once

#include <fstream>
#include <iostream>
#include "ant.hpp"
#include "tape.hpp"


struct Fichero {
	Tape *cinta;
	std::vector<Ant*> vec_hormiga;
};

Fichero leerFichero(std::ifstream& datos);

class Simulator {

	public:
		// Constructor
		Simulator(const Fichero& datos);
	
		// Destructor
		~Simulator();

		// Getters
		const Tape* get_tape() const {return cinta_;}
		const std::vector<Ant*>& get_hormigas() const { return hormigas_; }

		// Simulación
		void run();
		void guardar_estado();

		// P3
		void visualizacion();
		bool posiciones_correctas();
		void movimiento();
		void interaccion();
		void actualizar_vida();
		void comprobar_vida();
		bool comparten_celda();

	private: 
		Tape *cinta_;
		std::vector<Ant*> hormigas_;
		unsigned count_;
};

std::ostream& operator<<(std::ostream& os, const Simulator& sim);