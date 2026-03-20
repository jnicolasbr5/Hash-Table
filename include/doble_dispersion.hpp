#pragma once 

#include "dispersion_function.hpp"
#include "exploration_function.hpp"

template <class Key>
class DobleDispersion: public ExplorationFunction<Key> {
	private:
		DispersionFunction<Key>* funcion_;

	public:
		DobleDispersion(DispersionFunction<Key>* func) : funcion_(func) {} 

		unsigned operator()(const Key& k, unsigned i) const override {
			return (*funcion_)(k) * i;
		}

};