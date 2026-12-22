#include "bon.hpp"

#include <algorithm>

namespace {

int rang_bucatarie(CategorieProdus categorie) {
	switch (categorie) {
		case CategorieProdus::starter: return 0;
		case CategorieProdus::main: return 1;
		case CategorieProdus::dessert: return 2;
		case CategorieProdus::drink: return 3;
	}
	return 3;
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

BonPlata::BonPlata(const Comanda& comanda, std::size_t table_id, PaymentMethod payment_method)
	: payment_method(payment_method)
{
	this->table_id = table_id;
	for (const auto& pozitie : comanda.get_pozitii()) {
		items.push_back(LinieBon{pozitie.get_produs(), pozitie.get_cantitate(), pozitie.get_observatii()});
	}
}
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
