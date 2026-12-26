#pragma once

#include "masaExceptions.hpp"
#include "comanda.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <cstdio>
#include <iostream>

#define NUMAR_MESE 128

enum class StareMasa {
	inchisa,
	deschisa,
};

class Masa {
	size_t id{0};
	StareMasa stare{StareMasa::inchisa};
	std::vector<Comanda> comenzi_trimise;
	std::optional<Comanda> comanda_curenta;
	std::size_t urmatorul_id_comanda{1};
	bool nota_emisa{false};

	public:
		Masa() = default;
		~Masa() = default;
		void deschide(size_t id);
		void inchide();
		size_t adauga_produs(std::shared_ptr<const Produs> produs, std::size_t cantitate,
			const std::string& observatii);
		const Comanda& trimite_comanda();
		size_t get_id() const;
		std::int64_t get_total_plata() const;
		bool is_deschisa() const { return stare == StareMasa::deschisa; };
		bool payment_available() const { return !comanda_curenta && !comenzi_trimise.empty() && !nota_emisa; };
		void verifica_emitere_nota() const;
		void marcheaza_nota_emisa() { nota_emisa = true; };
		bool is_nota_emisa() const { return nota_emisa; };
		const std::vector<Comanda>& get_comenzi_trimise() const { return comenzi_trimise; };
		std::optional<Comanda> get_comanda_curenta() const { return comanda_curenta; };
		void show_masa(std::ostream& out) const;
};
