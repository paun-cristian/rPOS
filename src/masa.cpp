#include "masa.hpp"

Masa::~Masa() {
	if (bon != nullptr) {
		delete bon;
	}
}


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
	comenzi_trimise.push_back(comanda);
	total_plata += comanda.pret_comanda();
	std::fprintf(stderr, "[Masa]: Comanda a fost adaugata cu succes\n");
	std::cerr << "[Masa]: Comanda: " << comanda << " a fost adaugata cu succes\n";
}

const size_t Masa::get_id() const {
	return id;
}

const size_t Masa::get_total_plata() const {
	return total_plata;
}