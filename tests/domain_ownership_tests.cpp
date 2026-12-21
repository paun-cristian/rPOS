#include "bon.hpp"
#include "catalog.hpp"
#include "comanda.hpp"
#include "error_reporter.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

class TestBon final : public Bon {
	public:
		explicit TestBon(std::vector<std::shared_ptr<const Produs>> produse)
			: Bon(std::move(produse)) {}

		void print() const override {}
};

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
		Comanda comanda{produs, 2, "fara zahar"};
		produs.reset();
		require(comanda.get_produs().get() == original_product,
			"order should keep the catalog product instance");
		require(comanda.pret_comanda() == 3700, "order price should use the catalog product");

		TestBon bon{{comanda.get_produs()}};
		require(bon.get_produse().size() == 1, "print document should retain its product");
		require(bon.get_produse().front().get() == original_product,
			"print document should reference the catalog product instance");

		bool threw = false;
		try {
			Comanda invalid{nullptr, 1, ""};
		} catch (const ComandaException&) {
			threw = true;
		}
		require(threw, "order without a product should throw ComandaException");
	} catch (const std::exception& error) {
		std::cerr << error.what() << '\n';
		return 1;
	}

	return 0;
}
