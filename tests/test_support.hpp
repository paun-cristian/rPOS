#pragma once

#include "error_reporter.hpp"

#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

class CollectingErrorReporter : public ErrorReporter {
	public:
		void report(const std::string& message) override {
			messages_.push_back(message);
		}
		const std::vector<std::string>& messages() const { return messages_; }

	private:
		std::vector<std::string> messages_;
};

inline void require(bool condition, const std::string& message) {
	if (condition == false) {
		throw std::runtime_error(message);
	}
}

template <typename E> // Verify that the provided action throws correctly an exception of type E
void require_throws(const std::function<void()>& action, const std::string& message) {
	try {
		action();
	} catch (const E&) {
		return;
	}
	throw std::runtime_error("expected exception: " + message);
}
