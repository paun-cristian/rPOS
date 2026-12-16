#pragma once

#include "masaExceptions.hpp"
#include "comanda.hpp"
#include <vector>

class Bon;

#define NUMAR_MESE 128

enum class StareMasa {
	inchisa,
	deschisa,
};

class Masa {
	size_t id{0};
	double total_plata{0};
	StareMasa stare{StareMasa::inchisa};
	std::vector<Comanda> comenzi_trimise;
	Comanda comanda_curenta{};
	Bon* bon{nullptr};

	public:
		Masa() = default;
		~Masa();
		void deschide(size_t id);
		void inchide();
		void adauga_comanda(Comanda& comanda);
		const size_t get_id() const;
		const size_t get_total_plata() const;
};
