#pragma once 

#include <random>
#include "dispersion_function.hpp"

template <class Key>
class RandomFunction: public DispersionFunction<Key> {
	private:
		unsigned table_size_;

	public:
		RandomFunction(unsigned size) : table_size_(size) {}

		unsigned operator()(const Key& k) const override {
			unsigned valor = static_cast<unsigned>(k);
			srand(valor);
			return rand() % table_size_;
		}
		
};