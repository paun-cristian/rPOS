#pragma once

#include <stdexcept>
#include <string>
#include <iostream>

class PosError : public std::runtime_error {
	public:
		PosError(const std::string& message) : std::runtime_error(message) {};
};