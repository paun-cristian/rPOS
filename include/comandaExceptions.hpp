#pragma once

#include "poserror.hpp"
#include <string>

class ComandaException : public PosError {
	public:
		ComandaException(const std::string& message)
			: PosError("[ComandaException] " + message) {};
};
