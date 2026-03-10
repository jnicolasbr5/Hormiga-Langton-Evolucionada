#include "tape_sliding.hpp"
#include "colors.h"
#include <print>
#include <tape.hpp>

TapeSliding::TapeSliding(int rows, int col, unsigned colours, cinta_colores celdas)
        : Tape(rows, col, colours, celdas), 
          vec_(rows, col),
          minX_(rows), maxY_(col), minY_(rows), maxX_(col) {
  int size = maxY_ - minX_ + 1;
  for (int i = minX_; i <= maxY_; i++) {
    vec_[i] = SlidingVector<Colours>(minX_, maxY_);    
    for (int j = minX_; j <= maxY_; j++) {
      int real_i = i - minX_;
      int real_j = j - minX_;
      vec_[i][j] = celdas[real_i][real_j];
    }
  }
}

bool TapeSliding::posicion_correcta(Ant *ant) {
  Coordenada posicion = ant->get_posicion();

  // Si la hormiga sale por izquierda
  if (posicion.y < minY_) {
    for (int i = minX_; i <= maxX_; i++) {
      std::println("num:{}", minX_);
      vec_[i].insert(Colours::Blanco);
    }
    minY_--;
    std::println("La cinta se extiende hacia la izquierda");
  }

  // Si la hormiga sale por la derecha
  if (posicion.y > maxY_) {
    for (int i = minX_; i <= maxX_; i++) {
      vec_[i].push_back(Colours::Blanco);
    }
    maxY_++;
    std::println("La cinta se extiende hacia la derecha");
  }

  // Si la hormiga sale por arriba
  if (posicion.x < minX_) {
    vec_.insert(SlidingVector<Colours>(minY_, maxY_));
    std::println("La cinta se extiende hacia arriba");
    minX_--;
  }

  // Si la hormiga sale por debajo
  if (posicion.x > maxX_) {
    vec_.push_back(SlidingVector<Colours>(minY_, maxY_));
    std::println("La cinta se extiende hacia abajo");
    maxX_++;
  }

  return true;
}

Colours TapeSliding::consultar_celda(int i, int j) const {
  return vec_[i][j];
}

void TapeSliding::modificar_celda(int i, int j) {
  switch (consultar_celda(i, j)) {
		case Colours::Blanco: // Blanco -> Negro
			vec_[i][j] = Colours::Negro;
			break;	
		case Colours::Negro:	// Negro -> Rojo
			vec_[i][j] = Colours::Rojo;
			break;
		case Colours::Rojo:	// Rojo -> Amarillo
			vec_[i][j] = Colours::Amarillo;
			break;
		case Colours::Amarillo: // Amarillo -> Blanco
			vec_[i][j] = Colours::Blanco;
			break;
	}
}

void TapeSliding::mostrar_cinta(const std::vector<Ant*>& hormigas) {
  std::cout << "-----VISUALIZACIÓN CINTA-----" << std::endl;
  std::println("minx {}, miny {}, maxX {}, maxY {}", minX_, minY_, maxX_, maxY_);

  std::cout << "  ";
  for (int i = minY_; i <= maxY_; i++) {
    std::cout << i;
  }
  std::cout << std::endl;

  for (int i = minX_; i <= maxX_; i++) {
    if (i < 0) {
      std::cout << i << "|";
    } else {
      std::cout << " " << i << "|";
    }

    for (int j = minY_; j <= maxY_; j++) {

      char mov = ' ';
      for (auto ant : hormigas) {
        Coordenada pos = ant->get_posicion();
        if (pos.x == i && pos.y == j) {
          mov = ant->get_char_mov();
        }
      }

      Colours celda = consultar_celda(i, j);

      if (mov != ' ') {
        switch (celda) {
          case Colours::Blanco:
            std::cout << BG_WHITE << mov << RESET;
            break;
          case Colours::Negro:
            std::cout << BG_BLACK << mov << RESET;
            break;
          case Colours::Rojo:
            std::cout << BG_RED << mov << RESET;
            break;
          case Colours::Amarillo:
            std::cout << BG_YELLOW << mov << RESET;
            break;
        }
      } else {
        switch (celda) {
          case Colours::Blanco:
            std::cout << BG_WHITE << " " << RESET;
            break;
          case Colours::Negro:
            std::cout << BG_BLACK << "1" << RESET;
            break;
          case Colours::Rojo:
            std::cout << BG_RED << "2" << RESET;
            break;
          case Colours::Amarillo:
            std::cout << BG_YELLOW << "3" << RESET;
            break;
        }
      }
    }

    std::cout << "|" << std::endl;
  }

}