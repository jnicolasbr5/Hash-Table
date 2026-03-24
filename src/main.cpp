#include <iostream>
#include <string>
#include <vector>

#include "dispersion_function.hpp"
#include "exploration_function.hpp"

#include "modulo.hpp"
#include "suma.hpp"
#include "pseudoaleatoria.hpp"

#include "exploracion_lineal.hpp"
#include "exploracion_cuadratica.hpp"
#include "doble_dispersion.hpp"
#include "redispersion.hpp"

#include "sequence.hpp"
#include "static_sequence.hpp"
#include "dynamic_sequence.hpp"

#include "hash_table.hpp"
#include "nif.hpp"
#include "persona.hpp"

struct Datos {
	unsigned size;
	std::string dispersion;
	std::string hash;
	unsigned block_size = 0;
	std::string exploracion = "";	
};

Datos LeerComandos(std::vector<std::string> vec) {
	Datos datos;
	for (int i = 1; i < vec.size(); i++) {
		if (vec[i] == "-ts") { 
			++i;
			datos.size = static_cast<unsigned int>(std::stoul(vec[i]));
		} else if (vec[i] == "-fd") {
			++i;
			datos.dispersion = vec[i];
		}	else if (vec[i] == "-hash") {
			++i;
			datos.hash = vec[i];
		}	else if (vec[i] == "-bs") {
			++i;
			datos.block_size = static_cast<unsigned int>(std::stoul(vec[i]));
		}	else if (vec[i] == "-fe") {
			++i;
			datos.exploracion = vec[i];
		}
	}
	return datos;
}

void MostrarOpciones() {
	std::cout << "\n---OPCIONES---" << std::endl;
	std::cout << "(0) - Finalizar programa" << std::endl;
	std::cout << "(1) - Insertar persona" << std::endl;
	std::cout << "(2) - Buscar persona" << std::endl;
	return;
}

int main(int argc, char* argv[]) {
	if (argc < 7) {
		std::cerr << "ERROR.\n";
		return 1;
	}
	std::vector<std::string> v_args(argv, argv + argc);
	Datos datos = LeerComandos(v_args);

	using Key = persona;

	// Dispersion
	DispersionFunction<Key>* df = nullptr;
	if (datos.dispersion == "mod") {
		df = new ModuloFunction<Key>(datos.size);
	}	else if (datos.dispersion == "sum") {
		df = new SumaFunction<Key>(datos.size);
	}	else if (datos.dispersion == "ran") {
		df = new RandomFunction<Key>(datos.size);
	}

	// Exploracion
	ExplorationFunction<Key>* ef = nullptr;
	if (datos.exploracion == "l") {
		ef = new ExploracionLineal<Key>;
	} else if (datos.exploracion == "c") {
		ef = new ExploracionCuadratica<Key>;
	}	else if (datos.exploracion == "d") {
		ef = new DobleDispersion<Key>(df);
	}	else if (datos.exploracion == "r") {
		ef = new Redispersion<Key>;
	}

	// Secuencia
	Sequence<Key>* tabla = nullptr;
	if (datos.hash == "open") {
		tabla = new HashTable<Key, dynamicSequence<Key>>(datos.size, df);
	} else if (datos.hash == "close") {
		tabla = new HashTable<Key, staticSequence<Key>>(datos.size, df, ef, datos.block_size);
	}

	unsigned eleccion;
	persona valor;
	while (true) {
		MostrarOpciones();
		std::cout << "Elige operacion: ";
		std::cin >> eleccion;
		if (eleccion == 0) {
			std::cout << "---PROGRAMA FINALIZADO---\n";
			break;
		}

		std::cout << "---Insertar las claves de persona---\n";
		std::cin >> valor;

		switch (eleccion) {
			case 1:
				std::cout << "Insertando la persona...\n";
				if (tabla->insert(valor)) {
					std::cout << "Persona insertada correctamente.\n";
				}	else {
					std::cout << "ERROR no se pudo insertar.\n";
				}
				break;

			case 2:
				std::cout << "Buscando la persona...\n";
				if (tabla->search(valor)) {
					std::cout << "Persona encontrada.\n";
				}	else {
					std::cout << "ERROR no se encontró.\n";
				} 
				break;
				
			default:
				std::cout << "Opcion no válida.\n";
		}
	}

	return 0;
}
