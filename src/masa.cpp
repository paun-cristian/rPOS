#include "masa.hpp"
#include <cstdio>
#include <iostream>

void Masa::deschide(size_t id) {
	if (stare == StareMasa::deschisa) {
		throw MasaException("Masa este deja deschisa");
	}
	if (id >= NUMAR_MESE || id == 0) {
		throw MasaException("Id-ul mesei nu este valid");
	}
	this->id = id;
	stare = StareMasa::deschisa;
}

void Masa::inchide() {
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este deja inchisa");
	}
	this->stare = StareMasa::inchisa;
}

void Masa::adauga_produs(std::shared_ptr<const Produs> produs, std::size_t cantitate,
	const std::string& observatii)
{
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa, nu se pot adauga comenzi");
	}
	if (comanda_curenta) {
		comanda_curenta->adauga(std::move(produs), cantitate, observatii);
		return;
	}

	Comanda comanda_noua{urmatorul_id_comanda};
	comanda_noua.adauga(std::move(produs), cantitate, observatii);
	comanda_curenta = std::move(comanda_noua);
	++urmatorul_id_comanda;
}

size_t Masa::get_id() const {
	return id;
}

std::int64_t Masa::get_total_plata() const {
	std::int64_t total = 0;
	for (const auto& comanda : comenzi_trimise) {
		total += comanda.total();
	}
	if (comanda_curenta) {
		total += comanda_curenta->total();
	}
	return total;
}

void Masa::show_masa() const {
	std::cout << "Stare: " << (stare == StareMasa::deschisa ? "Deschisa" : "Inchisa") << "\n";

	Comanda comanda = comanda_curenta.value_or(Comanda{0});

	if (comanda.empty() && comenzi_trimise.empty()) {
		std::cout << "Masa nu are comenzi\n";
		return;
	}
	if (comanda.empty()) {
		comanda = comenzi_trimise.back();
		comanda.list_comanda();
		return;
	}

	comanda.list_comanda();
	comanda_curenta->list_comanda();
	std::cout << "Total masa: " << get_total_plata() / 100.0 << "\n";
}

const Comanda& Masa::trimite_comanda() {
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa, nu se poate trimite comanda");
	}
	if (!comanda_curenta) {
		throw MasaException("Nu exista comanda curenta pentru a fi trimisa");
	}
	comanda_curenta->trimite();
	comenzi_trimise.push_back(std::move(*comanda_curenta));
	comanda_curenta.reset();
	return comenzi_trimise.back();
}