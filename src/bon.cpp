#include "bon.hpp"

#include <algorithm>

static int rang_bucatarie(CategorieProdus categorie) {
	switch (categorie) {
		case CategorieProdus::starter: return 0;
		case CategorieProdus::main: return 1;
		case CategorieProdus::dessert: return 2;
		case CategorieProdus::drink: return 3;
	}
	return 3;
}
namespace bon {
	std::vector<std::unique_ptr<const Bon>> creeaza_bonuri_comanda(const Comanda& comanda, std::size_t table_id) {
		std::vector<std::unique_ptr<const Bon>> bonuri;
	
		auto bon_bucatarie = std::make_unique<const BonBucatarie>(comanda, table_id);
		if (!bon_bucatarie->gol()) {
			bonuri.push_back(std::move(bon_bucatarie));
		}
	
		auto bon_bar = std::make_unique<const BonBar>(comanda, table_id);
		if (!bon_bar->gol()) {
			bonuri.push_back(std::move(bon_bar));
		}
	
		return bonuri;
	}
	
	std::unique_ptr<const Bon> creeaza_bon_plata(const std::vector<Comanda>& comenzi,
												 std::size_t table_id, PaymentMethod payment_method)
	{
		return std::make_unique<const BonPlata>(comenzi, table_id, payment_method);
	}
}

BonBar::BonBar(const Comanda& comanda, std::size_t table_id) : order_id(comanda.get_id()) {
	this->table_id = table_id;
	for (const auto& pozitie : comanda.get_pozitii()) {
		if (pozitie.get_produs()->get_categorie() == CategorieProdus::drink) {
			items.push_back(LinieBon{pozitie.get_produs(), pozitie.get_cantitate(), pozitie.get_observatii()});
		}
	}
}

BonBucatarie::BonBucatarie(const Comanda& comanda, std::size_t table_id) : order_id(comanda.get_id()) {
	this->table_id = table_id;
	for (const auto& pozitie : comanda.get_pozitii()) {
		if (pozitie.get_produs()->get_categorie() != CategorieProdus::drink) {
			items.push_back(LinieBon{pozitie.get_produs(), pozitie.get_cantitate(), pozitie.get_observatii()});
		}
	}
	std::stable_sort(items.begin(), items.end(), [](const LinieBon& a, const LinieBon& b) {
		return rang_bucatarie(a.produs->get_categorie()) < rang_bucatarie(b.produs->get_categorie());
	});
}

BonPlata::BonPlata(const std::vector<Comanda>& comenzi, std::size_t table_id, PaymentMethod payment_method)
	: payment_method(payment_method)
{
	this->table_id = table_id;
	for (const auto& comanda : comenzi) {
		for (const auto& pozitie : comanda.get_pozitii()) {
			items.push_back(LinieBon{pozitie.get_produs(), pozitie.get_cantitate(), pozitie.get_observatii()});
		}
	}
}

std::string BonPlata::footer() const {
	std::int64_t total = 0;
	for (const auto& linie : items) {
		total += linie.total();
	}
	return "Total: " + format_price(total) + "\n"
		+ "Metoda de plata: " + (payment_method == PaymentMethod::Cash ? "Numerar" : "Card") + "\n";
}

