#pragma once

#include "error_reporter.hpp"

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
	if (!condition) {
		throw std::runtime_error(message);
	}
}
