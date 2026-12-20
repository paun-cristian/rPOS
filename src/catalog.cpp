#include "catalog.hpp"
#include "parser.hpp"

#include <algorithm>
#include <fstream>
#include <memory>

Catalog::Catalog(const std::string& menu_path) {
	if (menu_path.empty()) {
		throw CatalogException("Calea catre fisierul de meniu nu poate fi vida");
	}

	std::ifstream menu_file{menu_path};
	if (!menu_file) {
		throw CatalogException("Nu se poate deschide fisierul de meniu: " + menu_path);
	}

	produse = parser::load_menu(menu_file, errors);
}

Catalog& Catalog::get_instance(const std::string& menu_path) {
	static Catalog instance(menu_path);
	return instance;
}

std::shared_ptr<const Produs> Catalog::get_produs(std::size_t id) const {
	const auto product = std::find_if(
		produse.begin(),
		produse.end(),
		[id](const std::shared_ptr<const Produs>& candidate) {
			return candidate && candidate->get_id() == id;
		});

	if (product == produse.end()) {
		return nullptr;
	}

	return *product;
}

std::vector<std::shared_ptr<const Produs>> Catalog::get_produse() const {
	return produse;
}

void Catalog::list_menu() const {
	std::cout << "Meniu:\n";
	for (const auto& produs : produse) {
		std::cout << "ID: " << produs->get_id()
				  << ", Nume: " << produs->get_nume()
				  << ", Categorie: " << produs->get_categorie_str()
				  << ", Pret: " << produs->get_pret() / 100.0
				  << ", Disponibilitate: " << (produs->is_disponibil() ? "Da" : "Nu")
				  << "\n";
	}
}