#include "vxl.h"
#include "hva.h"
#include "matrix_transform.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <cctype>
#include <cstdlib>

// Helper function to convert string to lowercase for case-insensitive comparison
std::string to_lower(const std::string& str) {
	std::string result = str;
	std::transform(result.begin(), result.end(), result.begin(),
	               [](unsigned char c) { return std::tolower(c); });
	return result;
}

// Helper function to check if a section name matches the filter
bool section_matches_filter(const std::string& section_name, const std::string& filter) {
	if (filter.empty()) {
		return true; // No filter, match all
	}
	// Case-insensitive substring match
	return to_lower(section_name).find(to_lower(filter)) != std::string::npos;
}

void print_usage(const char* program_name) {
	std::cout << "VXL/HVA Matrix Tool - Output matrix values from VXL and HVA files\n";
	std::cout << "Usage: " << program_name << " [options] <vxl_file> [hva_file]\n";
	std::cout << "\nOptions:\n";
	std::cout << "  --opengl         Output matrices in OpenGL format (column-major) instead of DirectX (row-major)\n";
	std::cout << "  --yup            Convert matrices from Z-up to Y-up coordinate system\n";
	std::cout << "  --name <name>    Filter output to show only sections matching the specified name (case-insensitive)\n";
	std::cout << "  --frame <num>    Filter output to show only the specified frame number (0-based)\n";
	std::cout << "  --help           Show this help message\n";
	std::cout << "\nArguments:\n";
	std::cout << "  vxl_file    Path to the VXL file (required)\n";
	std::cout << "  hva_file    Path to the HVA file (optional, for animation matrices)\n";
	std::cout << "\nExamples:\n";
	std::cout << "  " << program_name << " model.vxl\n";
	std::cout << "  " << program_name << " model.vxl model.hva\n";
	std::cout << "  " << program_name << " --opengl model.vxl model.hva\n";
	std::cout << "  " << program_name << " --yup model.vxl model.hva\n";
	std::cout << "  " << program_name << " --name CHASSIS model.vxl model.hva\n";
	std::cout << "  " << program_name << " --frame 5 model.vxl model.hva\n";
	std::cout << "  " << program_name << " --name LEG --frame 3 --opengl model.vxl model.hva\n";
	std::cout << "  " << program_name << " --yup --opengl --name LEG model.vxl model.hva\n";
}

void print_matrix(const vxlmatrix& matrix, const std::string& name) {
	std::cout << name << ":\n";
	std::cout << std::fixed << std::setprecision(6);
	std::cout << "  [ " << std::setw(10) << matrix._11 << ", " << std::setw(10) << matrix._12
	          << ", " << std::setw(10) << matrix._13 << ", " << std::setw(10) << matrix._14 << " ]\n";
	std::cout << "  [ " << std::setw(10) << matrix._21 << ", " << std::setw(10) << matrix._22
	          << ", " << std::setw(10) << matrix._23 << ", " << std::setw(10) << matrix._24 << " ]\n";
	std::cout << "  [ " << std::setw(10) << matrix._31 << ", " << std::setw(10) << matrix._32
	          << ", " << std::setw(10) << matrix._33 << ", " << std::setw(10) << matrix._34 << " ]\n";
	std::cout << "\n";
}

void print_matrix4x4(const Matrix4x4& matrix, const std::string& name, bool as_opengl = false, bool as_yup = false) {
	std::cout << name;
	if (as_opengl) {
		std::cout << " (OpenGL format - column-major)";
	} else {
		std::cout << " (DirectX format - row-major)";
	}
	if (as_yup) {
		std::cout << " [Y-up]";
	}
	std::cout << ":\n";
	std::cout << std::fixed << std::setprecision(6);

	Matrix4x4 output_matrix = matrix;
	if (as_yup) {
		output_matrix = output_matrix.ToYUp();
	}
	if (as_opengl) {
		output_matrix = output_matrix.ToOpenGL();
	}

	for (int row = 0; row < 4; ++row) {
		std::cout << "  [ ";
		for (int col = 0; col < 4; ++col) {
			std::cout << std::setw(10) << output_matrix.m[row][col];
			if (col < 3) std::cout << ", ";
		}
		std::cout << " ]\n";
	}
	std::cout << "\n";
}

