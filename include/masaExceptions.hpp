#pragma once

#include "poserror.hpp"
#include <string>

class MasaException : public PosError {
	public:
		MasaException(const std::string& message)
			: PosError("[MasaException] " + message) {};
};
