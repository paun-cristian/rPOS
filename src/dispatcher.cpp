#include "dispatcher.hpp"

Dispatcher& Dispatcher::get_instance(ErrorReporter& errors, POS& pos) {
	static Dispatcher instance(errors, pos);
	instance.build_dispatch_table();
	return instance;
}

void Dispatcher::build_dispatch_table() {
	try {
		dispatch_table.emplace("list-menu", std::make_unique<ListMenuOperation>());
		dispatch_table.emplace("list-tables", std::make_unique<ListTablesOperation>());
		dispatch_table.emplace("add-item", std::make_unique<AddItemOperation>());
		dispatch_table.emplace("open-table", std::make_unique<OpenTableOperation>());
		dispatch_table.emplace("show-table", std::make_unique<ShowTableOperation>());
		dispatch_table.emplace("send-order", std::make_unique<SendOrderOperation>());
		dispatch_table.emplace("print-receipt", std::make_unique<PrintReceiptOperation>());
		dispatch_table.emplace("close-table", std::make_unique<CloseTableOperation>());
	} catch (const std::bad_alloc& e) {
		errors.report("Failed to build dispatch table: " + std::string(e.what()));
	}
}

void Dispatcher::dispatch(const OperationInfo& info) {
	auto it = dispatch_table.find(info.name);
	if (it != dispatch_table.end()) {
		try {
			OperationResult result = it->second->execute(pos, info.args);
			if (result.is_err()) {
				errors.report(result.error());
			} else {
				std::cout << result.value();
			}
		} catch (const std::exception& e) {
			errors.report("Error executing operation '" + info.name + "': " + e.what());
		}
	} else {
		errors.report("Unknown operation: " + info.name);
	}
}