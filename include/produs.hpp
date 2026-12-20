#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

enum class CategorieProdus {
	starter,
	main,
	dessert,
	drink,
};

class Produs {
	std::size_t id{0};
	std::string nume;
	CategorieProdus categorie{CategorieProdus::starter};
	std::int64_t pret{0};
	bool disponibilitate{false};

	public:
		Produs() = default;
		Produs(std::size_t id_primit, const std::string& nume_primit,
			CategorieProdus categorie_primit, std::int64_t pret_primit,
			bool disponibilitate_primit)
			: id(id_primit), nume(nume_primit), categorie(categorie_primit),
				pret(pret_primit), disponibilitate(disponibilitate_primit) {};
		~Produs() = default;
		static CategorieProdus string_to_categorie(const std::string& categorie_str);
		std::size_t get_id() const { return id; };
		const std::string& get_nume() const { return nume; };
		std::int64_t get_pret() const { return pret; };
		CategorieProdus get_categorie() const { return categorie; };
		std::string get_categorie_str() const;
		bool is_disponibil() const { return disponibilitate; };
};
