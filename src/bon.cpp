#include "bon.hpp"

BonBar::BonBar(std::vector<std::shared_ptr<const Produs>> items_received) {
	for (const auto& item : items_received) {
		if (item.get()->get_categorie() == CategorieProdus::drink) {
			items.push_back(item);
		}
	}
}

BonBucatarie::BonBucatarie(std::vector<std::shared_ptr<const Produs>> items_received) {
	for (const auto& item : items_received) {
		if (item.get()->get_categorie() != CategorieProdus::drink) {
			items.push_back(item);
		}
	}
}

BonPlata::BonPlata(PaymentMethod payment_method, BonPlata& bp, BonBucatarie& bb)
	: payment_method(payment_method) {
	// Implementation for BonPlata constructor
}
