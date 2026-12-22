#pragma once

#include "pozitie_comanda.hpp"
#include "comandaExceptions.hpp"
#include "format_price.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

class Comanda {
	std::size_t id{0};
	std::vector<PozitieComanda> pozitii;
	bool trimisa{false};

	public:
		explicit Comanda(std::size_t id_primit) : id(id_primit) {};
		void adauga(std::shared_ptr<const Produs> produs, std::size_t cantitate,
			const std::string& observatii);
		void trimite();
		std::int64_t total() const;
		std::size_t get_id() const { return id; };
		bool is_trimisa() const { return trimisa; };
		bool empty() const { return pozitii.empty(); };
		const std::vector<PozitieComanda>& get_pozitii() const { return pozitii; };
		void list_comanda(std::ostream& out) const {
			out << "Comanda " << id << " ("
				<< (trimisa ? "trimisa" : "netrimisa") << ")\n";
			for (const auto& pozitie : pozitii) {
				pozitie.list_comanda(out);
			}
			out << "Total comanda " << id << ": " << format_price(total()) << "\n";
		};
};
