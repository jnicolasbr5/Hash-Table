#pragma once 

#include "sequence.hpp"
#include "dynamic_sequence.hpp"
#include "static_sequence.hpp"
#include "dispersion_function.hpp"
#include "exploration_function.hpp"

template<class Key, class Container=staticSequence<Key>>
class HashTable: public Sequence<Key> {	
	private:
		unsigned tableSize_;
		std::vector<Container*> tabla_;
		DispersionFunction<Key>* fd_;
		ExplorationFunction<Key>* fe_;
		unsigned blockSize_;

	public:
		HashTable(unsigned size, DispersionFunction<Key>* fd, ExplorationFunction<Key>* fe = nullptr, unsigned bsize = 1) 
			: tableSize_(size), fd_(fd), fe_(fe), blockSize_(bsize) {
			tabla_.resize(size);
			for (unsigned i = 0; i < size; i++) {
				tabla_[i] = new Container(blockSize_);
			}
		} 

		bool search(const Key& k) const override {
			unsigned i = 0;
			unsigned base = (*fd_)(k);

			while (i < tableSize_) {
				unsigned exp = (fe_ == nullptr) ? 0 : (*fe_)(k, i);
				unsigned indice = (base + exp) % tableSize_;

				if (tabla_[indice]->search(k)) {
					return true;
				}

				if (fe_ == nullptr) break;

				i++;
			}
			return false;
		}

		bool insert(const Key& k) override {
			if (search(k)) return true;

			unsigned i = 0;
			unsigned base = (*fd_)(k);

			while (i < tableSize_) {
				unsigned exp = (fe_ == nullptr) ? 0 : (*fe_)(k, i);
				unsigned indice = (base + exp) % tableSize_;

				if (tabla_[indice]->insert(k)) {
					return true;
				}

				if (fe_ == nullptr) break;

				i++;								
			}
			return false;
		}
		
		~HashTable() {
			for (auto seq : tabla_) {
				delete seq;
			}
		}
};

template<class Key> 
class HashTable<Key, dynamicSequence<Key>>: public Sequence<Key>  {
	private:
		unsigned tableSize_;
		std::vector<dynamicSequence<Key>*> tabla_;
		DispersionFunction<Key>* df_;

	public:
		HashTable(unsigned size, DispersionFunction<Key>* df) : tableSize_(size), df_(df) {
			tabla_.resize(size);
			for (int i = 0; i < size; i++) {
				tabla_[i] = new dynamicSequence<Key>(0);
			}
		}

		bool search(const Key& k) const override {
			unsigned indice = (*df_)(k) % tableSize_;
			return tabla_[indice]->search(k);
		}

		bool insert(const Key& k) override {
			if (search(k)) return true;
			unsigned indice = (*df_)(k) % tableSize_;
			return tabla_[indice]->insert(k);
		}

		~HashTable() {
			for (auto seq : tabla_) {
				delete seq;
			}
		}
};