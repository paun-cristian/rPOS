#include "bon.hpp"
#include "catalog.hpp"
#include "comanda.hpp"
#include "pozitie_comanda.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void require(bool condition, const std::string& message) {
	if (!condition) {
		throw std::runtime_error(message);
	}
}

}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		std::cerr << "Usage: domain_ownership_tests <menu-file>\n";
		return 2;
	}

	try {
		const std::string menu_path{argv[1]};
		StderrErrorReporter errors;
		const auto& catalog = Catalog::get_instance(menu_path, errors);
		auto produs = catalog.get_produs(1);
		require(static_cast<bool>(produs), "catalog lookup did not find product 1");
		require(produs->get_id() == 1, "catalog lookup returned the wrong product");
		require(!catalog.get_produs(999), "missing product lookup should be empty");

		const auto* const original_product = produs.get();
		PozitieComanda pozitie{produs, 2, "fara zahar"};
		Comanda comanda{1};
		comanda.adauga(produs, 2, "fara zahar");
		produs.reset();
		require(pozitie.get_produs().get() == original_product,
			"order line should keep the catalog product instance");
		require(pozitie.total() == 3700, "order line price should use the catalog product");

		BonBar bon{comanda, 1};
		require(bon.get_items().size() == 1, "print document should retain its product");
		require(bon.get_items().front().produs.get() == original_product,
			"print document should reference the catalog product instance");

		bool threw = false;
		try {
			PozitieComanda invalid{nullptr, 1, ""};
		} catch (const ComandaException&) {
			threw = true;
		}
		require(threw, "order line without a product should throw ComandaException");
	} catch (const std::exception& error) {
		std::cerr << error.what() << '\n';
		return 1;
	}

	return 0;
}
