#pragma once

#include <map>
#include <memory>
#include "operation.hpp"
#include "error_printer.hpp"
#include "pos.hpp"

class Dispatcher {
	ErrorPrinter& errors;
	POS& pos;
	std::map<const std::string, std::unique_ptr<Operation>, std::less<>> dispatch_table;
	Dispatcher(ErrorPrinter& errors, POS& pos) : errors(errors), pos(pos) {};

	public:
		static Dispatcher& get_instance(ErrorPrinter& errors, POS& pos);
		void build_dispatch_table();
		void register_operation(std::unique_ptr<Operation> operation);
		void dispatch(const OperationInfo& info);
		POS& operator=(const POS&) = delete;
};
