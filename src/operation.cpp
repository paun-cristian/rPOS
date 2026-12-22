#include "operation.hpp"
#include "format_price.hpp"

#include <sstream>

OperationResult ListMenuOperation::execute(POS& pos, const OperationArgs&) {
	std::ostringstream out;
	pos.list_menu(out);
	return out.str();
}

OperationResult ListTablesOperation::execute(POS& pos, const OperationArgs&) {
	std::ostringstream out;
	pos.list_tables(out);
	return out.str();
}

OperationResult OpenTableOperation::execute(POS& pos, const OperationArgs& args) {
	const auto& a = std::get<OpenTableArgs>(args);
	pos.open_table(a.table_id);
	return "Masa " + std::to_string(a.table_id) + " a fost deschisa.\n";
}

OperationResult CloseTableOperation::execute(POS& pos, const OperationArgs& args) {
	const auto& a = std::get<CloseTableArgs>(args);
	pos.close_table(a.table_id);
	return "Masa " + std::to_string(a.table_id) + " a fost inchisa.\n";
}

OperationResult AddItemOperation::execute(POS& pos, const OperationArgs& args) {
	const auto& a = std::get<AddItemArgs>(args);
	auto produs = pos.get_produs(a.product_id);
	if (!produs) {
		return make_err("Produsul cu id " + std::to_string(a.product_id) + " nu exista in meniu");
	}
	const std::size_t order_id = pos.add_item(a.table_id, produs, a.quantity, a.details);
	return "Masa " + std::to_string(a.table_id) + ": " + std::to_string(a.quantity) + " x "
		+ produs->get_nume() + " adaugat in comanda " + std::to_string(order_id) + ".\n";
}

OperationResult ShowTableOperation::execute(POS& pos, const OperationArgs& args) {
	const auto& a = std::get<ShowTableArgs>(args);
	std::ostringstream out;
	pos.show_table(a.table_id, out);
	return out.str();
}

OperationResult SendOrderOperation::execute(POS& pos, const OperationArgs& args) {
	const auto& a = std::get<SendOrderArgs>(args);
	const Comanda& comanda = pos.send_order(a.table_id);
	return "Masa " + std::to_string(a.table_id) + ": comanda " + std::to_string(comanda.get_id())
		+ " a fost trimisa spre procesare. Total comanda: " + format_price(comanda.total()) + "\n";
}

OperationResult PrintReceiptOperation::execute(POS& pos, const OperationArgs& args) {
	const auto& a = std::get<PrintReceiptArgs>(args);
	const std::int64_t total = pos.print_receipt(a.table_id, a.payment);
	return "Masa " + std::to_string(a.table_id) + ": nota de plata a fost emisa. Total: "
		+ format_price(total) + ". Metoda de plata: "
		+ (a.payment == PaymentMethod::Cash ? "Numerar" : "Card") + ".\n";
}

OperationResult ExitOperation::execute(POS&, const OperationArgs&) {
	return std::string();
}
