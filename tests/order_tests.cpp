#include "bon.hpp"
#include "comanda.hpp"
#include "masa.hpp"
#include "pozitie_comanda.hpp"
#include "test_support.hpp"

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

void require_throws_with(const std::function<void()>& action, const std::string& expected, const std::string& label) {
	try {
		action();
	} catch (const MasaException& error) {
		const std::string message = error.what();
		require(message.find(expected) != std::string::npos,
			label + ": expected message '" + expected + "', got '" + message + "'");
		return;
	}
	throw std::runtime_error("expected MasaException: " + label);
}

std::string text(const Bon& bon) {
	std::ostringstream out;
	out << bon;
	return out.str();
}

bool contains(const std::string& haystack, const std::string& needle) {
	return haystack.find(needle) != std::string::npos;
}

std::shared_ptr<const Produs> produs(std::size_t id, const std::string& nume, CategorieProdus categorie,
	std::int64_t pret, bool disponibil = true)
{
	return std::make_shared<const Produs>(id, nume, categorie, pret, disponibil);
}

const auto bruschetta = produs(1, "Bruschetta", CategorieProdus::starter, 1800);
const auto pizza = produs(2, "Pizza", CategorieProdus::main, 3200);
const auto tiramisu = produs(3, "Tiramisu", CategorieProdus::dessert, 2200);
const auto cola = produs(4, "Cola", CategorieProdus::drink, 900);
const auto paste = produs(5, "Paste", CategorieProdus::main, 2800);
const auto apa = produs(6, "Apa", CategorieProdus::drink, 500);
const auto indisponibil = produs(7, "Supa", CategorieProdus::starter, 1500, false);

void test_pozitie_comanda() {
	require_throws<ComandaException>([] { PozitieComanda p{nullptr, 1, ""}; }, "null product");
	require_throws<ComandaException>([] { PozitieComanda p{pizza, 0, ""}; }, "zero quantity");

	PozitieComanda pozitie{pizza, 2, "fara ceapa"};
	require(pozitie.total() == 6400, "line total uses catalog price");
	require(pozitie.same_as(pizza, "fara ceapa"), "same product and notes");
	require(!pozitie.same_as(pizza, ""), "different notes");
	require(!pozitie.same_as(paste, "fara ceapa"), "different product");

	pozitie.adauga_cantitate(3);
	require(pozitie.get_cantitate() == 5, "quantity is added");
}

void test_comanda() {
	Comanda comanda{1};
	comanda.adauga(cola, 1, "fara gheata");
	comanda.adauga(pizza, 1, "");
	comanda.adauga(cola, 2, "fara gheata");
	comanda.adauga(cola, 1, "");

	const auto& pozitii = comanda.get_pozitii();
	require(pozitii.size() == 3, "merge same product and notes, keep different notes apart");
	require(pozitii[0].get_produs() == cola && pozitii[0].get_cantitate() == 3, "merged quantity on first line");
	require(pozitii[1].get_produs() == pizza, "insertion order kept");
	require(pozitii[2].get_produs() == cola && pozitii[2].get_observatii().empty(), "different notes, new line");
	require(comanda.total() == 3 * 900 + 3200 + 900, "order total");

	require_throws<ComandaException>([&] { comanda.adauga(indisponibil, 1, ""); }, "unavailable product");
	require_throws<ComandaException>([&] { comanda.adauga(nullptr, 1, ""); }, "null product in order");

	Comanda goala{2};
	require_throws<ComandaException>([&] { goala.trimite(); }, "empty order can't be sent");

	comanda.trimite();
	require(comanda.is_trimisa(), "order is sent");
	require_throws<ComandaException>([&] { comanda.trimite(); }, "order sent twice");
	require_throws<ComandaException>([&] { comanda.adauga(pizza, 1, ""); }, "add after send");
}

void test_masa() {
	Masa masa;
	require_throws<MasaException>([&] { masa.adauga_produs(pizza, 1, ""); }, "add on closed table");

	masa.deschide(1);
	require_throws<MasaException>([&] { masa.trimite_comanda(); }, "send with no current order");

	require_throws<ComandaException>([&] { masa.adauga_produs(indisponibil, 1, ""); }, "unavailable product");
	require(masa.get_comanda_curenta() == std::nullopt, "rejected product leaves no empty order");

	masa.adauga_produs(pizza, 1, "");
	masa.adauga_produs(cola, 2, "");
	require(masa.get_comanda_curenta() != std::nullopt, "current order exists");
	require(masa.get_comanda_curenta().value().get_id() == 1, "first order has id 1, rejected add consumed no id");
	require(masa.get_comanda_curenta().value().get_pozitii().size() == 2, "both adds in the same order");
	require(!masa.payment_available(), "no receipt while an order is unsent");

	const Comanda& trimisa = masa.trimite_comanda();
	require(trimisa.get_id() == 1 && trimisa.is_trimisa(), "sent order returned");
	require(masa.get_comanda_curenta() == std::nullopt, "no current order after send");
	require(masa.payment_available(), "receipt possible after send");

	masa.adauga_produs(tiramisu, 1, "");
	require(masa.get_comanda_curenta().value().get_id() == 2, "next add after send creates order 2");
	require(masa.get_total_plata() == 3200 + 2 * 900 + 2200, "table total includes the unsent order");
	require(!masa.payment_available(), "no receipt with a new unsent order");

	Masa alta;
	alta.deschide(2);
	alta.adauga_produs(apa, 1, "");
	require(alta.get_comanda_curenta().value().get_id() == 1, "other table has its own order ids");
	require(alta.get_total_plata() == 500, "other table total is independent");
	require(masa.get_total_plata() == 3200 + 2 * 900 + 2200, "first table total unchanged");

	Masa reutilizata;
	reutilizata.deschide(3);
	reutilizata.adauga_produs(pizza, 1, "");
	reutilizata.trimite_comanda();
	require_throws<MasaException>([&] { reutilizata.inchide(); }, "close with sent orders needs a receipt");
	reutilizata.marcheaza_nota_emisa();
	reutilizata.inchide();
	reutilizata.deschide(3);
	require(reutilizata.get_comenzi_trimise().empty(), "reopened table has no old orders");
	require(reutilizata.get_total_plata() == 0, "reopened table total is reset");
	reutilizata.adauga_produs(cola, 1, "");
	require(reutilizata.get_comanda_curenta().value().get_id() == 1, "reopened table restarts order ids at 1");
}

