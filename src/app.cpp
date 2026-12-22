#include "app.hpp"

namespace app {
	void run(const std::string& menu_path, const std::filesystem::path& app_path) {
		APP& app = APP::get_instance(menu_path, app_path);
		app.run();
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

	std::string command;
	while (true) {
		std::cout << "Introduceti comanda (sau 'exit' pentru a iesi): ";
		std::getline(std::cin, command);
		if (command == "exit") {
			std::cout << "Aplicatia se va inchide.\n";
			break;
		}
		try {
			auto result = parser::parse_operation(command);
			if (result.is_err()) {
				std::cout << "Eroare la parsarea comenzii: " << result << "\n";
				continue;
			}
			auto operation_info = result.value();
			dispatcher.dispatch(*operation_info);
		} catch (const std::exception& e) {
			std::cerr << "Eroare la executarea comenzii: " << e.what() << "\n";
		}
	}
	std::exit(EXIT_SUCCESS); // PrintService face pthread_join() si termina de printat bonurile
}