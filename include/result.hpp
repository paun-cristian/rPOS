#pragma once

#include <stdexcept>
#include <ostream>
#include <utility>
#include <variant>

template <typename E>
struct Err {
	E value;
};

template <typename E>
Err<E> make_err(E value) {
	return Err<E>{std::move(value)};
}

template <typename T, typename E>
class Result {
	std::variant<T, Err<E>> data;

	public:
		Result(T value) : data(std::move(value)) {};
		Result(Err<E> error) : data(std::move(error)) {};

		bool is_ok() const { return std::holds_alternative<T>(data); }
		bool is_err() const { return !is_ok(); }
		explicit operator bool() const { return is_ok(); }

		const T& value() const& {
			if (is_err()) {
				throw std::logic_error("Result::value() called on an error");
			}
			return std::get<T>(data);
		}

		T&& value() && {
			if (is_err()) {
				throw std::logic_error("Result::value() called on an error");
			}
			return std::get<T>(std::move(data));
		}

		const E& error() const {
			if (is_ok()) {
				throw std::logic_error("Result::error() called on a value");
			}
			return std::get<Err<E>>(data).value;
		}

		friend std::ostream& operator<<(std::ostream& os, const Result<T, E>& result) {
			if (result.is_ok()) {
				os << result.value();
			} else {
				os << result.error();
			}
			return os;
		}
};
