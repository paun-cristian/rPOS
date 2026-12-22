#include "parser.hpp"

#include "catalogExceptions.hpp"
#include "produsExceptions.hpp"

#include <charconv>
#include <string>
#include <system_error>
#include <unordered_set>
#include <utility>

namespace parser {

namespace {

constexpr std::size_t MENU_COLUMNS = 5;
constexpr std::string_view MENU_HEADER{"id,name,category,price_cents,available"};

std::string_view strip_trailing_cr(std::string_view line) {
	if (!line.empty() && line.back() == '\r') {
		line.remove_suffix(1);
	}
	return line;
}

bool is_blank(std::string_view line) {
	return line.find_first_not_of(" \t") == std::string_view::npos;
}

}

std::vector<std::string> split_csv_line(std::string_view line) {
	line = strip_trailing_cr(line);

	std::vector<std::string> fields;
	std::size_t start = 0;
	while (true) {
		const std::size_t end = line.find(',', start);
		if (end == std::string_view::npos) {
			fields.emplace_back(line.substr(start));
			break;
		}
		fields.emplace_back(line.substr(start, end - start));
		start = end + 1;
	}
	return fields;
}

std::optional<std::int64_t> parse_positive_integer(std::string_view text) {
	std::int64_t value = 0;
	const char* const first = text.data();
	const char* const last = text.data() + text.size();
	const auto [ptr, ec] = std::from_chars(first, last, value);
	if (ec != std::errc{} || ptr != last || value <= 0) {
		return std::nullopt;
	}
	return value;
}

std::optional<bool> parse_bool(std::string_view text) {
	if (text == "true") {
		return true;
	}
	if (text == "false") {
		return false;
	}
	return std::nullopt;
}

MenuRowResult parse_menu_row(const std::vector<std::string>& fields) {
	if (fields.size() != MENU_COLUMNS) {
		return make_err("Expected " + std::to_string(MENU_COLUMNS) + " columns, got "
			+ std::to_string(fields.size()));
	}

	const auto id = parse_positive_integer(fields[0]);
	if (!id) {
		return make_err("ID must be a positive integer: '" + fields[0] + "'");
	}

	const std::string& name = fields[1];
	if (name.empty()) {
		return make_err(std::string("Name must not be empty"));
	}

	CategorieProdus category{};
	try {
		category = Produs::string_to_categorie(fields[2]);
	} catch (const ProdusException&) {
		return make_err("Category must be starter, main, dessert or drink: '" + fields[2] + "'");
	}

	const auto price = parse_positive_integer(fields[3]);
	if (!price) {
		return make_err("price_cents must be a positive integer: '" + fields[3] + "'");
	}

	const auto available = parse_bool(fields[4]);
	if (!available) {
		return make_err("Available must be true or false: '" + fields[4] + "'");
	}

	return std::make_shared<const Produs>(
		static_cast<std::size_t>(*id), name, category, *price, *available);
}

std::vector<std::shared_ptr<const Produs>> load_menu(std::istream& input, ErrorReporter& errors) {
	std::string line;
	if (input.bad()) {
		throw CatalogException("Failed to read menu");
	}
	if (!std::getline(input, line)) {
		throw CatalogException("Menu is empty, expected header: " + std::string(MENU_HEADER));
	}
	if (strip_trailing_cr(line) != MENU_HEADER) {
		throw CatalogException("Invalid menu header, expected: " + std::string(MENU_HEADER));
	}

	std::vector<std::shared_ptr<const Produs>> produse;
	std::unordered_set<std::size_t> seen_ids;
	std::unordered_set<std::string> seen_names;
	std::size_t line_number = 1;

	while (std::getline(input, line)) {
		++line_number;
		if (is_blank(strip_trailing_cr(line))) {
			continue;
		}

		const std::string prefix = "line " + std::to_string(line_number) + ": ";
		MenuRowResult row = parse_menu_row(split_csv_line(line));
		if (!row) {
			errors.report(prefix + row.error());
			continue;
		}
		std::shared_ptr<const Produs> produs = std::move(row).value();
		if (!seen_ids.insert(produs->get_id()).second) {
			errors.report(prefix + "duplicate id " + std::to_string(produs->get_id()));
			continue;
		}
		if (!seen_names.insert(produs->get_nume()).second) {
			seen_ids.erase(produs->get_id());
			errors.report(prefix + "duplicate name '" + produs->get_nume() + "'");
			continue;
		}
		produse.push_back(std::move(produs));
	}

	return produse;
}

std::vector<std::string> split_operation_line(std::string_view line) {
	if (line.empty()) {
		return {};
	}

	line = strip_trailing_cr(line);

	std::vector<std::string> fields;
	std::size_t start = 0;
	size_t count = 0;
	while (count < 4) {
		const std::size_t end = line.find(' ', start);
		if (end == std::string_view::npos) {
			fields.emplace_back(line.substr(start));
			return fields;
		}
		fields.emplace_back(line.substr(start, end - start));
		start = end + 1;
		++count;
	}

	fields.emplace_back(line.substr(start));
	return fields;
	// while (true) {
	// 	const std::size_t end = line.find(' ', start);
	// 	if (end == std::string_view::npos) {
	// 		fields.emplace_back(line.substr(start));
	// 		break;
	// 	}
	// 	fields.emplace_back(line.substr(start, end - start));
	// 	start = end + 1;
	// }
	// return fields;
}

OperationRowResult parse_operation(std::string_view line) {
	if (line.empty()) {
		return make_err(OperationError::InvalidArguments);
	}

	OperationInfo info;
	std::vector<std::string> fields = split_operation_line(line);

	if (fields.empty()) {
		return make_err(OperationError::InvalidArguments);
	}

	if (fields[0] == "open-table") {
		if (fields.size() != 2) {
			return make_err(OperationError::InvalidArguments);
		}
		auto table_id = parse_positive_integer(fields[1]);
		if (!table_id) {
			return make_err(OperationError::InvalidArguments);
		}
		info.name = fields[0];
		info.args = OpenTableArgs{static_cast<std::size_t>(*table_id)};
	} else if (fields[0] == "add-item") {
		if (fields.size() != 4 && fields.size() != 5) {
			return make_err(OperationError::InvalidArguments);
		}
		auto table_id = parse_positive_integer(fields[1]);
		auto product_id = parse_positive_integer(fields[2]);
		auto quantity = parse_positive_integer(fields[3]);
		if (!table_id || !product_id || !quantity) {
			return make_err(OperationError::InvalidArguments);
		}
		info.name = fields[0];
		info.args = AddItemArgs{
			static_cast<std::size_t>(*table_id),
			static_cast<std::size_t>(*product_id),
			static_cast<std::size_t>(*quantity),
			fields.size() == 5 ? fields[4] : std::string(),
		};
	} else if (fields[0] == "print-receipt") {
		if (fields.size() != 3) {
			return make_err(OperationError::InvalidArguments);
		}
		auto table_id = parse_positive_integer(fields[1]);
		if (!table_id) {
			return make_err(OperationError::InvalidArguments);
		}
		info.name = fields[0];
		
		if (fields[2] == "cash") {
			info.args = PrintReceiptArgs{static_cast<std::size_t>(*table_id), PaymentMethod::Cash};
		} else if (fields[2] == "card") {
			info.args = PrintReceiptArgs{static_cast<std::size_t>(*table_id), PaymentMethod::Card};
		} else {
			return make_err(OperationError::InvalidArguments);
		}
	} else if (fields[0] == "close-table") {
		if (fields.size() != 2) {
			return make_err(OperationError::InvalidArguments);
		}
		auto table_id = parse_positive_integer(fields[1]);
		if (!table_id) {
			return make_err(OperationError::InvalidArguments);
		}
		info.name = fields[0];
		info.args = CloseTableArgs{static_cast<std::size_t>(*table_id)};
	} else if (fields[0] == "show-table" || fields[0] == "send-order") {
		if (fields.size() != 2) {
			return make_err(OperationError::InvalidArguments);
		}
		auto table_id = parse_positive_integer(fields[1]);
		if (!table_id) {
			return make_err(OperationError::InvalidArguments);
		}
		info.name = fields[0];
		if (fields[0] == "show-table") {
			info.args = ShowTableArgs{static_cast<std::size_t>(*table_id)};
		} else {
			info.args = SendOrderArgs{static_cast<std::size_t>(*table_id)};
		}
	} else if (fields[0] == "list-menu" || fields[0] == "list-tables") {
		if (fields.size() != 1) {
			return make_err(OperationError::InvalidArguments);
		}
		info.name = fields[0];
		info.args = NoArgs{};
	} else {
		return make_err(OperationError::InvalidOperation);
	}

	return std::make_shared<const OperationInfo>(std::move(info));
}

}

