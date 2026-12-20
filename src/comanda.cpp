#include "comanda.hpp"
#include <utility>

Comanda::Comanda(std::shared_ptr<const Produs> produs_primit, std::size_t cantitate_primita,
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

std::int64_t Comanda::pret_comanda() const {
	if (produs == nullptr) {
		throw ComandaException("Produsul nu poate fi null");
	}
	if (cantitate <= 0) {
		throw ComandaException("Cantitatea trebuie sa fie mai mare decat 0");
	}

	return produs->get_pret() * static_cast<std::int64_t>(cantitate);
}

std::shared_ptr<const Produs> Comanda::get_produs() const {
	return produs;
}

std::ostream& operator<<(std::ostream& os, const Comanda& comanda) {
	if (!comanda.produs) {
		throw ComandaException("Produsul nu poate fi null");
	}

	os << "Produs: " << comanda.produs->get_pret() << ", Cantitate: " << comanda.cantitate
		<< ", Observatii: " << comanda.observatii;

	return os;
}

void Comanda::list_comanda() const {
	if (!produs) {
		throw ComandaException("Produsul nu poate fi null");
	}

	std::cout << "\nProdus: " << produs->get_nume()
			  << ", Cantitate: " << cantitate
			  << ", Observatii: " << observatii
			  << ", Pret total: " << pret_comanda() / 100.0
			  << "\n";
}

void Comanda::send_receipts() const {
	if (!produs) {
		throw ComandaException("Produsul nu poate fi null");
	}

	BonBar bon_bar({produs});
	BonBucatarie bon_bucatarie({produs});

	
}