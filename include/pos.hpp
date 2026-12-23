#pragma once

#include "catalog.hpp"
#include "masa.hpp"
#include "error_reporter.hpp"
#include "bon.hpp"
#include "print_service.hpp"

#include <ostream>
#include <vector>

class POS {
	private:
		Catalog& catalog;
		PrintService& print_service;
		std::vector<Masa> mese{NUMAR_MESE};
		POS(Catalog& catalog, PrintService& print_service)
			: catalog(catalog), print_service(print_service) {};
	public:
		POS(const POS&) = delete;
		POS& operator=(const POS&) = delete;
		
		static POS& get_instance(const std::filesystem::path& menu_path, ErrorReporter& errors,
			PrintService& print_service);
		Masa& get_masa(size_t id);
		std::shared_ptr<const Produs> get_produs(size_t id) const { return catalog.get_produs(id); };
		void list_menu(std::ostream& out);
		void list_tables(std::ostream& out);
		void open_table(size_t id);
		size_t add_item(size_t table_id, std::shared_ptr<const Produs> produs, size_t quantity, const std::string& details);
		void show_table(size_t id, std::ostream& out);
		const Comanda& send_order(size_t id);
		std::int64_t print_receipt(size_t id, PaymentMethod payment);
		void close_table(size_t id);
};
