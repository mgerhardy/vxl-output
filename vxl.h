#pragma once

#include "filedefinitions.h"

#pragma pack(push, 1)
struct vxl_header {
	char signature[0x10]{ 0 };
	uint32_t _reserved{ 0 };
	uint32_t limb_count{ 0 };
private:
	uint32_t _limb_count{ 0 };
public:
	uint32_t body_size{ 0 };
	uint8_t remap_start{ 0xffu };
	uint8_t remap_end{ 0xffu };
	color internal_palette[0x100]{ 0 };
};

struct vxl_limb_header {
	char name[16];
	int32_t limb_number;
	uint32_t _reserved1;
	uint32_t _reserved2;
};

enum class normal_type : byte {
	tiberian_sun = 2,
	red_alert = 4,
};

struct vxl_limb_tailer {
	uint32_t span_start_offset;
	uint32_t span_end_offset;
	uint32_t span_data_offset;
	float scale;
	vxlmatrix matrix;
	float min_bounds[3]; // xyz
	float max_bounds[3]; // xyz
	uint8_t xsize;
	uint8_t ysize;
	uint8_t zsize;
	enum normal_type normal_type;
};
#pragma pack(pop)

class vxl : public game_file {
public:
	vxl() = default;
	~vxl() override = default;

	vxl(const std::string& filename);

	bool load(const std::string& filename) override;
	bool load(const void* data) override;
	bool is_loaded() const override;
	void purge() override;
	file_type type() const override;

	size_t limb_count() const;
	const vxl_limb_tailer* limb_tailer(const size_t limb) const;
	const vxl_limb_header* limb_header(const size_t limb) const;

private:
	vxl_header _fileheader;
	std::vector<vxl_limb_header> _headers;
	std::vector<vxl_limb_tailer> _tailers;
};
