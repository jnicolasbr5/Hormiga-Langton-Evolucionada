#pragma once 

#include "ant.hpp"

class Ant_H_IDID: public Ant {
	public:
		using Ant::Ant;

		void elegir_giro(Colours color) override;
		std::string get_tipo() override {return "H-IDID";}

		// PRACTICA 3
		void aumentar_vida(Colours color) override;

	private:
		int lifetime_;
};