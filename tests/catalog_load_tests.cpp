#include "catalog.hpp"
#include "test_support.hpp"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
	if (argc != 2) {
		std::cerr << "Usage: catalog_load_tests <menu-file>\n";
		return 2;
	}

	try {
		CollectingErrorReporter errors;

		bool threw = false;
		try {
			Catalog::get_instance("tests/this_file_does_not_exist.csv", errors);
		} catch (const CatalogException&) {
			threw = true;
		}
		require(threw, "missing menu file should throw CatalogException");

		const std::filesystem::path menu_path{argv[1]};
		const auto& catalog = Catalog::get_instance(menu_path, errors);

		for (std::size_t id : {1, 3, 4}) {
			require(static_cast<bool>(catalog.get_produs(id)), "valid product should load: " + std::to_string(id));
		}
		for (std::size_t id : {2, 5, 6, 7, 8}) {
			require(!catalog.get_produs(id), "rejected product should be absent: " + std::to_string(id));
		}
		require(catalog.get_produs(1)->get_nume() == "Bruschetta", "first row should win for duplicate id 1");

		require(errors.messages().size() == 6,
			"expected 6 rejected rows, got " + std::to_string(errors.messages().size()));
		for (const auto& message : errors.messages()) {
			std::cout << "reported: " << message << '\n';
		}
	} catch (const std::exception& error) {
		std::cerr << "FAIL: " << error.what() << '\n';
		return 1;
	}

	std::cout << "catalog_load_tests: all passed\n";
	return 0;
}
