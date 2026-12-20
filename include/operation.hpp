#pragma once

#include <string>
#include <variant>
#include "pos.hpp"
#include "bon.hpp"

struct SendOrderArgs { std::size_t table_id; };
struct ShowTableArgs { std::size_t table_id; };
struct OpenTableArgs { std::size_t table_id; };
struct CloseTableArgs { std::size_t table_id; };
struct AddItemArgs { std::size_t table_id, product_id, quantity; std::string details; };
struct PrintReceiptArgs { std::size_t table_id; PaymentMethod payment; }; //todo add payment method
struct NoArgs {};

using OperationArgs = std::variant<OpenTableArgs, CloseTableArgs, AddItemArgs, PrintReceiptArgs, NoArgs>;

struct OperationInfo {
	std::string name;
	OperationArgs args;
};

class Operation {
	public:
		virtual void execute(POS& pos, const std::string& args) = 0;
		virtual ~Operation() = default;
};

class ListMenuOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

class ListTablesOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

class AddItemOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

class ShowTableOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

class SendOrderOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

class PrintReceiptOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

class OpenTableOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

class CloseTableOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

class ExitOperation : public Operation {
	public:
		void execute(POS& pos, const std::string& args) override;
};

enum class OperationError {
	InvalidOperation,
	InvalidArguments,
	ExecutionFailed,
};

