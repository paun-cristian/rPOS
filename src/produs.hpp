#include <string>

enum class CategorieProdus {
	starter,
	main,
	dessert,
	drink,
};



class Produs {
	size_t id{0};
	std::string nume;
	CategorieProdus categorie{CategorieProdus::starter};
	double pret{0};
	bool disponibilitate{false};

	public:
		Produs() = default;
		~Produs() = default;
		double get_pret() const { return pret; };
};
