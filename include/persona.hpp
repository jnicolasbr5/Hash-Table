#include <iostream>
#include <string>

class persona {
	private:
		std::string clave1_;
		int clave2_;
		std::string clave3_;
		std::string nombre;
		std::string apellido1;
		std::string telefono;

	public:
		persona() : clave1_(""), clave2_(0), clave3_("") {};

		// Constructor
		persona(std::string clave1, int clave2, std::string clave3) 
			: clave1_(clave1), clave2_(clave2), clave3_(clave3) {}

		// Sobrecara de comparadores
		bool operator==(const persona& other) const {
			return (clave1_ == other.clave1_ && clave2_ == other.clave2_ && clave3_ == other.clave3_);
		}

		// Sobrecarga cambio de tipo
		operator long() const {
			long hash = 0;
			int num_primo = 33;

		// Los strings los proceso char por char
			for (char c : clave1_) {
				hash = hash * num_primo + c;
			}
			hash = hash * num_primo + clave2_;
			for (char d : clave3_) {
				hash = hash * num_primo + d;
			}
			return hash;
		}


		// Sobrecarga de entrada
		friend std::istream& operator>>(std::istream& is, persona& persona) {
			std::cout << "Clave 1 (string): ";
			is >> persona.clave1_;
			std::cout << "Clave 2 (int): ";
			is >> persona.clave2_;
			std::cout << "Clave 3 (string): ";
			is >> persona.clave3_;
			return is;
		}
};