cmake_minimum_required(VERSION 3.28)
project(hello_aten)

# Set C++17 standard (required by PyTorch)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# set(CMAKE_FIND_DEBUG_MODE ON)

message(STATUS "CMAKE_PREFIX_PATH: $ENV{CMAKE_PREFIX_PATH}")
message(STATUS "CUDA_HOME: $ENV{CUDA_HOME}")
message(STATUS "CONDA_PREFIX: $ENV{CONDA_PREFIX}")

# cmake_path($ENV{CONDA_PREFIX} )
file(TO_CMAKE_PATH "$ENV{CONDA_PREFIX}" CONDA_PREFIX_CMAKE)

# Set CUDA compiler before enabling language (only for non-Visual Studio generators)
if(NOT CMAKE_GENERATOR MATCHES "Visual Studio")
    set(CMAKE_CUDA_COMPILER "${CONDA_PREFIX_CMAKE}/Library/bin/nvcc.exe")
endif()

# Add Torch CMake path to CMAKE_PREFIX_PATH
list(APPEND CMAKE_PREFIX_PATH "${CONDA_PREFIX_CMAKE}/Lib/site-packages/torch/share/cmake/Torch")
list(APPEND CMAKE_PREFIX_PATH "${CONDA_PREFIX_CMAKE}")
list(APPEND CMAKE_MODULE_PATH "${CONDA_PREFIX_CMAKE}")

# For Visual Studio, use system-installed CUDA instead of conda CUDA
# For Ninja and other generators, use conda CUDA
if(CMAKE_GENERATOR MATCHES "Visual Studio")
    # Check for system CUDA installation
    if(EXISTS "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA")
        file(GLOB CUDA_VERSIONS "C:/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v*")
        if(CUDA_VERSIONS)
            list(GET CUDA_VERSIONS 0 CUDA_TOOLKIT_PATH)
            message(STATUS "Using system CUDA installation: ${CUDA_TOOLKIT_PATH}")
            list(APPEND CMAKE_PREFIX_PATH "${CUDA_TOOLKIT_PATH}")
            set(CUDA_TOOLKIT_ROOT_DIR "${CUDA_TOOLKIT_PATH}")
            set(CUDAToolkit_ROOT "${CUDA_TOOLKIT_PATH}")
        endif()
    endif()
else()
    # For Ninja and other generators, use conda CUDA
    if(DEFINED ENV{CUDA_HOME})
        list(APPEND CMAKE_PREFIX_PATH "$ENV{CUDA_HOME}")
        set(CUDA_TOOLKIT_ROOT_DIR "$ENV{CUDA_HOME}")
        set(CUDAToolkit_ROOT "$ENV{CUDA_HOME}")
    endif()
endif()

message(STATUS "CMAKE_MODULE_PATH: ${CMAKE_MODULE_PATH}")
message(STATUS "Generator: ${CMAKE_GENERATOR}")

find_package(Torch REQUIRED)

add_executable(hello_torch main.cpp)
target_link_libraries(hello_torch "${TORCH_LIBRARIES}")


add_executable(hello_aten main_aten.cpp)
target_link_libraries(hello_aten "${TORCH_LIBRARIES}")