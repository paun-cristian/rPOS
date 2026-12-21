#pragma once

#include "produs.hpp"
#include "bonException.hpp"

#include <filesystem>
#include <memory>
#include <utility>
#include <vector>

enum class PaymentMethod {
	Cash,
	Card,
};

struct LinieBon {
	std::shared_ptr<const Produs> produs;
	std::size_t cantitate;
	std::string& observatii;

	std::int64_t total() const { return produs->get_pret() * static_cast<std::int64_t>(cantitate); }
	friend std::ostream& operator<<(std::ostream& os, const LinieBon& linie) {
		os << linie.produs->get_nume()
			<< " x" << linie.cantitate
			<< linie.observatii
			<< " Total: " << linie.total()
			<< "\n";
		return os;
	}
};

class Bon {
	protected:
		std::size_t table_id{0};
		std::vector<LinieBon> items;
		std::filesystem::path file_path{"printers"};
	public:
		std::filesystem::path get_subdirectory_path() const {
			return file_path / subdirectory();
		};
		std::filesystem::path get_file_path() const { 
			return get_subdirectory_path() / file_name();
		};
		virtual ~Bon() = default;
		virtual std::string subdirectory() const = 0;
		virtual std::string file_name() const = 0;
		friend std::ostream& operator<<(std::ostream& os, const Bon& bon) {
			for (const auto& linie : bon.items) {
				os << linie;
			}
			return os;
		};
};

class BonBar : public Bon {
	private:
		std::size_t order_id{0};
	public:
		explicit BonBar(std::vector<std::shared_ptr<const Produs>> items_received);
		std::string subdirectory() const override { return "bar"; };
		std::string file_name() const override {
			return std::string("table_") + std::to_string(table_id)
				+ std::string("_order_") + std::to_string(order_id); 
		};
};

class BonBucatarie : public Bon {
	private:
		std::size_t order_id{0};
	public:
		explicit BonBucatarie(std::vector<std::shared_ptr<const Produs>> items_received);
		std::string subdirectory() const override { return "kitchen"; };
		std::string file_name() const override {
			return std::string("table_") + std::to_string(table_id)
				+ std::string("_order_") + std::to_string(order_id);
		};
};

class BonPlata : public Bon {
	private:
		PaymentMethod payment_method;
	public:
		explicit BonPlata(PaymentMethod payment_method, BonPlata& bp, BonBucatarie& bb);
		std::string subdirectory() const override { return "receipts"; };
		std::string file_name() const override {
			return std::string("table_") + std::to_string(table_id)
				+ std::string("_receipt");
		};
};
