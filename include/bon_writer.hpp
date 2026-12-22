#pragma once

#include "bon.hpp"
#include "result.hpp"

#include <filesystem>
#include <fstream>


class BonWriter {
	private:
		const std::filesystem::path app_path;
		explicit BonWriter(const std::filesystem::path& app_path) : app_path(app_path) {};
	public:
		static BonWriter& create(const std::filesystem::path& app_path) {
			static BonWriter instance(app_path);
			return instance;
		};
		Result<std::filesystem::path, std::string> write_bon(const std::shared_ptr<const Bon>& bon);
};
