#pragma once

#include "produs.hpp"
#include "comandaExceptions.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <ostream>
#include <string>

class Comanda {
	std::shared_ptr<const Produs> produs{nullptr};
	std::size_t cantitate{0};
	std::string observatii;

	public:
		Comanda() = default;
		Comanda(std::shared_ptr<const Produs> produs_primit, std::size_t cantitate_primita,
			const std::string& observatii_primite);
		~Comanda() = default;
		void list_comanda() const;
		void send_receipts() const;
		std::size_t get_cantitate() const { return cantitate; };
		const std::string& get_observatii() const { return observatii; };
		std::int64_t pret_comanda() const;
		std::shared_ptr<const Produs> get_produs() const;
		friend std::ostream& operator<<(std::ostream& os, const Comanda& comanda);
};
