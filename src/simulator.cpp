#include <iostream>
#include <print>
#include <sstream>
#include <algorithm>
#include "tape.hpp"
#include "simulator.hpp"
#include "ant_c_ddii.hpp"
#include "ant_h_ddii.hpp"
#include "ant_c_idid.hpp"
#include "ant_h_idid.hpp"
#include "tape_periodic.hpp"
#include "tape_reflective.hpp"
#include "tape_sliding.hpp"

Fichero leerFichero(std::ifstream& datos) {
	Fichero file;

	// Línea 1: Tamaño de la cinta y numero de colores
	std::string linea;
	std::getline(datos, linea);
	std::stringstream ss(linea);
	int num_filas, num_columnas;
	unsigned num_colors;
	char tipo_cinta;
	cinta_colores cinta_entrada;
	ss >> num_filas;
	ss >> num_columnas;
	ss >> num_colors;
	ss >> tipo_cinta;

	// Inicializo las cintas
	if (tipo_cinta == 'S') {
		int arreglo = num_columnas - num_filas + 1;
		for (int i = 0; i < arreglo; i++) {
		  std::vector<Colours> fila(arreglo, Colours::Blanco);
		  cinta_entrada.push_back(fila);		
		}
	} else {
		for (int i = 0; i < num_filas; i++) {
			std::vector<Colours> fila(num_columnas, Colours::Blanco);
			cinta_entrada.push_back(fila);
		}
	}

	// Línea 2: Posición inicial y orientación de la hormiga
	std::getline(datos, linea);
	std::stringstream ss2(linea);
	std::string tipo;
	unsigned direccion;
	Coordenada punto;
	Orientation orientacion;
	while (ss2 >> tipo >> punto.x >> punto.y >> direccion) {
		// std::println("DEBUG: {} {} {} {}\n{}", tipo, punto.x, punto.y, direccion, linea);
		orientacion = num_to_orientacion(direccion);
		if (tipo == "H-DDII") {
			Ant_H_DDII *hormiga = new Ant_H_DDII(punto, orientacion);
			file.vec_hormiga.push_back(hormiga);
		} else if (tipo == "H-IDID") {
			Ant_H_IDID *hormiga = new Ant_H_IDID(punto, orientacion);
			file.vec_hormiga.push_back(hormiga);
		}	else if (tipo == "C-DDII") {
			Ant_C_DDII *hormiga = new Ant_C_DDII(punto, orientacion);
			file.vec_hormiga.push_back(hormiga);
		}	else if (tipo == "C-IDID") {
			Ant_C_IDID *hormiga = new Ant_C_IDID(punto, orientacion);
			file.vec_hormiga.push_back(hormiga);
		}
		ss2.ignore(2, ';'); // Ignoro el punto y coma y el siguiente espacio
	}

	// Línea 3...n: Posiciones de las celdas negras
	int x, y, color;	
	while(std::getline(datos, linea)) {
		if (linea.empty()) break;
		std::stringstream ss(linea);
		ss >> x >> y >> color;
		if (tipo_cinta == 'S') {
			int real_x = x - num_filas;
			int real_y = y - num_filas;
		
			cinta_entrada[real_x][real_y] = number_to_color(color);
		} else {
			cinta_entrada[x][y] = number_to_color(color);
		}
	}

	if (tipo_cinta == 'C') {
		file.cinta = new Tape(num_filas, num_columnas, num_colors, cinta_entrada);
		std::println("Se ha creado un objeto Tape");
	}	else if (tipo_cinta == 'P') {
		file.cinta = new TapePeriodic(num_filas, num_columnas, num_colors, cinta_entrada);
		std::println("Se ha creado un objeto TapePeriodic");
	}	else if(tipo_cinta == 'R') {
		file.cinta = new TapeReflective(num_filas, num_columnas, num_colors, cinta_entrada);
		std::println("Se ha creado un objeto TapeReflective");
	}	else if(tipo_cinta == 'S') {
		file.cinta = new TapeSliding(num_filas, num_columnas, num_colors, cinta_entrada);
		std::println("Se ha creado un objeto TapeSliding");
	}

	return file;
}


Simulator::Simulator(const Fichero& datos) : 
				cinta_(datos.cinta), 
				hormigas_(datos.vec_hormiga),
				count_(0) {}


Simulator::~Simulator() {
	for (auto ant : hormigas_) {
		delete ant;
	}
	hormigas_.clear();
}


void Simulator::run() {
	visualizacion();

	// Simulacion de las hormigas
	while (true) {
		// Paso a paso
		std::print("\nContinuar simulación o finalizar[P, F]: ");
		char c;
		std::cin >> c;
		if (c == 'F') break;

		// Ejecuta los movimientos de las hormigas
		movimiento();

		interaccion();

		// Decrementar vida por cada paso
		actualizar_vida();
	
		// Si la hormiga se queda sin vida, se elimina
		comprobar_vida();
		
		++count_;
		
		// Comprueba que la celda esté en la cinta
		if (!posiciones_correctas()) return;
		
		// Visualización
		visualizacion();

	}
}

