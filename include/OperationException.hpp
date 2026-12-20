#include "poserror.hpp"

class OperationException : public PosError {
	public:
		OperationException(const std::string& message)
			: PosError("[OperationException]: " + message) {};
};
