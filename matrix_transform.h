#pragma once

#include "vxl.h"
#include "hva.h"
#include <array>
#include <cmath>

// Simple 4x4 matrix structure (similar to DirectX XMMATRIX)
struct Matrix4x4 {
	union {
		float m[4][4];
		float data[16];
	};

	Matrix4x4() {
		for (int i = 0; i < 16; ++i) {
			data[i] = 0.0f;
		}
		// Identity by default
		m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
	}

	static Matrix4x4 Identity() {
		return Matrix4x4();
	}

	static Matrix4x4 Translation(float x, float y, float z) {
		Matrix4x4 result;
		result.m[3][0] = x;
		result.m[3][1] = y;
		result.m[3][2] = z;
		return result;
	}

	static Matrix4x4 Scale(float x, float y, float z) {
		Matrix4x4 result;
		result.m[0][0] = x;
		result.m[1][1] = y;
		result.m[2][2] = z;
		return result;
	}

	// Matrix multiplication
	Matrix4x4 operator*(const Matrix4x4& other) const {
		Matrix4x4 result;
		for (int i = 0; i < 4; ++i) {
			for (int j = 0; j < 4; ++j) {
				result.m[i][j] = 0.0f;
				for (int k = 0; k < 4; ++k) {
					result.m[i][j] += m[i][k] * other.m[k][j];
				}
			}
		}
		return result;
	}

	// Convert DirectX (row-major) matrix to OpenGL (column-major) matrix
	// DirectX: translation in m[3][0], m[3][1], m[3][2]
	// OpenGL:  translation in m[0][3], m[1][3], m[2][3]
	Matrix4x4 ToOpenGL() const {
		Matrix4x4 result;
		// Transpose the matrix
		for (int i = 0; i < 4; ++i) {
			for (int j = 0; j < 4; ++j) {
				result.m[i][j] = m[j][i];
			}
		}
		return result;
	}

	// Convert from Z-up (Command & Conquer) to Y-up coordinate system
	// This swaps Y and Z axes: X->X, Y->Z, Z->Y
	// For DirectX row-major format:
	// - Row 0 (right vector): X stays, Y<->Z swap
	// - Row 1 (up vector): becomes forward vector (Y->Z)
	// - Row 2 (forward vector): becomes up vector (Z->Y)
	// - Row 3 (position): X stays, Y<->Z swap
	Matrix4x4 ToYUp() const {
		Matrix4x4 result;
		// Row 0: right vector (X, Y, Z) -> (X, Z, Y)
		result.m[0][0] = m[0][0];  // X stays
		result.m[0][1] = m[0][2];  // Y <- Z
		result.m[0][2] = m[0][1];  // Z <- Y
		result.m[0][3] = m[0][3];

		// Row 1: up vector (was Y-up) becomes forward vector (now Z-forward)
		result.m[1][0] = m[2][0];  // from old Z row
		result.m[1][1] = m[2][2];  // from old Z row
		result.m[1][2] = m[2][1];  // from old Z row
		result.m[1][3] = m[2][3];

		// Row 2: forward vector (was Z-forward) becomes up vector (now Y-up)
		result.m[2][0] = m[1][0];  // from old Y row
		result.m[2][1] = m[1][2];  // from old Y row
		result.m[2][2] = m[1][1];  // from old Y row
		result.m[2][3] = m[1][3];

		// Row 3: position/translation (X, Y, Z) -> (X, Z, Y)
		result.m[3][0] = m[3][0];  // X stays
		result.m[3][1] = m[3][2];  // Y <- Z
		result.m[3][2] = m[3][1];  // Z <- Y
		result.m[3][3] = m[3][3];

		return result;
	}
};

// Simple 3D vector
struct Vector3 {
	float x, y, z;

	Vector3() : x(0), y(0), z(0) {}
	Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

	Vector3 operator-(const Vector3& other) const {
		return Vector3(x - other.x, y - other.y, z - other.z);
	}

	Vector3 operator/(const Vector3& other) const {
		return Vector3(x / other.x, y / other.y, z / other.z);
	}

	Vector3 operator*(float scalar) const {
		return Vector3(x * scalar, y * scalar, z * scalar);
	}
};

