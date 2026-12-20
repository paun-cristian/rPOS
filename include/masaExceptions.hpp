#include "poserror.hpp"

class MasaException : public PosError {
	public:
		MasaException(const std::string& message)
			: PosError("[MasaException] " + message) {};
};
