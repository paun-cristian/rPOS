#pragma once

#include "poserror.hpp"

class BonException : public PosError {
	public:
		explicit BonException(const std::string& message)
			: PosError("[BonException]: " + message) {};
};
