#pragma once 

#include "dispersion_function.hpp"

template <class Key>
class ModuloFunction: public DispersionFunction<Key> {
	private:
		unsigned table_size_;

	public:
		ModuloFunction(unsigned size) : table_size_(size) {}

		unsigned operator()(const Key& k) const override {
			return static_cast<unsigned>(k) % table_size_;
		}

};