#pragma once

#include "bon.hpp"
#include "bon_writer.hpp"
#include "error_reporter.hpp"
#include "result.hpp"

#include <condition_variable>
#include <filesystem>
#include <memory>
#include <mutex>
#include <queue>
#include <string>
#include <thread>

#define THREAD_NUMBER 1

using PrintResult = Result<std::filesystem::path, std::string>;

class PrintService {
	std::mutex mutex;
	std::condition_variable condition;
	std::queue<std::shared_ptr<const Bon>> bons;
	std::queue<PrintResult> results;
	bool is_printing{false};
	BonWriter& bon_writer;
	LogFileErrorReporter log;
	std::vector<std::thread> worker_threads;
	std::thread worker;

	PrintService(BonWriter& writer, const std::filesystem::path& log_path);
	void start();

	public:
		static PrintService& get_instance(BonWriter& writer, const std::filesystem::path& log_path);
		~PrintService();
		PrintService(const PrintService&) = delete;
		PrintService& operator=(const PrintService&) = delete;

		void worker_function();
		void submit(std::shared_ptr<const Bon> bon);
		void log_bons(std::unique_lock<std::mutex>& lock);
		void log_results();
		void stop();
};
