#pragma once 

#include "ant.hpp"

class Ant_C_DDII: public Ant {
	public:
		using Ant::Ant;

		void elegir_giro(Colours color) override;
		std::string get_tipo() override {return "C-DDII";}

		// PRACTICA 3
		Ant_C_DDII(Coordenada coordenada, Orientation orientacion);
		float get_voracity() override {return voracity_;}
		void avanzar() override;
	
	private:
		float voracity_;
};