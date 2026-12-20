#pragma once

#include "poserror.hpp"

class ProdusException : public PosError {
	public:
		ProdusException(const std::string& message)
			: PosError("[ProdusException] " + message) {};
};
