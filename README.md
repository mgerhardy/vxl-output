# VXL Matrix Tool

[![CI](https://github.com/mgerhardy/vxl-output/actions/workflows/ci.yml/badge.svg)](https://github.com/mgerhardy/vxl-output/actions/workflows/ci.yml)

A command-line tool for extracting and displaying matrix transformation data from Command & Conquer VXL (voxel) and HVA (animation) files.

## Purpose

This tool is designed to output the transformation matrices stored in VXL and HVA files, which are used in Command & Conquer: Tiberian Sun and Red Alert 2 for 3D voxel models and their animations. It's particularly useful for:

- Debugging VXL/HVA file loading issues
- Understanding model transformations and hierarchies
- Validating coordinate system conversions
- Analyzing animation frame data
- **Computing DirectX-style transformation matrices used for rendering**

The tool not only shows the raw VXL/HVA matrices but also computes the final DirectX transformation matrices that would be used in the actual rendering pipeline, following the exact implementation from the original vxl-renderer code.

## Usage

### Basic usage (VXL file only):

```bash
./vxl-matrix-tool path/to/model.vxl
```

This will:
- Load the VXL file
- Display information about each section/limb
- Show the base transformation matrix for each section
- Automatically look for a matching .hva file
- Output matrices in DirectX format (row-major) by default

### With explicit HVA file:

```bash
./vxl-matrix-tool path/to/model.vxl path/to/model.hva
```

This will additionally show:
- HVA file signature and frame count
- Transformation matrices for each frame and section
- Animation frame data

### OpenGL format output:

```bash
./vxl-matrix-tool --opengl path/to/model.vxl path/to/model.hva
```

Use the `--opengl` flag to output matrices in OpenGL column-major format instead of DirectX row-major format. This transposes the matrices so that:
- **DirectX (row-major)**: Translation is in the last row `m[3][0], m[3][1], m[3][2]`
- **OpenGL (column-major)**: Translation is in the last column `m[0][3], m[1][3], m[2][3]`

Both formats represent the same transformation, just with different memory layouts.

### Y-up coordinate system conversion:

```bash
./vxl-matrix-tool --yup path/to/model.vxl path/to/model.hva
```

Use the `--yup` flag to convert matrices from Command & Conquer's Z-up coordinate system to Y-up coordinate system (commonly used in many modern game engines like Unity, Unreal Engine, etc.).

The conversion swaps the Y and Z axes:
- **Z-up (C&C)**: X=right, Y=forward, Z=up
- **Y-up (converted)**: X=right, Y=up, Z=forward

This affects:
- Translation vectors: `(X, Y, Z)` → `(X, Z, Y)`
- Rotation matrices: Y and Z axes are swapped
- Scale values: Y and Z scale components are swapped

Example output comparison:
```
# Without --yup (Z-up):
Translation: [-19.835, -10.442, 0.268]  (X, Y, Z)

# With --yup (Y-up):
Translation: [-19.835, 0.268, -10.442]  (X, Z, Y)
```

You can combine `--yup` with `--opengl` to get Y-up matrices in OpenGL column-major format.

### Filtering by section name:

```bash
./vxl-matrix-tool --name LEG path/to/model.vxl path/to/model.hva
```

Use the `--name` flag to filter output to only show sections whose names contain the specified string (case-insensitive). This is useful for large models with many sections when you only want to examine specific parts.

Examples:
- `--name LEG` - shows all sections with "LEG" in the name (LEG, LEGS, LEG L FRONT, etc.)
- `--name CHASSIS` - shows only the chassis section
- `--name "R REAR"` - shows all right rear sections

### Filtering by frame number:

```bash
./vxl-matrix-tool --frame 5 path/to/model.vxl path/to/model.hva
```

Use the `--frame` flag to show only a specific animation frame (0-based index). This is useful when working with animations that have many frames and you want to focus on a particular pose.

### Combining filters:

```bash
./vxl-matrix-tool --name LEG --frame 3 --opengl path/to/model.vxl path/to/model.hva
./vxl-matrix-tool --yup --opengl --name CHASSIS path/to/model.vxl path/to/model.hva
```

You can combine multiple flags:
- `--name` and `--frame` together to show only specific sections at a specific frame
- Add `--opengl` to any combination to output in OpenGL format
- Add `--yup` to convert to Y-up coordinate system
- All flags are optional and can be used independently or together

## Output Format

The tool outputs:

### For VXL files:
- Number of sections/limbs
- For each section:
  - Section name
  - Limb number
  - Voxel dimensions (x, y, z)
  - Scale factor
  - Min/max bounds
  - Base transformation matrix (3x4)

### For HVA files:
- File signature
- Number of frames
- Number of sections
- **Raw HVA transformation matrices** for each frame and section (3x4)
- **Computed DirectX transformation matrices**:
  - **Position Transform Matrix**: The final 4x4 matrix used to transform voxel positions for rendering
  - **Normal Transform Matrix**: The 4x4 matrix used to transform surface normals
  - **Scale Vector**: Per-section scale calculated from bounds and voxel dimensions

### Matrix Format

Matrices are displayed in a 3x4 format (3 rows, 4 columns):
```
  [ _11, _12, _13, _14 ]
  [ _21, _22, _23, _24 ]
  [ _31, _32, _33, _34 ]
```

Where the 3x3 rotation/scale component is on the left, and the translation is in the 4th column.

## Example Output

```
=== VXL File Information ===
Number of sections/limbs: 2

--- Section 0 ---
Name: CHASSIS
Limb number: 0
Dimensions: 24 x 24 x 16
Scale: 0.083333
Min bounds: [-12.000000, -12.000000, 0.000000]
Max bounds: [12.000000, 12.000000, 16.000000]

Base Transform Matrix:
  [  1.000000,  0.000000,  0.000000,  0.000000 ]
  [  0.000000,  1.000000,  0.000000,  0.000000 ]
  [  0.000000,  0.000000,  1.000000,  0.000000 ]

=== HVA File Information ===
Number of frames: 1
Number of sections: 1

--- Section 0 (CHASSIS) ---
Raw HVA Matrix:
  [  1.000000,  0.000000,  0.000000,  0.500000 ]
  [  0.000000,  1.000000,  0.000000,  0.500000 ]
  [  0.000000,  0.000000,  1.000000,  1.000000 ]

Scale Vector: [1.000000, 1.000000, 1.000000]

DirectX Position Transform:
  [  1.000000,  0.000000,  0.000000,  0.000000 ]
  [  0.000000,  1.000000,  0.000000,  0.000000 ]
  [  0.000000,  0.000000,  1.000000,  0.000000 ]
  [-11.958336, -11.958336,  0.083330,  1.000000 ]

DirectX Normal Transform:
  [  1.000000,  0.000000,  0.000000,  0.000000 ]
  [  0.000000,  1.000000,  0.000000,  0.000000 ]
  [  0.000000,  0.000000,  1.000000,  0.000000 ]
  [  0.000000,  0.000000,  0.000000,  1.000000 ]
```

### OpenGL Format Example:

Using `--opengl` flag, the same data is output in column-major format:

```
Position Transform (OpenGL format - column-major):
  [  1.000000,  0.000000,  0.000000, -11.958336 ]
  [  0.000000,  1.000000,  0.000000, -11.958336 ]
  [  0.000000,  0.000000,  1.000000,  0.083330 ]
  [  0.000000,  0.000000,  0.000000,  1.000000 ]

Normal Transform (OpenGL format - column-major):
  [  1.000000,  0.000000,  0.000000,  0.000000 ]
  [  0.000000,  1.000000,  0.000000,  0.000000 ]
  [  0.000000,  0.000000,  1.000000,  0.000000 ]
  [  0.000000,  0.000000,  0.000000,  1.000000 ]
```

Notice how the translation values moved from the last row (DirectX) to the last column (OpenGL).

## Understanding the Output

### Raw HVA Matrix (3x4)
This is the transformation matrix directly from the HVA file. It contains rotation in the upper-left 3x3 and translation in the 4th column.

### DirectX Position Transform (4x4)
This is the **final transformation matrix** that would be used in DirectX/rendering code to transform voxel vertex positions. It's computed following the exact algorithm from vxl-renderer/gdi.cpp:

1. Calculate scale vector from VXL bounds and voxel dimensions
2. Build base matrix from HVA rotation + scaled translation
3. Apply: `translation_to_center * scale * base * world`

This matrix includes:
- Rotation from the HVA
- Translation scaled by both the section scale and the VXL tailer scale (typically 1/12)
- Section-specific scaling and offset positioning

**Matrix Format**: By default, matrices are output in DirectX row-major format where translation is in the last row `[m[3][0], m[3][1], m[3][2]]`. Use `--opengl` to output in column-major format where translation is in the last column `[m[0][3], m[1][3], m[2][3]]`.

### DirectX Normal Transform (4x4)
This matrix is used to transform surface normals. It contains only the rotation component (no scaling or translation of the position).

### Scale Vector
The per-section scale calculated as: `(max_bounds - min_bounds) / voxel_dimensions`

Different sections can have different scales. For example, a 32x32x32 voxel body might have scale ~0.8, while a 16x16x16 voxel rotor might have scale ~1.2.

## Technical Details

The tool reads VXL and HVA files directly without requiring any rendering libraries (no DirectX, no OpenGL). However, it computes the transformation matrices using the **exact same algorithm** as the original DirectX-based vxl-renderer.

### Implementation Details

The DirectX transformation computation follows `vxl-renderer/gdi.cpp` lines 250-273:

```cpp
// Calculate scale from bounds and voxel dimensions
scale_vec = (max_bound - min_bound) / vxl_dimension;

// Build base matrix with rotation from HVA
base[rotation] = hva_matrix[rotation];

// Scale the translation component
base.translation = hva_matrix.translation * scale_vec * tailer.scale;

// Final transform
position_transform = translate(mins) * scale(scale_vec) * base * world;
```

This ensures that the matrices output by this tool match exactly what would be used in actual rendering.

### Dependencies

- C++17 standard library
- CMake 3.10+
- No external math libraries required (custom Matrix4x4 implementation included)

## License

Unsure - based on https://github.com/ThomasSneddon/vxl-renderer
