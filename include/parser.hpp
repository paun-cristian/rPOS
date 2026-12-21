#pragma once

#include "error_reporter.hpp"
#include "produs.hpp"
#include "result.hpp"
#include "operation.hpp"
#include "OperationException.hpp"

#include <cstdint>
#include <istream>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace parser {

std::vector<std::string> split_csv_line(std::string_view line);

std::optional<std::int64_t> parse_positive_integer(std::string_view text);

std::optional<bool> parse_bool(std::string_view text);

using MenuRowResult = Result<std::shared_ptr<const Produs>, std::string>;

MenuRowResult parse_menu_row(const std::vector<std::string>& fields);

std::vector<std::shared_ptr<const Produs>> load_menu(std::istream& input, ErrorReporter& errors);

using OperationRowResult = Result<std::shared_ptr<const OperationInfo>, OperationError>;

std::vector<std::string> split_operation_line(std::string_view line);

OperationRowResult parse_operation(std::string_view line);
}
