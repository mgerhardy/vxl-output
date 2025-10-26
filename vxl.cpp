#include "vxl.h"
#include <cstring>

vxl::vxl(const std::string& filename) : vxl() {
	load(filename);
}

bool vxl::load(const std::string& filename) {
	auto data = read_whole_file(filename);
	return load(data.get());
}

bool vxl::load(const void* data) {
	if (!data) {
		return false;
	}

	purge();

	byte* floating_cur = reinterpret_cast<byte*>(const_cast<void*>(data));

	memcpy(&_fileheader, floating_cur, sizeof _fileheader);

	size_t limb_count = _fileheader.limb_count;
	_headers.resize(limb_count);
	_tailers.resize(limb_count);

	floating_cur += sizeof _fileheader;
	memcpy(_headers.data(), floating_cur, limb_count * sizeof(vxl_limb_header));

	floating_cur += limb_count * sizeof(vxl_limb_header) + _fileheader.body_size;
	memcpy(_tailers.data(), floating_cur, limb_count * sizeof(vxl_limb_tailer));

	return true;
}

bool vxl::is_loaded() const {
	return !_headers.empty() && !_tailers.empty();
}

void vxl::purge() {
	memset(&_fileheader, 0, sizeof(_fileheader));
	_headers.clear();
	_tailers.clear();
}

file_type vxl::type() const {
	return file_type::vxl;
}

size_t vxl::limb_count() const {
	return _fileheader.limb_count;
}

const vxl_limb_tailer* vxl::limb_tailer(const size_t limb) const {
	return (limb < limb_count()) ? &_tailers[limb] : nullptr;
}

const vxl_limb_header* vxl::limb_header(const size_t limb) const {
	return (limb < limb_count()) ? &_headers[limb] : nullptr;
}
