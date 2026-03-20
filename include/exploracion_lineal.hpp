#pragma once 

#include "exploration_function.hpp"

template <class Key>
class ExploracionLineal: public ExplorationFunction<Key> {
	public:
		unsigned operator()(const Key& k, unsigned i) const override {
			return i;
		}

};