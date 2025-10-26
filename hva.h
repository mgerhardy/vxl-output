#pragma once

#include "filedefinitions.h"
#include <cstring>

class hva : public game_file {
private:
	char _signature[16] = {};
	uint32_t _framecount = 0;
	uint32_t _sectioncount = 0;
	std::vector<vxlmatrix> _totalmatrices;

public:
	hva() = default;
	hva(const std::string& filename);
	~hva() override = default;

	bool load(const std::string& filename) override;
	bool load(const void* data) override;
	bool is_loaded() const override;
	void purge() override;
	file_type type() const override;

	size_t frame_count() const;
	size_t section_count() const;
	const vxlmatrix* matrix(const size_t frame, const size_t section) const;
	const char* signature() const { return _signature; }
};
