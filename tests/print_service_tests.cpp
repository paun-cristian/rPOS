#include "bon.hpp"
#include "bon_writer.hpp"
#include "comanda.hpp"
#include "print_service.hpp"
#include "test_support.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>

namespace {

std::size_t count_lines_starting_with(const std::filesystem::path& file, const std::string& prefix) {
	std::ifstream in{file};
	std::string line;
	std::size_t count = 0;
	while (std::getline(in, line)) {
		if (line.rfind(prefix, 0) == 0) {
			++count;
		}
	}
	return count;
}

}

int main(int argc, char* argv[]) {
	if (argc != 2) {
		std::cerr << "Usage: print_service_tests <work-dir>\n";
		return 2;
	}

	try {
		const std::filesystem::path root{argv[1]};
		std::filesystem::remove_all(root);
		std::filesystem::create_directories(root / "printers");
		{
			std::ofstream blocker{root / "printers" / "bar"};
			blocker << "not a directory";
		}

		const auto pizza = std::make_shared<const Produs>(1, "Pizza", CategorieProdus::main, 3200, true);
		const auto cola = std::make_shared<const Produs>(2, "Cola", CategorieProdus::drink, 900, true);

		BonWriter& writer = BonWriter::create(root);
		PrintService& service = PrintService::get_instance(writer, root / "printers" / "errors.log");

		for (std::size_t id = 1; id <= 3; ++id) {
			Comanda comanda{id};
			comanda.adauga(pizza, 1, "");
			service.submit(std::make_unique<const BonBucatarie>(comanda, 7));
		}
		for (std::size_t id = 1; id <= 2; ++id) {
			Comanda comanda{id};
			comanda.adauga(cola, 1, "");
			service.submit(std::make_unique<const BonBar>(comanda, 7));
		}

		service.stop();

		auto results = service.take_results();
		require(results.size() == 5, "every accepted bon has a result, got " + std::to_string(results.size()));
		std::size_t ok = 0;
		std::size_t failed = 0;
		while (!results.empty()) {
			if (results.front().is_ok()) {
				++ok;
			} else {
				++failed;
			}
			results.pop();
		}
		require(ok == 3, "kitchen bons are written, got " + std::to_string(ok));
		require(failed == 2, "bar bons fail because printers/bar is a file, got " + std::to_string(failed));

		for (std::size_t id = 1; id <= 3; ++id) {
			const auto file = root / "printers" / "kitchen" / ("table_7_order_" + std::to_string(id) + ".txt");
			require(std::filesystem::exists(file), "kitchen file exists: " + file.string());
		}

		const auto log = root / "printers" / "errors.log";
		require(count_lines_starting_with(log, "Successfully wrote bon") == 3, "log has 3 success lines");
		require(count_lines_starting_with(log, "Failed to write bon") == 2, "log has 2 failure lines");

		require(service.take_results().empty(), "results are taken only once");

		std::filesystem::remove_all(root);
	} catch (const std::exception& error) {
		std::cerr << "FAIL: " << error.what() << '\n';
		return 1;
	}

	std::cout << "print_service_tests: all passed\n";
	return 0;
}
