#include "comanda.hpp"


Comanda::Comanda(Produs* produs_primit, size_t cantitate_primita,
			const std::string& observatii_primite)
{
	if (produs_primit == nullptr) {
		throw CommandException("Produsul nu poate fi null");
	}
	if (cantitate_primita <= 0) {
		throw CommandException("Cantitatea trebuie sa fie mai mare decat 0");
	}
	produs = produs_primit;
	cantitate = cantitate_primita;
	observatii = observatii_primite;
}

Comanda::~Comanda() {
	produs = nullptr;
}

double Comanda::pret_comanda() const {
	if (produs == nullptr) {
		throw CommandException("Produsul nu poate fi null");
	}
	if (cantitate <= 0) {
		throw CommandException("Cantitatea trebuie sa fie mai mare decat 0");
	}

	return produs->get_pret() * cantitate;
}

std::ostream& operator<<(std::ostream& os, const Comanda& comanda) {
	os << "Produs: " << comanda.produs->get_pret() << ", Cantitate: " << comanda.cantitate
		<< ", Observatii: " << comanda.observatii;

	return os;
}