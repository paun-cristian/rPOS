#include "app.hpp"
#include "test_support.hpp"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

Result<AppPaths, std::string> parse(const std::vector<std::string>& args) {
	std::vector<std::string> storage = args;
	std::vector<char*> argv;
	for (auto& arg : storage) {
		argv.push_back(arg.data());
	}
	return app::parse_args(static_cast<int>(argv.size()), argv.data());
}

bool contains(const std::string& text, const std::string& part) {
	return text.find(part) != std::string::npos;
}

void test_valid_arguments() {
	const auto result = parse({"rpos", "menu.csv", "out"});
	require(result.is_ok(), "two arguments are accepted");
	require(result.value().menu_path.is_absolute(), "relative menu path becomes absolute");
	require(result.value().app_path.is_absolute(), "relative app path becomes absolute");
	require(result.value().menu_path.filename() == "menu.csv", "menu file name is kept");
	require(result.value().app_path.filename() == "out", "app directory name is kept");
}

void test_absolute_arguments_are_kept() {
	const auto result = parse({"rpos", "/tmp/rpos_menu.csv", "/tmp/rpos_out"});
	require(result.is_ok(), "absolute arguments are accepted");
	require(result.value().menu_path == "/tmp/rpos_menu.csv", "absolute menu path is unchanged");
	require(result.value().app_path == "/tmp/rpos_out", "absolute app path is unchanged");
}

void test_wrong_argument_count() {
	for (const auto& args : std::vector<std::vector<std::string>>{
			{"rpos"},
			{"rpos", "menu.csv"},
			{"rpos", "menu.csv", "out", "extra"},
		}) {
		const auto result = parse(args);
		require(result.is_err(), "wrong argument count is rejected: " + std::to_string(args.size()));
		require(contains(result.error(), "Usage"), "error explains the usage: " + result.error());
	}
}

void test_app_path_that_is_a_file() {
	const std::filesystem::path file = std::filesystem::temp_directory_path() / "rpos_app_args_test_file";
	{
		std::ofstream out{file};
		out << "not a directory";
	}

	const auto result = parse({"rpos", "menu.csv", file.string()});
	std::filesystem::remove(file);

	require(result.is_err(), "an app path that is a file is rejected");
	require(contains(result.error(), "not a directory"), "error says it is not a directory: " + result.error());
}

void test_missing_app_path_is_accepted() {
	const std::filesystem::path missing = std::filesystem::temp_directory_path() / "rpos_app_args_test_missing";
	std::filesystem::remove_all(missing);

	const auto result = parse({"rpos", "menu.csv", missing.string()});
	require(result.is_ok(), "an app path that does not exist yet is accepted");
}

}

int main() {
	try {
		test_valid_arguments();
		test_absolute_arguments_are_kept();
		test_wrong_argument_count();
		test_app_path_that_is_a_file();
		test_missing_app_path_is_accepted();
	} catch (const std::exception& error) {
		std::cerr << "FAIL: " << error.what() << '\n';
		return 1;
	}
	std::cout << "app_args_tests: all passed\n";
	return 0;
}
