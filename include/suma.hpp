#pragma once 

#include "dispersion_function.hpp"

template <class Key>
class SumaFunction: public DispersionFunction<Key> {
	private:
		unsigned table_size_;

	public:
		SumaFunction(unsigned size) : table_size_(size) {}

		unsigned operator()(const Key& k) const override {
			unsigned d = 0, x = static_cast<unsigned>(k), y;

			while (x > 0) {
				y = x % 10;
				d = d + y;
				x = x / 10;
			}
			
			return d % table_size_;
		}

};