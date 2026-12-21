#include "catalogExceptions.hpp"
#include "parser.hpp"
#include "test_support.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool contains(const std::string& text, const std::string& part) {
	return text.find(part) != std::string::npos;
}

void test_collecting_reporter() {
	CollectingErrorReporter reporter;
	reporter.report("first");
	reporter.report("second");
	require(reporter.messages() == std::vector<std::string>{"first", "second"},
		"collecting reporter should keep messages in order");
}

void test_split_csv_line() {
	using Fields = std::vector<std::string>;
	require(parser::split_csv_line("1,Cafea,drink,1850,true") == Fields{"1", "Cafea", "drink", "1850", "true"},
		"split: normal row");
	require(parser::split_csv_line("a,,c,") == Fields{"a", "", "c", ""}, "split: empty fields");
	require(parser::split_csv_line("a,b\r") == Fields{"a", "b"}, "split: trailing CR removed");
}

void test_parse_positive_integer() {
	require(parser::parse_positive_integer("1") == 1, "integer: 1");
	require(parser::parse_positive_integer("1850") == 1850, "integer: 1850");
	require(!parser::parse_positive_integer("0"), "integer: 0 rejected");
	require(!parser::parse_positive_integer("-1"), "integer: -1 rejected");
	require(!parser::parse_positive_integer("12abc"), "integer: 12abc rejected");
	require(!parser::parse_positive_integer("1.5"), "integer: 1.5 rejected");
	require(!parser::parse_positive_integer(""), "integer: empty rejected");
	require(!parser::parse_positive_integer(" 1"), "integer: leading space rejected");
	require(!parser::parse_positive_integer("99999999999999999999"), "integer: overflow rejected");
}

void test_parse_bool() {
	require(parser::parse_bool("true") == true, "bool: true");
	require(parser::parse_bool("false") == false, "bool: false");
	require(!parser::parse_bool("True"), "bool: True rejected");
	require(!parser::parse_bool("yes"), "bool: yes rejected");
}

void test_result() {
	Result<int, std::string> ok{42};
	require(ok.is_ok() && static_cast<bool>(ok) && ok.value() == 42, "result: ok holds value");

	Result<int, std::string> err{make_err(std::string("bad"))};
	require(err.is_err() && !err && err.error() == "bad", "result: err holds error");

	Result<std::string, std::string> same_ok{std::string("value")};
	Result<std::string, std::string> same_err{make_err(std::string("error"))};
	require(same_ok.is_ok() && same_ok.value() == "value", "result: T == E, ok side");
	require(same_err.is_err() && same_err.error() == "error", "result: T == E, err side");

	bool threw = false;
	try {
		(void)err.value();
	} catch (const std::logic_error&) {
		threw = true;
	}
	require(threw, "result: value() on an error throws");
}

void test_parse_menu_row() {
	const auto valid = parser::parse_menu_row({"2", "Pizza Margherita", "main", "3200", "true"});
	require(valid.is_ok(), "row: valid row accepted");
	require(valid.value()->get_id() == 2, "row: id");
	require(valid.value()->get_nume() == "Pizza Margherita", "row: name");
	require(valid.value()->get_pret() == 3200, "row: price in cents");

	const auto unavailable = parser::parse_menu_row({"3", "Tiramisu", "dessert", "2200", "false"});
	require(unavailable.is_ok(), "row: unavailable product is still loaded");

	struct Case {
		std::vector<std::string> fields;
		std::string expected_in_error;
	};
	const std::vector<Case> invalid{
		{{"1", "Cafea", "drink", "1850"}, "columns"},
		{{"0", "Cafea", "drink", "1850", "true"}, "ID"},
		{{"x", "Cafea", "drink", "1850", "true"}, "ID"},
		{{"1", "", "drink", "1850", "true"}, "Name"},
		{{"1", "Cafea", "snack", "1850", "true"}, "Category"},
		{{"1", "Cafea", "drink", "18.50", "true"}, "price_cents"},
		{{"1", "Cafea", "drink", "-5", "true"}, "price_cents"},
		{{"1", "Cafea", "drink", "1850", "yes"}, "Available"},
	};
	for (const auto& c : invalid) {
		const auto result = parser::parse_menu_row(c.fields);
		require(result.is_err(), "row: invalid row must not produce a product (" + c.expected_in_error + ")");
		require(contains(result.error(), c.expected_in_error),
			"row: error should mention '" + c.expected_in_error + "', got: " + result.error());
	}
}

void require_throws_catalog(const std::string& menu_text, const std::string& label) {
	std::istringstream input{menu_text};
	CollectingErrorReporter errors;
	try {
		parser::load_menu(input, errors);
	} catch (const CatalogException&) {
		return;
	}
	throw std::runtime_error("load_menu should throw CatalogException: " + label);
}

void test_load_menu_header() {
	require_throws_catalog("", "empty input");
	require_throws_catalog("id,nume,categorie,pret,disponibilitate\n1,Cafea,drink,1850,true\n", "wrong header");
	require_throws_catalog("1,Cafea,drink,1850,true\n", "header missing");

	std::istringstream crlf{"id,name,category,price_cents,available\r\n1,Cafea,drink,1850,true\r\n"};
	CollectingErrorReporter errors;
	const auto produse = parser::load_menu(crlf, errors);
	require(produse.size() == 1 && errors.messages().empty(), "load: CRLF file is accepted");
}

void test_load_menu_mixed_rows() {
	std::istringstream input{
		"id,name,category,price_cents,available\n"
		"1,Bruschetta,starter,1800,true\n"
		"2,Pizza,main,abc,true\n"
		"\n"
		"3,Tiramisu,dessert,2200,false\n"
		"4,Cola,soda,900,true\n"
		"1,Supa,starter,1500,true\n"
		"5,Bruschetta,main,1000,true\n"
		"6,Apa,drink,500,true\n"
	};
	CollectingErrorReporter errors;
	const auto produse = parser::load_menu(input, errors);

	require(produse.size() == 3, "load: only valid rows are kept, got " + std::to_string(produse.size()));
	require(produse[0]->get_id() == 1 && produse[1]->get_id() == 3 && produse[2]->get_id() == 6,
		"load: valid rows kept in file order");
	require(produse[0]->get_nume() == "Bruschetta", "load: first row wins for duplicates");

	const auto& messages = errors.messages();
	require(messages.size() == 4, "load: one error per rejected row, got " + std::to_string(messages.size()));
	require(contains(messages[0], "line 3:") && contains(messages[0], "price_cents"), "load: " + messages[0]);
	require(contains(messages[1], "line 6:") && contains(messages[1], "Category"), "load: " + messages[1]);
	require(contains(messages[2], "line 7:") && contains(messages[2], "duplicate id"), "load: " + messages[2]);
	require(contains(messages[3], "line 8:") && contains(messages[3], "duplicate name"), "load: " + messages[3]);
}

}

int main() {
	try {
		test_collecting_reporter();
		test_split_csv_line();
		test_parse_positive_integer();
		test_parse_bool();
		test_result();
		test_parse_menu_row();
		test_load_menu_header();
		test_load_menu_mixed_rows();
	} catch (const std::exception& error) {
		std::cerr << "FAIL: " << error.what() << '\n';
		return 1;
	}
	std::cout << "menu_parser_tests: all passed\n";
	return 0;
}
