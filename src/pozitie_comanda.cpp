#include "pozitie_comanda.hpp"
#include "format_price.hpp"
#include <iostream>
#include <utility>

PozitieComanda::PozitieComanda(std::shared_ptr<const Produs> produs_primit, std::size_t cantitate_primita,
			const std::string& observatii_primite)
{
	if (!produs_primit) {
		throw ComandaException("Produsul nu poate fi null");
	}
	if (cantitate_primita <= 0) {
		throw ComandaException("Cantitatea trebuie sa fie mai mare decat 0");
	}
	produs = std::move(produs_primit);
	cantitate = cantitate_primita;
	observatii = observatii_primite;
}

std::int64_t PozitieComanda::total() const {
	if (produs == nullptr) {
		throw ComandaException("Produsul nu poate fi null");
	}
	if (cantitate <= 0) {
		throw ComandaException("Cantitatea trebuie sa fie mai mare decat 0");
	}

	return produs->get_pret() * static_cast<std::int64_t>(cantitate);
}

bool PozitieComanda::same_as(const std::shared_ptr<const Produs>& p, const std::string& obs) const {
	return produs == p && observatii == obs;
}

void PozitieComanda::adauga_cantitate(std::size_t n) {
	if (n == 0) {
		throw ComandaException("Cantitatea trebuie sa fie mai mare decat 0");
	}
	cantitate += n;
}

std::shared_ptr<const Produs> PozitieComanda::get_produs() const {
	return produs;
}

std::ostream& operator<<(std::ostream& os, const PozitieComanda& pozitie) {
	if (!pozitie.produs) {
		throw ComandaException("Produsul nu poate fi null");
	}

	os << "Produs: " << pozitie.produs->get_pret() << ", Cantitate: " << pozitie.cantitate
		<< ", Observatii: " << pozitie.observatii;

	return os;
}

void PozitieComanda::list_comanda(std::ostream& out) const {
	if (!produs) {
		throw ComandaException("Produsul nu poate fi null");
	}

	out << "Produs: " << produs->get_nume()
		<< ", Cantitate: " << cantitate
		<< ", Observatii: " << observatii
		<< ", Pret total: " << format_price(total())
		<< "\n";
}
