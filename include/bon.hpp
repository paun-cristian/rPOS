#pragma once

#include "produs.hpp"
#include <memory>
#include <utility>
#include <vector>

enum class PaymentMethod {
	Cash,
	Card,
};

class Bon {
	public:
		virtual ~Bon() = default;
		virtual void print() const = 0;

};

class BonBar : public Bon {
	private:
		std::vector<std::shared_ptr<const Produs>> items;
	public:
		explicit BonBar(std::vector<std::shared_ptr<const Produs>> items_received);
		void print() const override;
};

class BonBucatarie : public Bon {
	private:
		std::vector<std::shared_ptr<const Produs>> items;
	public:
		explicit BonBucatarie(std::vector<std::shared_ptr<const Produs>> items_received);
		void print() const override;
};

class BonPlata : public Bon {
	PaymentMethod payment_method;
	public:
		explicit BonPlata(PaymentMethod payment_method, BonPlata& bp, BonBucatarie& bb);
		void print() const override;
};
