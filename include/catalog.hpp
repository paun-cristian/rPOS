#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "produs.hpp"
#include "catalogExceptions.hpp"
#include "error_reporter.hpp"

class Catalog {
	ErrorReporter& errors {StderrErrorReporter().get_instance()};
	std::vector<std::shared_ptr<const Produs>> produse;
	Catalog(const std::string& menu_path);

	public:
		static Catalog& get_instance(const std::string& menu_path);
		std::shared_ptr<const Produs> get_produs(std::size_t id) const;
		std::vector<std::shared_ptr<const Produs>> get_produse() const;
		void list_menu() const;
};
