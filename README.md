# Hello ATen - PyTorch C++ Project

A minimal PyTorch C++ (ATen) project configured with Pixi and CMake, supporting CUDA.

## Build Instructions

### Option 1: Ninja Build (Recommended for Command Line)

The Ninja generator works seamlessly with CUDA from conda packages:

```bash
# Configure the project
pixi run configure

# Build the project  
pixi run build

# Run the executable
pixi run run
```

This will build with full CUDA support using the conda-provided CUDA toolkit.

### Option 2: Visual Studio (Requires NVIDIA CUDA SDK)

To use the Visual Studio generator with CUDA support:

**Prerequisites:**
1. Install NVIDIA CUDA Toolkit with Visual Studio integration from:
   https://developer.nvidia.com/cuda-downloads
   
2. The Visual Studio generator requires the full NVIDIA CUDA SDK because:
   - It needs MSBuild integration files (.props/.targets) for CUDA compilation
   - The conda CUDA package doesn't include these Visual Studio-specific files

**Usage:**
```bash
# Generate Visual Studio 2022 solution
pixi run update-sln

# Open the solution in Visual Studio
start _build_vs/hello_aten.sln

# Or build from command line
cmake --build _build_vs --config Release
```

The project automatically detects when using Visual Studio and configures to use the system NVIDIA CUDA installation instead of conda's CUDA package.

## Project Structure

- `main_aten.cpp` - Main source file demonstrating PyTorch ATen API with CUDA
- `CMakeLists.txt` - CMake configuration
- `pixi.toml` - Pixi environment and task definitions

## CUDA Support

- The project automatically detects CUDA availability
- Creates both CPU and CUDA tensors when CUDA is available
- Uses PyTorch 2.8 with CUDA 12.8 support

## Requirements

- Pixi package manager
- Visual Studio 2022 (for C++ compiler on Windows)
- NVIDIA GPU (for CUDA execution)
- Ninja (automatically installed via pixi)
