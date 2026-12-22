#pragma once

#include "produs.hpp"
#include "comandaExceptions.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <ostream>
#include <string>

class PozitieComanda {
	std::shared_ptr<const Produs> produs{nullptr};
	std::size_t cantitate{0};
	std::string observatii;

	public:
		PozitieComanda() = default;
		PozitieComanda(std::shared_ptr<const Produs> produs_primit, std::size_t cantitate_primita,
			const std::string& observatii_primite);
		~PozitieComanda() = default;
		void list_comanda(std::ostream& out) const;
		std::size_t get_cantitate() const { return cantitate; };
		const std::string& get_observatii() const { return observatii; };
		std::int64_t total() const;
		bool same_as(const std::shared_ptr<const Produs>& p, const std::string& obs) const;
		void adauga_cantitate(std::size_t n);
		std::shared_ptr<const Produs> get_produs() const;
		friend std::ostream& operator<<(std::ostream& os, const PozitieComanda& pozitie);
};
