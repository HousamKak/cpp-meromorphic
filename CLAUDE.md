# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

### Windows (MSYS2/MinGW) - Recommended for Windows
- **Full installation**: `install.bat` - Installs dependencies, builds project, and deploys DLLs
- **Run application**: `run.bat` - Launches the fractal explorer (auto-deploys missing DLLs)

### Cross-Platform Build System
- **Build script**: `./build.sh` (recommended for Linux/macOS)
  - `./build.sh --install-deps` - Install dependencies and build
  - `./build.sh --debug` - Debug build
  - `./build.sh --test` - Build with tests
  - `./build.sh --package` - Create distribution package
  - `./build.sh --clean` - Clean build directory first

### Alternative Build Methods
- **CMake**: `mkdir build && cd build && cmake .. && make -j$(nproc)`
- **Make**: `make -j$(nproc)` (uses provided Makefile)

### Running the Application
- **Windows**: Run `run.bat` or `cd build && MeromorphicCollatz.exe`
- **Linux/macOS**: `cd build && ./MeromorphicCollatz`
- **With parameters**: `MeromorphicCollatz -a 3.1 0.2 -m 2.0 0.1 -i 500`
- **High precision**: `MeromorphicCollatz -p 512 -c 0.25 0.0 -z 1000.0`

## Dependencies

### Required Libraries
- **MPFR** (GNU Multiple Precision Floating-Point Reliable Library)
- **GMP** (GNU Multiple Precision Arithmetic Library)  
- **SFML 2.5+** (Simple and Fast Multimedia Library)
- **CMake 3.16+**
- **pkg-config**

### Installation by Platform
- **Ubuntu/Debian**: `sudo apt install build-essential cmake libmpfr-dev libgmp-dev libsfml-dev pkg-config`
- **macOS**: `brew install cmake mpfr gmp sfml pkg-config`
- **Windows (MSYS2)**: Run `install.bat` or manually: `pacman -S mingw-w64-x86_64-cmake mingw-w64-x86_64-gcc mingw-w64-x86_64-mpfr mingw-w64-x86_64-gmp mingw-w64-x86_64-sfml mingw-w64-x86_64-pkg-config`

### Windows Setup Instructions (Simplified)
1. **Install MSYS2** from https://www.msys2.org/
2. **Build everything**: Double-click `install.bat` (installs dependencies, builds, and deploys DLLs)
3. **Run application**: Double-click `run.bat`

Note: The Windows batch files assume MSYS2 is installed at `D:\mysys\`. Modify paths in batch files if installed elsewhere.

## Architecture

### Core Components
- **Complex.h/cpp**: High-precision complex arithmetic using MPFR library
- **MeromorphicCollatz.h/cpp**: Mathematical engine implementing the meromorphic extension F(z) = B(z) + P(z;m)(z/m - B(z))
- **FractalRenderer.h/cpp**: Tile-based rendering system with caching for performance
- **Application.h/cpp**: SFML-based UI handling mouse/keyboard interaction and real-time display
- **main.cpp**: Entry point with comprehensive CLI argument parsing

### Mathematical Implementation
The application implements the meromorphic extension of the Collatz conjecture:
- **F_{a,m}(z) = B(z) + P(z;m)(z/m - B(z))**
- **B(z) = az + m - R_m(az)** where R_m is the m-adic representation function
- **P(z;m) = sin(πz)/(m·sin(πz/m)) · exp(iπ(m-1)z/m)** (meromorphic periodic function)

### Key Design Features
- **Arbitrary Precision**: MPFR enables zoom levels beyond standard floating-point (up to 10^100+ magnification)
- **Tile-based Rendering**: LRU cache system prevents redundant computation during pan/zoom
- **Progressive Rendering**: UI remains responsive during complex calculations
- **Parameter Space Exploration**: Real-time adjustment of complex parameters 'a' and 'm'
- **Cross-platform**: Builds on Linux, macOS, and Windows (MSYS2/MinGW)

### Performance Characteristics
- Optimized with `-O3 -march=native` compiler flags
- Multi-threaded tile computation when beneficial
- Memory-efficient for extreme zoom levels
- Expected 200-400 FPS at 1920x1080 in release mode

## Development Workflow

### Making Changes
1. The codebase follows C++17 standards with modern RAII patterns
2. Mathematical functions are extensively documented with formula references
3. All precision-critical operations use the Complex class wrapper around MPFR
4. UI interactions are handled through SFML event system in Application class

### Testing
- Basic functionality test included in build script (`./build.sh --test`)
- Manual testing through interactive exploration recommended
- Performance regression testing by monitoring FPS during complex renders

### Common Modification Points
- **New mathematical functions**: Modify `MeromorphicCollatz::evaluate_F()` method
- **Color schemes**: Add functions in `FractalRenderer` class
- **UI controls**: Extend `Application::handle_keyboard_input()` methods
- **Precision handling**: Modify `Complex` class for different arithmetic behaviors