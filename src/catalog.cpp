#include "catalog.hpp"

static std::vector<std::string> split_csv_line(const std::string& line) {
	std::string token;
	std::vector<std::string> tokens;
	tokens.reserve(5);

	size_t start = 0;

	while (true) {
		size_t end = line.find(',', start);
		if (end == std::string::npos) {
			token = line.substr(start);
			tokens.push_back(token);
			break;
		}
		token = line.substr(start, end - start);
		tokens.push_back(token);
		start = end + 1;
	}

	return tokens;
}

static CategorieProdus string_to_categorie(const std::string& categorie_str) {
	if (categorie_str == "starter") {
		return CategorieProdus::starter;
	} else if (categorie_str == "main") {
		return CategorieProdus::main;
	} else if (categorie_str == "dessert") {
		return CategorieProdus::dessert;
	} else if (categorie_str == "drink") {
		return CategorieProdus::drink;
	} else {
		throw CatalogException("Categorie invalida: " + categorie_str);
	}
}

static std::vector<Produs> load_menu_from_csv(std::ifstream& menu_file) { 
	std::string line;
	std::vector<Produs> produse;
	produse.reserve(MAX_PRODUSE);
	// Skip the header line
	std::getline(menu_file, line);

	while (std::getline(menu_file, line)) {
		std::vector<std::string> tokens = split_csv_line(line);
		if (tokens.size() != 5) {
			throw CatalogException("Fisierul de meniu nu are formatul corect");
		}

		Produs p;
		try {
			p = Produs(
				std::stoul(tokens[0]), // id
				tokens[1], // nume
				string_to_categorie(tokens[2]), // categorie
				std::stod(tokens[3]), // pret
				tokens[4] == "true" // disponibilitate
			);
			produse.push_back(p);
		} catch (const std::exception& e) {
			throw CatalogException("Eroare la adaugarea produsului in catalog: " + std::string(e.what()));
		}
	}
}




Catalog::Catalog(const std::string& menu_path) {
	if (menu_path.empty()) {
		throw CatalogException("Calea catre fisierul de meniu nu poate fi vida");
	}

	//!TODO: load menu from .csv file
	std::ifstream menu_file;
	try {
		menu_file.open(menu_path);
		std::cerr << "[Catalog]: Fisierul de meniu " << menu_path << " a fost deschis cu succes\n";

		try {
			produse = load_menu_from_csv(menu_file);
			std::cerr << "[Catalog]: Meniul a fost incarcat cu succes\n";
		} catch (const std::exception& e) {
			throw CatalogException("Eroare la incarcarea meniului: " + std::string(e.what()));
		}
	} catch (const std::exception& e) {
		throw CatalogException("Eroare la deschiderea fisierului de meniu: " + std::string(e.what()));
	}
}
