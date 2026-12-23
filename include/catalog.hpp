#pragma once

#include <cstddef>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "produs.hpp"
#include "catalogExceptions.hpp"
#include "error_reporter.hpp"

class Catalog {
	std::vector<std::shared_ptr<const Produs>> produse;
	Catalog(const std::filesystem::path& menu_path, ErrorReporter& errors);

	public:
		static Catalog& get_instance(const std::filesystem::path& menu_path, ErrorReporter& errors);
		std::shared_ptr<const Produs> get_produs(std::size_t id) const;
		std::vector<std::shared_ptr<const Produs>> get_produse() const;
		void list_menu(std::ostream& out) const;
};
