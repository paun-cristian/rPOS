#include "bon_writer.hpp"

Result<std::filesystem::path, std::string> BonWriter::write_bon(const std::shared_ptr<const Bon>& bon) {
	std::filesystem::path folder_path = app_path / bon->get_subdirectory_path();

	try {
		std::filesystem::create_directories(folder_path);
	} catch (const std::exception& e) {
		return make_err(std::string(e.what()));
	}

	std::ofstream output_file;
	try {
		std::filesystem::path base_path = app_path / bon->get_file_path();
		std::filesystem::path file_path = base_path;
		file_path += ".txt";

		for (int i = 1; std::filesystem::exists(file_path); ++i) {
			file_path = base_path;
			file_path += "_copy_" + std::to_string(i) + ".txt";
		}

		output_file.open(file_path);
		if (!output_file.is_open()) {
			return make_err("Failed to open file for writing: " + file_path.string());
		}

		output_file << *(bon.get());
		output_file.close();
		if (!output_file) {
			return make_err("Failed to write file: " + file_path.string());
		}

		return Result<std::filesystem::path, std::string>(file_path);
	} catch (const std::exception& e) {
		return make_err(std::string(e.what()));
	}
}
