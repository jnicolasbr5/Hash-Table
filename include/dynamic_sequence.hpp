#pragma once 

#include <vector>
#include "sequence.hpp"

template <class Key>
class dynamicSequence: public Sequence<Key> {
	private:
		std::vector<Key> arreglo_;
		
	public:
		dynamicSequence(unsigned size) {
			arreglo_.reserve(size);
		}

		bool search(const Key& k) const override {
			for (unsigned i = 0; i < arreglo_.size(); i++) {
				if (arreglo_[i] == k) return true;
			}
			return false;
		}

		bool insert(const Key& k) override {
			if (search(k)) return true;
			arreglo_.push_back(k);
			return true;
		}

};