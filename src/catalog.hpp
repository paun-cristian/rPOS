#pragma once

#include "produs.hpp"
#include "catalogExceptions.hpp"
#include <vector>

class Catalog {
	std::vector<Produs> produse;
	public:
		Catalog() = default;
		Catalog(const std::string& menu_path);
		~Catalog() = default;
};
