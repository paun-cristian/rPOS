#include "print_service.hpp"

PrintService::PrintService(BonWriter& writer, const std::filesystem::path& log_path)
	: bon_writer(writer), log(log_path)
{
	PrintService::start();
}

PrintService::~PrintService() {
	stop();
}

PrintService& PrintService::get_instance(BonWriter& bon_writer, const std::filesystem::path& log_file_path) {
	static PrintService instance(bon_writer, log_file_path);
	return instance;
}

void PrintService::start() {
	is_printing = true;

	for (int i = 0; i < THREAD_NUMBER; ++i) {
		worker_threads.emplace_back(&PrintService::worker_function, this);
	}
}

void PrintService::submit(std::unique_ptr<const Bon> bon) {
	std::lock_guard<std::mutex> lock(mutex);
	bons.push(std::move(bon));
	condition.notify_one();
}

void PrintService::log_bons(std::unique_lock<std::mutex>& lock) {
	while (!bons.empty()) {
		auto bon = std::move(bons.front());
		bons.pop();
		lock.unlock();
		PrintResult result = bon_writer.write_bon(bon);
		lock.lock();
		if (result.is_ok()) {
			log.report("Successfully wrote bon to file: " + result.value().string());
		} else {
			log.report("Failed to write bon: " + result.error());
		}
		results.push(std::move(result));
	}
}

std::queue<PrintResult> PrintService::take_results() {
	std::queue<PrintResult> taken;
	std::lock_guard<std::mutex> lock(mutex);
	std::swap(taken, results);
	return taken;
}

void PrintService::worker_function() {
	std::unique_lock<std::mutex> lock(mutex);
	while (true) {
		while (is_printing == true && bons.empty()) {
			condition.wait(lock);
		}
		if (bons.empty()) {
			break;
		}
		log_bons(lock);
	}
}

void PrintService::stop() {
	{
		std::lock_guard<std::mutex> lock(mutex);
		is_printing = false;
	}
	condition.notify_all();

	for (auto& thread : worker_threads) {
		if (thread.joinable()) {
			thread.join();
		}
	}
}