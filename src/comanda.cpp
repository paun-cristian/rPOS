#include "comanda.hpp"
#include <utility>

void Comanda::adauga(std::shared_ptr<const Produs> produs, std::size_t cantitate,
	const std::string& observatii)
{
	if (trimisa) {
		throw ComandaException("Comanda a fost deja trimisa si nu mai poate fi modificata");
	}
	if (!produs) {
		throw ComandaException("Produsul nu poate fi null");
	}
	if (!produs->is_disponibil()) {
		throw ComandaException("Produsul " + produs->get_nume() + " nu este disponibil");
	}

	for (auto& pozitie : pozitii) {
		if (pozitie.same_as(produs, observatii)) {
			pozitie.adauga_cantitate(cantitate);
			return;
		}
	}

	pozitii.emplace_back(std::move(produs), cantitate, observatii);
}

void Comanda::trimite() {
	if (trimisa) {
		throw ComandaException("Comanda a fost deja trimisa");
	}
	if (pozitii.empty()) {
		throw ComandaException("O comanda goala nu poate fi trimisa");
	}
	trimisa = true;
}

std::int64_t Comanda::total() const {
	std::int64_t suma = 0;
	for (const auto& pozitie : pozitii) {
		suma += pozitie.total();
	}
	return suma;
}
