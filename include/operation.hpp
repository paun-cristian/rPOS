#pragma once

#include "pos.hpp"
#include "bon.hpp"
#include "result.hpp"

#include <string>
#include <variant>

struct SendOrderArgs { std::size_t table_id; };
struct ShowTableArgs { std::size_t table_id; };
struct OpenTableArgs { std::size_t table_id; };
struct CloseTableArgs { std::size_t table_id; };
struct AddItemArgs { std::size_t table_id, product_id, quantity; std::string details; };
struct PrintReceiptArgs { std::size_t table_id; PaymentMethod payment; };
struct NoArgs {};

using OperationArgs = std::variant<OpenTableArgs, CloseTableArgs, AddItemArgs, PrintReceiptArgs,
	SendOrderArgs, ShowTableArgs, NoArgs>;

struct OperationInfo {
	std::string name;
	OperationArgs args;
};

using OperationResult = Result<std::string, std::string>;

class Operation {
	public:
		virtual OperationResult execute(POS& pos, const OperationArgs& args) = 0;
		virtual ~Operation() = default;
};

class ListMenuOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

class ListTablesOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

class AddItemOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

class ShowTableOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

class SendOrderOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

class PrintReceiptOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

class OpenTableOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

class CloseTableOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

class ExitOperation : public Operation {
	public:
		OperationResult execute(POS& pos, const OperationArgs& args) override;
};

enum class OperationError {
	InvalidOperation,
	InvalidArguments,
	ExecutionFailed,
};

inline std::ostream& operator<<(std::ostream& os, const OperationError& error) {
	switch (error) {
		case OperationError::InvalidOperation:
			os << "InvalidOperation";
			break;
		case OperationError::InvalidArguments:
			os << "InvalidArguments";
			break;
		case OperationError::ExecutionFailed:
			os << "ExecutionFailed";
			break;
		default:
			os << "UnknownError";
			break;
	}
	return os;
}