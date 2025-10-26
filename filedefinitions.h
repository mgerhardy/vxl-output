#pragma once

#include <cstdint>
#include <string>
#include <memory>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

using byte = uint8_t;

enum class file_type : uint32_t {
	vxl = 1,
	hva = 5,
};

struct color {
	byte r{ 0 }, g{ 0 }, b{ 0 };
};

struct vxlmatrix {
	union {
		struct {
			float _11, _12, _13, _14;
			float _21, _22, _23, _24;
			float _31, _32, _33, _34;
		};
		float _data[3][4];
	};
};

class game_file {
public:
	game_file() = default;
	virtual ~game_file() = default;
	virtual bool load(const std::string& filename) = 0;
	virtual bool load(const void* data) = 0;
	virtual bool is_loaded() const = 0;
	virtual void purge() = 0;
	virtual file_type type() const = 0;
};

std::shared_ptr<char> read_whole_file(const std::string& filename);