// Transform computation following the vxl-renderer gdi.cpp implementation
class MatrixTransform {
public:
	// Compute the final position transform matrix used for rendering
	// This follows the exact logic from vxl-renderer/gdi.cpp lines 250-273
	static Matrix4x4 ComputePositionTransform(
		const vxl_limb_tailer& tailer,
		const vxlmatrix& hva_matrix,
		const Matrix4x4& world_transform = Matrix4x4::Identity()) {

		// Calculate scale vector from bounds and voxel dimensions
		Vector3 vxl_dimension(static_cast<float>(tailer.xsize),
		                      static_cast<float>(tailer.ysize),
		                      static_cast<float>(tailer.zsize));

		Vector3 max_bound(tailer.max_bounds[0], tailer.max_bounds[1], tailer.max_bounds[2]);
		Vector3 min_bound(tailer.min_bounds[0], tailer.min_bounds[1], tailer.min_bounds[2]);
		Vector3 scale_vec = (max_bound - min_bound) / vxl_dimension;

		// Build base matrix from HVA matrix (transposed for DirectX row-major)
		Matrix4x4 base;
		base.m[0][0] = hva_matrix._data[0][0];
		base.m[0][1] = hva_matrix._data[1][0];
		base.m[0][2] = hva_matrix._data[2][0];
		base.m[1][0] = hva_matrix._data[0][1];
		base.m[1][1] = hva_matrix._data[1][1];
		base.m[1][2] = hva_matrix._data[2][1];
		base.m[2][0] = hva_matrix._data[0][2];
		base.m[2][1] = hva_matrix._data[1][2];
		base.m[2][2] = hva_matrix._data[2][2];

		// Apply scaled translation (this is the key part!)
		base.m[3][0] = hva_matrix._data[0][3] * scale_vec.x * tailer.scale;
		base.m[3][1] = hva_matrix._data[1][3] * scale_vec.y * tailer.scale;
		base.m[3][2] = hva_matrix._data[2][3] * scale_vec.z * tailer.scale;

		// Build transformation matrices
		Matrix4x4 translation_to_center = Matrix4x4::Translation(min_bound.x, min_bound.y, min_bound.z);
		Matrix4x4 scale = Matrix4x4::Scale(scale_vec.x, scale_vec.y, scale_vec.z);

		// Final transform: translation_to_center * scale * base * world
		Matrix4x4 position_transform = translation_to_center * scale * base * world_transform;

		return position_transform;
	}

	// Compute the normal transform matrix (no translation scaling)
	static Matrix4x4 ComputeNormalTransform(
		const vxlmatrix& hva_matrix,
		const Matrix4x4& world_transform = Matrix4x4::Identity()) {

		// Build base matrix from HVA matrix (transposed for DirectX row-major)
		Matrix4x4 base;
		base.m[0][0] = hva_matrix._data[0][0];
		base.m[0][1] = hva_matrix._data[1][0];
		base.m[0][2] = hva_matrix._data[2][0];
		base.m[1][0] = hva_matrix._data[0][1];
		base.m[1][1] = hva_matrix._data[1][1];
		base.m[1][2] = hva_matrix._data[2][1];
		base.m[2][0] = hva_matrix._data[0][2];
		base.m[2][1] = hva_matrix._data[1][2];
		base.m[2][2] = hva_matrix._data[2][2];
		// No translation for normals
		base.m[3][0] = 0.0f;
		base.m[3][1] = 0.0f;
		base.m[3][2] = 0.0f;

		return base * world_transform;
	}

	// Get scale vector calculation
	static Vector3 GetScaleVector(const vxl_limb_tailer& tailer) {
		Vector3 vxl_dimension(static_cast<float>(tailer.xsize),
		                      static_cast<float>(tailer.ysize),
		                      static_cast<float>(tailer.zsize));

		Vector3 max_bound(tailer.max_bounds[0], tailer.max_bounds[1], tailer.max_bounds[2]);
		Vector3 min_bound(tailer.min_bounds[0], tailer.min_bounds[1], tailer.min_bounds[2]);

		return (max_bound - min_bound) / vxl_dimension;
	}
};
