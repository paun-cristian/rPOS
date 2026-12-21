#pragma once

#include <iostream>
#include <string>

class ErrorReporter {
	public:
		virtual ~ErrorReporter() = default;
		virtual void report(const std::string& message) = 0;
		virtual ErrorReporter& get_instance() = 0;
};

class StderrErrorReporter final : public ErrorReporter {
	public:
		StderrErrorReporter& get_instance() {
			static StderrErrorReporter instance;
			return instance;
		}
		void report(const std::string& message) override {
			std::cerr << message << '\n';
		}
};
