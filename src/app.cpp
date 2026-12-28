#include "app.hpp"

#include <limits>

namespace app {
	Result<AppPaths, std::string> parse_args(int argc, char* argv[]) {
		if (argc != 3) {
			return make_err(std::string("Usage: rpos <menu_path> <app_path>"));
		}

		AppPaths paths;
		try {
			paths.menu_path = std::filesystem::absolute(argv[1]);
			paths.app_path = std::filesystem::absolute(argv[2]);
			if (std::filesystem::exists(paths.app_path) && !std::filesystem::is_directory(paths.app_path)) {
				return make_err("App path is not a directory: " + paths.app_path.string());
			}
		} catch (const std::filesystem::filesystem_error& error) {
			return make_err(std::string(error.what()));
		}

		return paths;
	}

	int run(int argc, char* argv[]) {
		auto paths = parse_args(argc, argv);
		if (paths.is_err()) {
			std::cerr << paths.error() << "\n";
			return 2;
		}

		try {
			APP::get_instance(paths.value().menu_path, paths.value().app_path).run();
		} catch (const std::exception& e) {
			std::cerr << "Eroare la pornirea aplicatiei: " << e.what() << "\n";
			return 1;
		}
		return 0;
	}
}

void APP::run() {
	std::cout << "Aplicatia POS a fost pornita.\n";

	Credentials input_credentials;
	while (true) {
		std::cout << "Introduceti username: ";
		std::cin >> input_credentials.username;
		std::cout << "Introduceti parola: ";
		std::cin >> input_credentials.password;

		if (validate_credentials(input_credentials.username, input_credentials.password)) {
			std::cout << "Autentificare reusita.\n";
			break;
		} else {
			std::cout << "Autentificare esuata. Incercati din nou.\n";
		}
	}

	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	terminal.enable_raw_mode();
	
	std::string command;

	std::cout << "\r" << "Introduceti comanda (sau 'exit' pentru a iesi): ";
	while (true) {

		command = terminal.read_line();
		if (command.empty()) {
			continue;
		}
		if (command == "exit") {
			std::flush(std::cout);
			std::cout <<"\r" << "Aplicatia se va inchide.\n";
			break;
		}
		try {
			auto result = parser::parse_operation(command);
			if (result.is_err()) {
				std::flush(std::cout);
				std::cout << "\r" << "Eroare la parsarea comenzii: " << result << "\n";
			} else {
				auto operation_info = result.value();
				dispatcher.dispatch(*operation_info);
			}
		} catch (const std::exception& e) {
			std::cerr << "Eroare la executarea comenzii: " << e.what() << "\n";
		}
		report_print_results();
	}
	print_service.stop();
	report_print_results();
}

void APP::report_print_results() {
	auto results = print_service.take_results();
	while (!results.empty()) {
		const auto& result = results.front();
		if (result.is_ok()) {
			std::cout << "Imprimanta: document scris: " << result.value().string() << "\n";
		} else {
			errors.report("Imprimanta: eroare: " + result.error());
		}
		results.pop();
	}
}