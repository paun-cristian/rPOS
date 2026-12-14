#pragma once

#include "poserror.hpp"

class CatalogException : public PosError {
	public:
		CatalogException(const std::string& message) 
			: PosError("[CatalogException] " + message) {};
};
