#include "bon.hpp"
#include "result.hpp"
#include "error_reporter.hpp"

#include <fstream>


class BonWriter {
	private:
		std::filesystem::path& app_path;
		explicit BonWriter(std::filesystem::path& app_path) : app_path(app_path) {};
	public:
		static BonWriter create(std::filesystem::path& app_path) {
			static BonWriter instance(app_path);
			return instance;
		};
		Result<std::filesystem::path, std::string> write_bon(const std::shared_ptr<const Bon>& bon);
};