void print_vxl_info(const vxl& vxl_file, const std::string& name_filter = "") {
	std::cout << "=== VXL File Information ===\n";
	std::cout << "Number of sections/limbs: " << vxl_file.limb_count() << "\n";

	if (!name_filter.empty()) {
		std::cout << "Filtering by name: \"" << name_filter << "\"\n";
	}
	std::cout << "\n";

	size_t shown_count = 0;
	for (size_t i = 0; i < vxl_file.limb_count(); ++i) {
		const vxl_limb_header* header = vxl_file.limb_header(i);
		const vxl_limb_tailer* tailer = vxl_file.limb_tailer(i);

		if (header && tailer) {
			std::string section_name(header->name, 16);

			// Apply name filter
			if (!section_matches_filter(section_name, name_filter)) {
				continue;
			}

			shown_count++;
			std::cout << "--- Section " << i << " ---\n";
			std::cout << "Name: " << section_name << "\n";
			std::cout << "Limb number: " << header->limb_number << "\n";
			std::cout << "Dimensions: " << (int)tailer->xsize << " x "
			          << (int)tailer->ysize << " x " << (int)tailer->zsize << "\n";
			std::cout << "Scale: " << tailer->scale << "\n";
			std::cout << "Min bounds: [" << tailer->min_bounds[0] << ", "
			          << tailer->min_bounds[1] << ", " << tailer->min_bounds[2] << "]\n";
			std::cout << "Max bounds: [" << tailer->max_bounds[0] << ", "
			          << tailer->max_bounds[1] << ", " << tailer->max_bounds[2] << "]\n";

			print_matrix(tailer->matrix, "Base Transform Matrix");
		}
	}

	if (!name_filter.empty() && shown_count == 0) {
		std::cout << "No sections found matching filter: \"" << name_filter << "\"\n";
	}
}

void print_hva_info(const hva& hva_file, const vxl& vxl_file, bool use_opengl = false, bool use_yup = false, const std::string& name_filter = "", int frame_filter = -1) {
	std::cout << "\n=== HVA File Information ===\n";
	std::cout << "Signature: " << std::string(hva_file.signature(), 16) << "\n";
	std::cout << "Number of frames: " << hva_file.frame_count() << "\n";
	std::cout << "Number of sections: " << hva_file.section_count() << "\n";

	if (!name_filter.empty()) {
		std::cout << "Filtering by name: \"" << name_filter << "\"\n";
	}
	if (frame_filter >= 0) {
		std::cout << "Filtering by frame: " << frame_filter << "\n";
	}
	std::cout << "\n";

	size_t shown_sections = 0;

	// Determine which frames to show
	size_t start_frame = 0;
	size_t end_frame = hva_file.frame_count();
	if (frame_filter >= 0) {
		start_frame = static_cast<size_t>(frame_filter);
		end_frame = start_frame + 1;
		if (start_frame >= hva_file.frame_count()) {
			std::cout << "Frame " << frame_filter << " does not exist (file has " << hva_file.frame_count() << " frames)\n";
			return;
		}
	}

	// Show first frame for all sections (or filtered frames)
	if (hva_file.frame_count() > 0) {
		for (size_t frame = start_frame; frame < end_frame; ++frame) {
			bool frame_header_printed = false;

			for (size_t section = 0; section < hva_file.section_count(); ++section) {
				const vxl_limb_header* header = vxl_file.limb_header(section);
				std::string section_name = header ? std::string(header->name, 16) : "Unknown";

				// Apply name filter
				if (!section_matches_filter(section_name, name_filter)) {
					continue;
				}

				if (!frame_header_printed) {
					std::cout << "=== Frame " << frame << " Matrices ===\n";
					frame_header_printed = true;
				}

				shown_sections++;

				const vxlmatrix* matrix = hva_file.matrix(frame, section);
				if (matrix) {
					const vxl_limb_tailer* tailer = vxl_file.limb_tailer(section);

					std::cout << "--- Section " << section << " (" << section_name << ") ---\n";
					print_matrix(*matrix, "Raw HVA Matrix");

					if (tailer) {
						// Compute DirectX-style transformation matrices
						Matrix4x4 position_transform = MatrixTransform::ComputePositionTransform(*tailer, *matrix);
						Matrix4x4 normal_transform = MatrixTransform::ComputeNormalTransform(*matrix);
						Vector3 scale_vec = MatrixTransform::GetScaleVector(*tailer);

						std::cout << "Scale Vector: [" << scale_vec.x << ", " << scale_vec.y << ", " << scale_vec.z << "]\n\n";
						print_matrix4x4(position_transform, "Position Transform", use_opengl, use_yup);
						print_matrix4x4(normal_transform, "Normal Transform", use_opengl, use_yup);
					}
				}
			}

			if (frame_header_printed) {
				std::cout << "\n";
			}
		}
	}

	// Show summary only if not filtering and have multiple frames
	if (frame_filter < 0 && name_filter.empty() && hva_file.frame_count() > 1) {
		std::cout << "=== All Frames Summary ===\n";
		std::cout << "Frame count: " << hva_file.frame_count() << "\n";
		std::cout << "Note: Output above shows frame 0. Use --frame N to see specific frames.\n\n";
	}

	if (!name_filter.empty() && shown_sections == 0) {
		std::cout << "No sections found matching filter: \"" << name_filter << "\"\n";
	}
}

