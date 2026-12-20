#include "operation.hpp"

void ListMenuOperation::execute(POS& pos, const std::string& args) {
	pos.list_menu();
}
