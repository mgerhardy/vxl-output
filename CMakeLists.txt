cmake_minimum_required(VERSION 3.10)

project(vxl-matrix-tool)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(vxl-matrix-tool
	main.cpp
	filedefinitions.cpp
	filedefinitions.h
	vxl.cpp
	vxl.h
	hva.cpp
	hva.h
	matrix_transform.h
)

# Enable warnings
if(MSVC)
	target_compile_options(vxl-matrix-tool PRIVATE /W4)
else()
	target_compile_options(vxl-matrix-tool PRIVATE -Wall -Wextra -pedantic)
endif()
