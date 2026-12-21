#pragma once

#include <map>
#include <memory>
#include "operation.hpp"
#include "error_reporter.hpp"
#include "pos.hpp"

class Dispatcher {
	ErrorReporter& errors;
	POS& pos;
	std::map<const std::string, std::unique_ptr<Operation>, std::less<>> dispatch_table;
	Dispatcher(ErrorReporter& errors, POS& pos) : errors(errors), pos(pos) {};

	public:
		static Dispatcher& get_instance(ErrorReporter& errors, POS& pos);
		void build_dispatch_table();
		void register_operation(std::unique_ptr<Operation> operation);
		void dispatch(const OperationInfo& info);
		POS& operator=(const POS&) = delete;
};
