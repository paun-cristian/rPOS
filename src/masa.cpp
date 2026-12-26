#include "masa.hpp"
#include "format_price.hpp"

void Masa::deschide(size_t id) {
	if (id > NUMAR_MESE || id < 1) {
		throw MasaException("Id-ul mesei nu este valid");
	}

	if (stare == StareMasa::deschisa) {
		throw MasaException("Masa este deja deschisa");
	}

	*this = Masa();
	this->id = id;
	stare = StareMasa::deschisa;
}

void Masa::inchide() {
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este deja inchisa");
	}
	if (comanda_curenta) {
		throw MasaException("Masa are o comanda nesalvata, nu se poate inchide");
	}
	if (!comenzi_trimise.empty() && !nota_emisa) {
		throw MasaException("Masa are comenzi trimise, dar nu a fost emisa nota de plata");
	}
	*this = Masa();
}

size_t Masa::adauga_produs(std::shared_ptr<const Produs> produs, std::size_t cantitate,
	const std::string& observatii)
{
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa, nu se pot adauga comenzi");
	}
	if (nota_emisa) {
		throw MasaException("Nota de plata a fost emisa, nu se mai pot adauga produse");
	}
	if (comanda_curenta) {
		comanda_curenta->adauga(std::move(produs), cantitate, observatii);
		return comanda_curenta->get_id();
	}

	Comanda comanda_noua{urmatorul_id_comanda};
	comanda_noua.adauga(std::move(produs), cantitate, observatii);
	comanda_curenta = std::move(comanda_noua);
	++urmatorul_id_comanda;
	return comanda_curenta->get_id();
}

size_t Masa::get_id() const {
	return id;
}

std::int64_t Masa::get_total_plata() const {
	std::int64_t total = 0;
	for (const auto& comanda : comenzi_trimise) {
		total += comanda.total();
	}
	if (comanda_curenta) {
		total += comanda_curenta->total();
	}
	return total;
}

void Masa::verifica_emitere_nota() const {
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa, nu se poate emite nota de plata");
	}
	if (comanda_curenta) {
		throw MasaException("Masa are o comanda netrimisa, nu se poate emite nota de plata");
	}
	if (comenzi_trimise.empty()) {
		throw MasaException("Masa nu are comenzi trimise, nu se poate emite nota de plata");
	}
	if (nota_emisa) {
		throw MasaException("Nota de plata a fost deja emisa pentru aceasta masa");
	}
}

void Masa::show_masa(std::ostream& out) const {
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa");
	}
	out << "Stare: " << (stare == StareMasa::deschisa ? "Deschisa" : "Inchisa") << "\n";

	if (comanda_curenta) {
		comanda_curenta->list_comanda(out);
	} else if (!comenzi_trimise.empty()) {
		comenzi_trimise.back().list_comanda(out);
	} else {
		out << "Masa nu are comenzi\n";
		return;
	}
	out << "Total masa: " << format_price(get_total_plata()) << "\n";
}

const Comanda& Masa::trimite_comanda() {
	if (stare == StareMasa::inchisa) {
		throw MasaException("Masa este inchisa, nu se poate trimite comanda");
	}
	if (!comanda_curenta) {
		throw MasaException("Nu exista comanda curenta pentru a fi trimisa");
	}
	comanda_curenta->trimite();
	comenzi_trimise.push_back(std::move(*comanda_curenta));
	comanda_curenta.reset();
	return comenzi_trimise.back();
}