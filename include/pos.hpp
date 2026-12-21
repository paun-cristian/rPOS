#pragma once

#include "catalog.hpp"
#include "masa.hpp"
#include "error_reporter.hpp"
#include "bon.hpp"

#include <vector>

class POS {
	private:
		ErrorReporter& errors{StderrErrorReporter().get_instance()};
		Catalog& catalog;
		std::vector<Masa> mese{NUMAR_MESE};
		POS(Catalog& catalog) : catalog(catalog) {};
	public:
		POS& operator=(const POS&) = delete;
		static POS& get_instance(const std::string& menu_path);
		Masa& get_masa(size_t id);
		void list_menu();
		void list_tables();
		void open_table(size_t id);
		void add_item(size_t table_id, std::shared_ptr<const Produs> produs, size_t quantity, const std::string& details);
		void show_table(size_t id);
		void send_order(size_t id);
		void print_receipt(size_t id, PaymentMethod payment);
		void close_table(size_t id);
		void exit();
};
