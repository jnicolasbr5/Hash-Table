#pragma once 

#include "dispersion_function.hpp"
#include "exploration_function.hpp"

template <class Key>
class Redispersion: public ExplorationFunction<Key> {
	public:
		unsigned operator()(const Key& k, unsigned i) const override {
			unsigned valor = static_cast<unsigned>(k), desplazamiento;
			srand(valor);
			
			// i-esima llamada a rand
			for (int j = 0; j < i; j++) {
				desplazamiento = rand();
			}
			return desplazamiento;
		}

};