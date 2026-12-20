#pragma once

#include "masaExceptions.hpp"
#include "comanda.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

#define NUMAR_MESE 128

enum class StareMasa {
	inchisa,
	deschisa,
};

class Masa {
	size_t id{0};
	std::int64_t total_plata{0};
	StareMasa stare{StareMasa::inchisa};
	std::vector<Comanda> comenzi_trimise;
	Comanda comanda_curenta{};

	public:
		Masa() = default;
		~Masa() = default;
		void deschide(size_t id);
		void inchide();
		void adauga_comanda(Comanda& comanda);
		void trimite_comanda();
		size_t get_id() const;
		std::int64_t get_total_plata() const;
		bool is_deschisa() const { return stare == StareMasa::deschisa; };
		bool payment_available() const { return comanda_curenta.get_produs() != nullptr && comenzi_trimise.size() > 0; };
		void list_masa() const;
		void show_masa() const;
};
