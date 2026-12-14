#pragma once

#include "masaExceptions.hpp"
#include "comanda.hpp"
#include <vector>

#define NUMAR_MESE 128
#define MAX_COMENZI 64

enum class StareMasa {
	inchisa,
	deschisa,
};

class Masa {
	size_t id{0};
	double total_plata{0};
	StareMasa stare{StareMasa::inchisa};
	std::vector<Comanda> comenzi = std::vector<Comanda>(MAX_COMENZI);

	public:
		Masa() = default;
		~Masa() = default;
		void deschide(size_t id);
		void inchide();
		void adauga_comanda(Comanda& comanda);
		const size_t get_id() const;
		const size_t get_total_plata() const;
		
};
