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
		Produs(size_t id_primit, const std::string& nume_primit,
			CategorieProdus categorie_primit, double pret_primit,
			bool disponibilitate_primit)
			: id(id_primit), nume(nume_primit), categorie(categorie_primit),
				pret(pret_primit), disponibilitate(disponibilitate_primit) {};
		~Produs() = default;
		double get_pret() const { return pret; };
};
