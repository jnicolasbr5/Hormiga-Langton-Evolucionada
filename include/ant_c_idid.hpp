#pragma once 

#include "ant.hpp"

class Ant_C_IDID: public Ant {
	public:
		using Ant::Ant;

		void elegir_giro(Colours color) override;
		std::string get_tipo() override {return "C-IDID";}

		// PRACTICA 3
		Ant_C_IDID(Coordenada coordenada, Orientation orientacion);
		float get_voracity() override {return voracity_;}
		void avanzar() override;

	private:
		float voracity_;
};