void Simulator::visualizacion() {
	// Informacion de la simulacion
	std::println("\nNº de pasos ejecutados: {}", count_);
	cinta_->mostrar_cinta(get_hormigas());
	
	// Informacion de cada hormiga
	for (auto ant : hormigas_) {
		Coordenada posicion = ant->get_posicion();
		std::println("{}: ({}, {}) {}", ant->get_tipo(), posicion.x, posicion.y, ant->get_lifetime());
	}
}

bool Simulator::posiciones_correctas() {
	for (auto ant : hormigas_) {
		// Comprueba que la celda esté en la cinta
		if (!cinta_->posicion_correcta(ant)) {
			std::println("La hormiga {} ha salido de la cinta.", ant->get_tipo());
			return false;
		}
	}
	return true;
}

void Simulator::movimiento() {
	for (auto ant : hormigas_) {
		Coordenada posicion = ant->get_posicion();
	
		// Modifico el color de la celda
		cinta_->modificar_celda(posicion.x, posicion.y);

		// Girar
	
		Colours color = cinta_->consultar_celda(posicion.x, posicion.y);
		ant->elegir_giro(color);

		// Aumenta vida si es herbívora 
		ant->aumentar_vida(color);

		// Avanza
		ant->avanzar();
	}
}

void Simulator::interaccion() {
	// Compruebo que esten en la misma celda
	if (comparten_celda()) {
		float v0 = hormigas_[0]->get_voracity();
		float v1 = hormigas_[1]->get_voracity();

		// Si la hormiga 0 es carnivora
		if (v0 > 0.0) {
			// Hormiga hervibora pierde
			int vida = hormigas_[1]->get_lifetime() * v0;
			hormigas_[1]->set_lifetime(hormigas_[1]->get_lifetime() * (1 - v0));

			// Carnivora gana vida
			hormigas_[0]->set_lifetime(hormigas_[0]->get_lifetime() + vida);

			std::println("Ant {} ataca a Ant {} y le quita {} de vida.", 
				hormigas_[0]->get_tipo(), hormigas_[1]->get_tipo(), vida);
		}

		// Si la hormiga 1 es carnivora
		if (v1 > 0.0) {
			// Hormiga hervibora pierde
			int vida = hormigas_[1]->get_lifetime() * v1;
			hormigas_[0]->set_lifetime(hormigas_[0]->get_lifetime() * (1 - v1));
			
			// Carnivora gana vida
			hormigas_[1]->set_lifetime(hormigas_[1]->get_lifetime() + vida);

			std::println("Ant {} ataca a Ant {} y le quita {} de vida.", 
				hormigas_[1]->get_tipo(), hormigas_[0]->get_tipo(), vida);
		} 
	}
	
}

void Simulator::actualizar_vida() {
	for (auto ant : hormigas_) {
		ant->decrementar_vida();
	}
}

void Simulator::comprobar_vida() {
	for (auto it = hormigas_.begin(); it != hormigas_.end(); ) {
    if ((*it)->get_lifetime() <= 0) {
      std::println("La hormiga {} ha muerto.", (*it)->get_tipo());
      delete *it; 
      it = hormigas_.erase(it); // erase nos da el siguiente elemento válido
    } else {
      ++it; // Solo avanzamos si no borramos
    }
  }
}

bool Simulator::comparten_celda() {
	Coordenada hormiga1 = hormigas_[0]->get_posicion();
	Coordenada hormiga2 = hormigas_[1]->get_posicion();
	if (hormiga1.x == hormiga2.x && hormiga1.y == hormiga2.y) {
		return true;
	}
	return false;
}


void Simulator::guardar_estado() {
	std::print("\n¿Desea salvar el estado de la simulación en un fichero?[S, N] -> ");
	char decision;
	std::cin >> decision;
	if (decision != 'S') {
		std::println("\n-----PROGRAMA FINALIZADO-----");
		return;
	}
	std::ofstream file("output.txt");
	file << *this;
	std::println("\nDatos enviados a 'output.txt'.");
	std::println("-----PROGRAMA FINALIZADO-----");
}

std::ostream& operator<<(std::ostream& os, const Simulator& sim) {
	auto cinta = sim.get_tape();
	auto hormigas = sim.get_hormigas();
	// Línea 1: cinta
	os << cinta->get_size() << " " << cinta->get_col() << " " << cinta->get_num_colors() << std::endl;
	
	// Línea 2: hormigas
	for (auto ant : hormigas) {
		Coordenada pos = ant->get_posicion();
		Orientation orientacion = ant->get_orientacion();
		os << ant->get_tipo() << " " << pos.x << " " << pos.y << " " << orientacion_to_num(orientacion);
		os << " ; ";
	}
	os << std::endl;

	// Línea 3: Posición celdas no blancas
	for (unsigned i = 0; i < cinta->get_size(); i++) {
		for (unsigned j = 0; j < cinta->get_col(); j++) {
			Colours color = cinta->consultar_celda(i, j);
			if (color != Colours::Blanco) {
				os << i << " " << j << " " << color_to_number(color) << std::endl;
			}
		}
	}
	return os;
}