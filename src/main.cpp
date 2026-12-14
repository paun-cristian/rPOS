#include <fstream>
#include <iostream>
#include <istream>
#include <string>
#include <string_view>

namespace {

std::string_view trim(std::string_view text)
{
	constexpr std::string_view whitespace{" \t\r\n"};
	const auto first = text.find_first_not_of(whitespace);
	if (first == std::string_view::npos) {
		return {};
	}

	const auto last = text.find_last_not_of(whitespace);
	return text.substr(first, last - first + 1);
}

int process_operations(std::istream& input)
{
	std::string line;
	while (std::getline(input, line)) {
		const auto operation = trim(line);
		if (operation.empty()) {
			continue;
		}
		if (operation == "exit") {
			return 0;
		}

		std::cerr << "Error: unsupported operation: " << operation << '\n';
		return 1;
	}

	if (input.bad()) {
		std::cerr << "Error: failed to read operations\n";
		return 1;
	}

	return 0;
}

} // namespace

int main(int argc, char* argv[])
{
	if (argc > 2) {
		std::cerr << "Usage: rpos [operations-file]\n";
		return 2;
	}

	if (argc == 2) {
		std::ifstream operations_file{argv[1]};
		if (!operations_file) {
			std::cerr << "Error: cannot open operations file: " << argv[1] << '\n';
			return 1;
		}
		return process_operations(operations_file);
	}

	return process_operations(std::cin);
}
