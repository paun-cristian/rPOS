#include "dispatcher.hpp"

Dispatcher& Dispatcher::get_instance(ErrorReporter& errors, POS& pos) {
	static Dispatcher instance(errors, pos);
	instance.build_dispatch_table();
	return instance;
}

void Dispatcher::build_dispatch_table() {
	try {
		dispatch_table.emplace("list_menu", std::make_unique<ListMenuOperation>());
		dispatch_table.emplace("list_tables", std::make_unique<ListTablesOperation>());
		dispatch_table.emplace("add_item", std::make_unique<AddItemOperation>());
		dispatch_table.emplace("open_table", std::make_unique<OpenTableOperation>());
		dispatch_table.emplace("show_table", std::make_unique<ShowTableOperation>());
		dispatch_table.emplace("send_order", std::make_unique<SendOrderOperation>());
		dispatch_table.emplace("print_receipt", std::make_unique<PrintReceiptOperation>());
		dispatch_table.emplace("close_table", std::make_unique<CloseTableOperation>());
	} catch (const std::bad_alloc& e) {
		errors.report("Failed to build dispatch table: " + std::string(e.what()));
	}
}

void Dispatcher::dispatch(const OperationInfo& info) {
	auto it = dispatch_table.find(info.name);
	if (it != dispatch_table.end()) {
		try {
			it->second->execute(pos, std::visit([](auto&& arg) -> std::string { return std::to_string(arg); }, info.args));
		} catch (const std::exception& e) {
			errors.report("Error executing operation '" + info.name + "': " + e.what());
		}
	} else {
		errors.report("Unknown operation: " + info.name);
	}
}