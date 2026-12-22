#pragma once

#include <cstdint>
#include <string>

inline std::string format_price(std::int64_t cents) {
	std::string result = std::to_string(cents / 100) + ".";
	const std::int64_t rest = cents % 100;
	if (rest < 10) {
		result += "0";
	}
	result += std::to_string(rest);
	return result;
}
