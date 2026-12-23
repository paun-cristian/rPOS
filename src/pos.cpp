#include "pos.hpp"

#include <utility>

POS& POS::get_instance(const std::filesystem::path& menu_path, ErrorReporter& errors,
	PrintService& print_service) {
	try {
		static POS instance(Catalog::get_instance(menu_path, errors), print_service);
		return instance;
	} catch (const std::exception& e) {
		throw std::runtime_error("Eroare la crearea instantei POS: " + std::string(e.what()));
	}
}

Masa& POS::get_masa(size_t id) {
	if (id < 1 || id > NUMAR_MESE) {
		throw MasaException("ID-ul mesei este in afara intervalului valid.");
	}
	return mese[id - 1];
}

void POS::list_menu(std::ostream& out) {
	catalog.list_menu(out);
}

void POS::list_tables(std::ostream& out) {
	out << "Lista meselor deschise:\n";
	bool exista = false;
	for (const auto& masa : mese) {
		if (masa.is_deschisa()) {
			out << "Masa ID: " << masa.get_id() << "\n";
			exista = true;
		}
	}
	if (!exista) {
		out << "Nu exista mese deschise\n";
	}
}

void POS::open_table(size_t id) {
	this->get_masa(id).deschide(id);
}

void POS::close_table(size_t id) {
	this->get_masa(id).inchide();
}

size_t POS::add_item(size_t table_id, std::shared_ptr<const Produs> produs, size_t quantity, const std::string& details) {
	return this->get_masa(table_id).adauga_produs(produs, quantity, details);
}

void POS::show_table(size_t id, std::ostream& out) {
	this->get_masa(id).show_masa(out);
}

const Comanda& POS::send_order(size_t id) {
	const Comanda& comanda = this->get_masa(id).trimite_comanda();
	for (auto& bon : creeaza_bonuri_comanda(comanda, id)) {
		print_service.submit(std::move(bon));
	}
	return comanda;
}

std::int64_t POS::print_receipt(size_t id, [[maybe_unused]] PaymentMethod payment) {
	if (this->get_masa(id).payment_available() == false) {
		throw MasaException("Masa nu are comenzi disponibile pentru a genera bonul de plata.");
	}
	this->get_masa(id).marcheaza_nota_emisa();
	return this->get_masa(id).get_total_plata();
}