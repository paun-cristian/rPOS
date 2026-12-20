#include "produs.hpp"
#include "produsExceptions.hpp"

CategorieProdus Produs::string_to_categorie(const std::string& categorie_str) {
	if (categorie_str == "starter") {
		return CategorieProdus::starter;
	} else if (categorie_str == "main") {
		return CategorieProdus::main;
	} else if (categorie_str == "dessert") {
		return CategorieProdus::dessert;
	} else if (categorie_str == "drink") {
		return CategorieProdus::drink;
	} else {
		throw ProdusException("Categorie invalida: " + categorie_str);
	}
}

std::string Produs::get_categorie_str() const {
	switch (categorie) {
		case CategorieProdus::starter:
			return "starter";
		case CategorieProdus::main:
			return "main";
		case CategorieProdus::dessert:
			return "dessert";
		case CategorieProdus::drink:
			return "drink";
		default:
			throw ProdusException("Categorie invalida");
	}
}