#pragma once

#include <fstream>
#include "produs.hpp"
#include "catalogExceptions.hpp"
#include <vector>

#define MAX_PRODUSE 128

const std::vector<std::string> MENU_HEADER
	= {"id", "nume", "categorie", "pret", "disponibilitate"}; 

class Catalog {
	std::vector<Produs> produse;
	public:
		Catalog() = default;
		Catalog(const std::string& menu_path);
		~Catalog() = default;
};