void test_bonuri() {
	Comanda comanda{3};
	comanda.adauga(tiramisu, 1, "");
	comanda.adauga(cola, 1, "fara gheata");
	comanda.adauga(pizza, 1, "");
	comanda.adauga(bruschetta, 2, "");
	comanda.adauga(apa, 1, "");
	comanda.adauga(paste, 1, "");

	BonBar bar{comanda, 10};
	require(bar.get_items().size() == 2, "bar gets only drinks");
	require(bar.get_items()[0].produs == cola && bar.get_items()[1].produs == apa, "bar keeps insertion order");
	require(bar.get_items()[0].observatii == "fara gheata", "bar line keeps notes");
	require(bar.get_items()[0].produs.get() == cola.get(), "bon line references the catalog product instance");
	require(bar.file_name() == "table_10_order_3", "bar file name");

	BonBucatarie bucatarie{comanda, 10};
	const auto& items = bucatarie.get_items();
	require(items.size() == 4, "kitchen gets all non-drinks");
	require(items[0].produs == bruschetta, "starter first");
	require(items[1].produs == pizza && items[2].produs == paste, "mains in insertion order");
	require(items[3].produs == tiramisu, "dessert last");
	require(bucatarie.file_name() == "table_10_order_3", "kitchen file name");

	require(bon::creeaza_bonuri_comanda(comanda, 10).size() == 2, "mixed order gives kitchen and bar bons");

	Comanda doar_bauturi{1};
	doar_bauturi.adauga(cola, 1, "");
	const auto bonuri = bon::creeaza_bonuri_comanda(doar_bauturi, 5);
	require(bonuri.size() == 1, "drinks-only order gives exactly one bon");
	require(bonuri[0]->subdirectory() == "bar", "the only bon is the bar bon");

	require(contains(text(bucatarie), "Bon bucatarie - Masa 10, Comanda 3"), "kitchen header: " + text(bucatarie));
	require(contains(text(bar), "Bon bar - Masa 10, Comanda 3"), "bar header: " + text(bar));
	require(contains(text(bar), "Total: 9.00"), "line total is formatted: " + text(bar));
}

void test_nota_dupa_emitere() {
	Masa masa;
	require_throws_with([&] { masa.verifica_emitere_nota(); }, "Masa este inchisa, nu se poate emite", "receipt on closed table");
	require_throws_with([&] { std::ostringstream out; masa.show_masa(out); }, "Masa este inchisa", "show closed table");

	masa.deschide(7);
	require_throws_with([&] { masa.verifica_emitere_nota(); }, "Masa nu are comenzi trimise", "receipt with no orders");

	masa.adauga_produs(pizza, 1, "");
	require_throws_with([&] { masa.verifica_emitere_nota(); }, "Masa are o comanda netrimisa", "receipt with unsent order");
	require(!masa.payment_available(), "no receipt with an unsent order");

	masa.trimite_comanda();
	masa.verifica_emitere_nota();
	require(masa.payment_available(), "receipt possible after send");
	masa.marcheaza_nota_emisa();

	require_throws_with([&] { masa.verifica_emitere_nota(); }, "Nota de plata a fost deja emisa", "second receipt");
	require(!masa.payment_available(), "no second receipt");
	require_throws_with([&] { masa.adauga_produs(cola, 1, ""); }, "nu se mai pot adauga produse", "add after receipt");
	require(masa.get_comanda_curenta() == std::nullopt, "add after receipt creates no order");
	masa.inchide();
}

void test_nota_de_plata() {
	Comanda prima{1};
	prima.adauga(bruschetta, 1, "");
	prima.adauga(cola, 2, "fara gheata");
	Comanda a_doua{2};
	a_doua.adauga(tiramisu, 1, "");
	const std::vector<Comanda> comenzi{prima, a_doua};

	BonPlata nota{comenzi, 10, PaymentMethod::Card};
	require(nota.get_items().size() == 3, "receipt has the lines of every order");
	require(nota.get_items()[0].produs == bruschetta && nota.get_items()[2].produs == tiramisu, "receipt keeps order sequence");
	require(nota.file_name() == "table_10_receipt", "receipt file name");

	const std::string continut = text(nota);
	require(contains(continut, "Nota de plata - Masa 10"), "receipt header: " + continut);
	require(contains(continut, "Total: 58.00"), "receipt total 18.00 + 2x9.00 + 22.00: " + continut);
	require(contains(continut, "Metoda de plata: Card"), "receipt payment method: " + continut);

	auto numerar = bon::creeaza_bon_plata(comenzi, 4, PaymentMethod::Cash);
	require(numerar && contains(text(*numerar), "Metoda de plata: Numerar"), "one cash receipt from creeaza_bon_plata");
}

}

int main() {
	try {
		test_pozitie_comanda();
		test_comanda();
		test_masa();
		test_bonuri();
		test_nota_dupa_emitere();
		test_nota_de_plata();
	} catch (const std::exception& error) {
		std::cerr << "FAIL: " << error.what() << '\n';
		return 1;
	}
	std::cout << "order_tests: all passed\n";
	return 0;
}
