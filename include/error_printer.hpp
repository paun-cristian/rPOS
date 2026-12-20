#pragma once

#include <iostream>
#include <string>

class ErrorPrinter {
	public:
		virtual ~ErrorPrinter() = default;
		virtual void report(const std::string& message) = 0;
		virtual ErrorPrinter& get_instance() = 0;
};

class StderrErrorPrinter final : public ErrorPrinter {
	public:
		StderrErrorPrinter& get_instance() {
			static StderrErrorPrinter instance;
			return instance;
		}
		void report(const std::string& message) override {
			std::cerr << message << '\n';
		}
};
