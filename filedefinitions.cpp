#include "filedefinitions.h"

std::shared_ptr<char> read_whole_file(const std::string& filename) {
	if (!std::filesystem::exists(filename)) {
		std::cerr << "File " << filename << " does not exist." << std::endl;
		return nullptr;
	}

	const size_t filesize = std::filesystem::file_size(filename);
	std::ifstream file(filename, std::ios::binary);

	if (!file.is_open() || !filesize) {
		std::cerr << "File " << filename << " is invalid." << std::endl;
		std::cerr << "Size = " << filesize << "." << std::endl;
		return nullptr;
	}

	std::shared_ptr<char> data(new char[filesize], std::default_delete<char[]>());
	if (!data) {
		std::cerr << "Failed to allocate file buffer for " << filename << "." << std::endl;
		return nullptr;
	}

	file.read(data.get(), filesize);
	return data;
}
