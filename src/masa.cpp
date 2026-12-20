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

void Masa::adauga_comanda(Comanda& comanda) {
	if (comanda.pret_comanda() <= 0) {
		throw MasaException("Comanda e invalida");
	}
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa, nu se pot adauga comenzi");
	}
	comanda_curenta = comanda;
	total_plata += comanda.pret_comanda();
}

size_t Masa::get_id() const {
	return id;
}

std::int64_t Masa::get_total_plata() const {
	return total_plata;
}

void Masa::show_masa() const {
	std::cout << "Stare: " << (stare == StareMasa::deschisa ? "Deschisa" : "Inchisa") << "\n";

	size_t pozitie = 1;
	for (const auto& comanda : comenzi_trimise) {
		std::cout << "Pozitie: " << pozitie++ << "\n";
		comanda.list_comanda();
	}

	if (comanda_curenta.get_produs() != nullptr) {
		std::cout << "Comanda curenta: ";
		comanda_curenta.list_comanda();
	}
}

void Masa::trimite_comanda() {
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa, nu se poate trimite comanda");
	}
	if (comanda_curenta.get_produs() == nullptr) {
		throw MasaException("Nu exista comanda curenta pentru a fi trimisa");
	}
	comenzi_trimise.push_back(comanda_curenta);
	comanda_curenta.send_receipts();
	comanda_curenta = Comanda{};
}