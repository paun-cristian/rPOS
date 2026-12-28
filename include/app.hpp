#pragma once

#include "pos.hpp"
#include "dispatcher.hpp"
#include "parser.hpp"
#include "print_service.hpp"
#include "result.hpp"
#include "terminal.hpp"

#include <filesystem>
#include <string>

struct AppPaths {
	std::filesystem::path menu_path;
	std::filesystem::path app_path;
};

namespace app {
	Result<AppPaths, std::string> parse_args(int argc, char* argv[]);
	int run(int argc, char* argv[]);
}

struct Credentials {
	std::string username{"admin"};
	std::string password{"admin"};
};


class APP {
	private:
		Terminal& terminal;
		StderrErrorReporter errors;
		Credentials credentials;
		PrintService& print_service;
		POS& pos;
		Dispatcher& dispatcher;
		const std::filesystem::path app_path;
		const std::filesystem::path menu_path;

		void report_print_results();

		APP(const std::filesystem::path& menu_path, const std::filesystem::path& app_path) :
			terminal(Terminal::get_instance()),
			print_service(PrintService::get_instance(BonWriter::create(app_path),
				app_path / "printers" / "errors.log")),
			pos(POS::get_instance(menu_path, errors, print_service)),
			dispatcher(Dispatcher::get_instance(errors, pos)),
			app_path(app_path),
			menu_path(menu_path)
		{};

	public:
		APP(const APP&) = delete;
		APP& operator=(const APP&) = delete;
		
		static APP& get_instance(const std::filesystem::path& menu_path, const std::filesystem::path& app_path) {
			static APP instance(menu_path, app_path);
			return instance;
		};
		void run();
		bool validate_credentials(const std::string& username, const std::string& password) {
			static size_t attempts = 0;
			if (attempts >= 3) {
				std::cout << "Numar maxim de incercari depasit. Aplicatia se va inchide.\n";
				std::exit(EXIT_FAILURE);
			}
			attempts++;
			return username == credentials.username && password == credentials.password;
		};
};
