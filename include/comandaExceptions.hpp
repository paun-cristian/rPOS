#include "poserror.hpp"

class CommandException : public PosError {
	public:
		CommandException(const std::string& message)
			: PosError("[CommandException] " + message) {};
};