int main(int argc, char* argv[]) {
	if (argc < 2) {
		print_usage(argv[0]);
		return 1;
	}

	bool use_opengl = false;
	bool use_yup = false;
	std::string vxl_path;
	std::string hva_path;
	std::string name_filter;
	int frame_filter = -1;

	// Parse command-line arguments
	int arg_idx = 1;
	while (arg_idx < argc) {
		std::string arg = argv[arg_idx];

		if (arg == "--opengl") {
			use_opengl = true;
			arg_idx++;
		} else if (arg == "--yup") {
			use_yup = true;
			arg_idx++;
		} else if (arg == "--name") {
			if (arg_idx + 1 >= argc) {
				std::cerr << "Error: --name requires a value" << std::endl;
				print_usage(argv[0]);
				return 1;
			}
			name_filter = argv[arg_idx + 1];
			arg_idx += 2;
		} else if (arg == "--frame") {
			if (arg_idx + 1 >= argc) {
				std::cerr << "Error: --frame requires a value" << std::endl;
				print_usage(argv[0]);
				return 1;
			}
			char* endptr;
			long val = std::strtol(argv[arg_idx + 1], &endptr, 10);
			if (*endptr != '\0' || val < 0) {
				std::cerr << "Error: --frame must be a non-negative integer" << std::endl;
				return 1;
			}
			frame_filter = static_cast<int>(val);
			arg_idx += 2;
		} else if (arg == "--help" || arg == "-h") {
			print_usage(argv[0]);
			return 0;
		} else if (arg[0] == '-') {
			std::cerr << "Unknown option: " << arg << std::endl;
			print_usage(argv[0]);
			return 1;
		} else {
			// First non-option argument is the VXL file
			if (vxl_path.empty()) {
				vxl_path = arg;
			} else if (hva_path.empty()) {
				hva_path = arg;
			} else {
				std::cerr << "Too many arguments" << std::endl;
				print_usage(argv[0]);
				return 1;
			}
			arg_idx++;
		}
	}

	if (vxl_path.empty()) {
		std::cerr << "Error: VXL file path is required" << std::endl;
		print_usage(argv[0]);
		return 1;
	}

	if (hva_path.empty()) {
		// Try to find HVA file with same base name
		std::filesystem::path vxl_file_path(vxl_path);
		hva_path = vxl_file_path.replace_extension(".hva").string();
	}

	// Load VXL file
	vxl vxl_file;
	if (!vxl_file.load(vxl_path)) {
		std::cerr << "Error: Failed to load VXL file: " << vxl_path << std::endl;
		return 1;
	}

	std::cout << "Successfully loaded VXL file: " << vxl_path << "\n\n";
	print_vxl_info(vxl_file, name_filter);

	// Load HVA file if it exists
	if (std::filesystem::exists(hva_path)) {
		hva hva_file;
		if (hva_file.load(hva_path)) {
			std::cout << "\nSuccessfully loaded HVA file: " << hva_path << "\n";
			print_hva_info(hva_file, vxl_file, use_opengl, use_yup, name_filter, frame_filter);
		} else {
			std::cerr << "\nWarning: Failed to load HVA file: " << hva_path << std::endl;
		}
	} else {
		std::cout << "\nNo HVA file found at: " << hva_path << std::endl;
	}

	return 0;
}
