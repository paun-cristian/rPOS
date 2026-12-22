#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

class ErrorReporter {
	public:
		virtual ~ErrorReporter() = default;
		virtual void report(const std::string& message) = 0;
};

class StderrErrorReporter final : public ErrorReporter {
	public:
		void report(const std::string& message) override {
			std::cerr << message << '\n';
		}
};

class LogFileErrorReporter final : public ErrorReporter {
	private:
		std::filesystem::path log_file_path;
	public:
		LogFileErrorReporter(const std::filesystem::path& path) : log_file_path(path) {}
		void report(const std::string& message) override {
			std::ofstream log_file(log_file_path, std::ios::app);
			if (log_file.is_open()) {
				log_file << message << '\n';
			} else {
				std::cerr << "Failed to open log file: " << log_file_path.string() << '\n';
			}
		}
};
