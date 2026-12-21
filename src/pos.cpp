#include "pos.hpp"

POS& POS::get_instance(const std::string& menu_path, const std::filesystem::path& app_path) {
	try {
		static POS instance(Catalog::get_instance(menu_path), app_path);
		return instance;
	} catch (const std::exception& e) {
		throw std::runtime_error("Eroare la crearea instantei POS: " + std::string(e.what()));
	}
}

Masa& POS::get_masa(size_t id) {
	if (id >= NUMAR_MESE) {
		throw MasaException("ID-ul mesei este in afara intervalului valid.");
	}
	return mese[id];
}

void POS::list_menu() {
	catalog.list_menu();
}

void POS::list_tables() {
	std::cout << "Lista meselor:\n";
	for (const auto& masa : mese) {
		if (masa.is_deschisa() == true) {
			std::cout << "Masa ID: " << masa.get_id() << ", Stare: Deschisa, Total Plata: " << masa.get_total_plata() / 100.0 << "\n";
		} else {
			std::cout << "Masa ID: " << masa.get_id() << ", Stare: Inchisa\n";
		}
	}
}

void POS::open_table(size_t id) {
	mese[id].deschide(id);
}

void POS::close_table(size_t id) {
	mese[id].inchide();
}

void POS::add_item(size_t table_id, std::shared_ptr<const Produs> produs, size_t quantity, const std::string& details) {
	mese[table_id].adauga_produs(produs, quantity, details);
}

void POS::show_table(size_t id) {
	mese[id].show_masa();
}

void POS::send_order(size_t id) {
	// Implementarea trimiterii comenzii către bucătărie sau bar
	const Comanda& comanda = mese[id].trimite_comanda();
	auto bonuri = creeaza_bonuri_comanda(comanda, id);
	(void)bonuri;
	std::cout << "Comanda pentru masa " << id << " a fost trimisa.\n";
}

void POS::print_receipt(size_t id, PaymentMethod payment) {
	// Implementarea generării bonului de plată
	if (mese[id].payment_available() == false) {
		throw MasaException("Masa nu are comenzi disponibile pentru a genera bonul de plata.");
	}
	std::cout << "Bonul de plata pentru masa " << id << " a fost generat. Metoda de plata: "
			  << (payment == PaymentMethod::Cash ? "Numerar" : "Card") << ".\n";
}

void POS::exit() {
	std::cout << "Iesire din aplicatie.\n";
	std::exit(0);
}