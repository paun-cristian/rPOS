#pragma once

#include "produs.hpp"
#include "commandExceptions.hpp"

class Comanda {
	Produs* produs{nullptr};
	size_t cantitate{0};
	std::string observatii;

	public:
		Comanda() = default;
		Comanda(Produs* produs_primit, size_t cantitate_primita,
			const std::string& observatii_primite);
		~Comanda() = default;
		double pret_comanda() const;\
		friend std::ostream& operator<<(std::ostream& os, const Comanda& comanda);
		
};
