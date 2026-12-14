#include "catalog.hpp"

Catalog::Catalog(const std::string& menu_path) {
	if (menu_path.empty()) {
		throw CatalogException("Calea catre fisierul de meniu nu poate fi vida");
	}
	//!TODO: load menu from .csv file
}
