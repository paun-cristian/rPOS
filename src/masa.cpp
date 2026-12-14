#include "masa.hpp"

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
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa, nu se pot adauga comenzi");
	}
	comenzi.push_back(comanda);
	total_plata += comanda.pret_comanda();
}

void