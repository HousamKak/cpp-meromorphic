# Meromorphic Collatz Explorer

A high-performance C++ fractal explorer implementing the meromorphic extension of the Collatz conjecture with arbitrary precision arithmetic.

## Features

- **High-Precision Mathematics**: Uses MPFR library for arbitrary precision complex arithmetic
- **Real-Time Exploration**: Interactive panning, zooming, and parameter adjustment
- **Efficient Rendering**: Tile-based caching system with multi-threaded rendering
- **Deep Zoom Capability**: Explore fractals at extreme magnification levels (10^100+ zoom)
- **Mathematical Accuracy**: Implements the full meromorphic extension formula
- **Cross-Platform**: Runs on Linux, macOS, and Windows

## Mathematical Background

This application visualizes the iteration of the meromorphic extension of the Collatz function:

```
F_{a,m}(z) = B(z) + P(z;m)(z/m - B(z))
```

Where:
- `B(z) = az + m - R_m(az)` 
- `P(z;m) = sin(πz)/(m·sin(πz/m)) · exp(iπ(m-1)z/m)`
- `R_m(z)` is the m-adic representation function

Default parameters:
- `a = 3.0 + 0.0i` (complex parameter)
- `m = 2.0 + 0.0i` (complex parameter)

## Prerequisites

### System Requirements

- **OS**: Linux, macOS, or Windows with MSYS2/MinGW
- **Compiler**: GCC 7+ or Clang 6+ with C++17 support
- **RAM**: 4GB minimum, 8GB recommended
- **Graphics**: OpenGL-compatible graphics card

### Dependencies

#### Required Libraries

- **CMake** 3.16 or later
- **MPFR** (GNU Multiple Precision Floating-Point Reliable Library)
- **GMP** (GNU Multiple Precision Arithmetic Library)  
- **SFML** 2.5+ (Simple and Fast Multimedia Library)
- **pkg-config** for library detection

## Installation

### Quick Start (Automatic)

```bash
# Make build script executable
chmod +x build.sh

# Install dependencies and build
./build.sh --install-deps

# Run the application
cd build
./MeromorphicCollatz
```

### Manual Installation

#### Ubuntu/Debian
```bash
sudo apt update
sudo apt install -y build-essential cmake libmpfr-dev libgmp-dev libsfml-dev pkg-config
```

#### macOS
```bash
# Install Homebrew if not already installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install dependencies
brew install cmake mpfr gmp sfml pkg-config
```

#### Windows (MSYS2)
```bash
# Install MSYS2 from https://www.msys2.org/
# Then in MSYS2 MinGW 64-bit terminal:
pacman -S mingw-w64-x86_64-cmake mingw-w64-x86_64-gcc mingw-w64-x86_64-mpfr mingw-w64-x86_64-gmp mingw-w64-x86_64-sfml mingw-w64-x86_64-pkg-config
```

#### Arch Linux
```bash
sudo pacman -S base-devel cmake mpfr gmp sfml pkg-config
```

#### Fedora/CentOS/RHEL
```bash
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake mpfr-devel gmp-devel SFML-devel pkgconfig
```

## Building

### Using the Build Script (Recommended)

```bash
# Basic build
./build.sh

# Debug build with tests
./build.sh --debug --test

# Clean build with packaging
./build.sh --clean --package

# Full options
./build.sh --help
```

### Using CMake Directly

```bash
mkdir build
cd build
cmake ..
make -j$(nproc)
```

### Alternative: Using Make

```bash
# If you prefer Make over the build script
make -j$(nproc)
```

## Usage

### Command Line Options

```bash
./MeromorphicCollatz [options]

Options:
  -a REAL IMAG     Set parameter 'a' (default: 3.0 0.0)
  -m REAL IMAG     Set parameter 'm' (default: 2.0 0.0)
  -c REAL IMAG     Set initial center (default: 0.0 0.0)
  -z ZOOM          Set initial zoom level (default: 1.0)
  -i ITERATIONS    Set max iterations (default: 256)
  -p PRECISION     Set MPFR precision in bits (default: 256)
  -w WIDTH HEIGHT  Set window size (default: 1200x800)
  -h, --help       Show help message

Examples:
  ./MeromorphicCollatz -a 3.1 0.2 -m 2.0 0.1
  ./MeromorphicCollatz -c -0.5 0.5 -z 10.0 -i 500
  ./MeromorphicCollatz -p 512 -w 1920 1080
```

### Interactive Controls

| Control | Action |
|---------|--------|
| **Mouse wheel** | Zoom in/out |
| **Mouse drag** | Pan view |
| **A/S/D/F** | Adjust parameter 'a' (real ±, imaginary ±) |
| **Q/W/E/R** | Adjust parameter 'm' (real ±, imaginary ±) |
| **+/-** | Zoom in/out from center |
| **Arrow keys** | Fine pan adjustment |
| **Space** | Reset view to origin |
| **C** | Cycle color schemes |
| **P/O** | Increase/decrease precision |
| **I** | Cycle iteration counts |
| **H** | Toggle help overlay |
| **ESC** | Exit application |

### Color Schemes

- **Smooth Gradient**: Continuous color interpolation based on iteration count
- **Classic HSV**: Traditional fractal coloring with hue cycling
- **Interior/Exterior**: Simple binary coloring scheme

## Performance Tips

### For Maximum Performance

1. **Use Release Build**: `./build.sh` (default) or `cmake -DCMAKE_BUILD_TYPE=Release`
2. **Lower Precision**: Start with 128-bit precision (`-p 128`)
3. **Reduce Iterations**: Use 100-200 iterations for exploration (`-i 150`)
4. **Smaller Window**: Use 1024x768 instead of higher resolutions

### For Maximum Precision

1. **High Precision**: Use 512+ bit precision (`-p 512`)
2. **More Iterations**: Use 500-1000 iterations (`-i 800`)
3. **Debug Mode**: `./build.sh --debug` for numerical stability checking

## Example Usage Scenarios

### Basic Exploration
```bash
# Start with default parameters
./MeromorphicCollatz

# Explore interesting regions
./MeromorphicCollatz -c -0.75 0.11 -z 100.0
```

### High-Precision Deep Zoom
```bash
# Ultra-deep zoom with high precision
./MeromorphicCollatz -p 1024 -i 1000 -c 0.25 0.0 -z 1e50
```

### Parameter Space Exploration
```bash
# Explore different parameter values
./MeromorphicCollatz -a 2.8 0.3 -m 2.2 -0.1 -i 300
./MeromorphicCollatz -a 3.5 0.0 -m 1.8 0.2 -i 400
```

## Troubleshooting

### Common Build Issues

**CMake can't find MPFR/SFML**
```bash
# Install pkg-config and try again
sudo apt install pkg-config  # Ubuntu/Debian
brew install pkg-config      # macOS
```

**Compilation errors with GCC**
```bash
# Ensure you have C++17 support
gcc --version  # Should be 7.0 or higher
```

**SFML graphics issues**
```bash
# Install graphics drivers
sudo apt install mesa-utils  # Ubuntu/Debian

# Test OpenGL
glxinfo | grep "OpenGL version"
```

### Runtime Issues

**Application won't start**
```bash
# Check library dependencies
ldd ./MeromorphicCollatz  # Linux
otool -L ./MeromorphicCollatz  # macOS

# Verify graphics support
export LIBGL_ALWAYS_SOFTWARE=1  # Software rendering fallback
```

**Performance is slow**
- Reduce precision: Use `-p 128` instead of default 256
- Lower iterations: Use `-i 100` for exploration
- Smaller window: Use `-w 800 600`
- Check if running on integrated graphics

**Numerical instability**
- Increase precision: `-p 512` or higher
- Use debug build for better error reporting
- Check parameter values are reasonable

## Architecture

### Core Components

```
src/
├── Complex.cpp           # High-precision complex arithmetic
├── MeromorphicCollatz.cpp # Fractal iteration engine  
├── FractalRenderer.cpp   # Tile-based rendering system
├── Application.cpp       # UI and event handling
└── main.cpp             # Entry point and CLI parsing

include/
├── Complex.h             # MPFR-based complex numbers
├── MeromorphicCollatz.h  # Mathematical computation
├── FractalRenderer.h     # Rendering abstractions
└── Application.h         # Main application class
```

### Key Features

- **Arbitrary Precision**: MPFR enables zoom levels beyond floating-point limits
- **Tile Caching**: LRU cache system prevents redundant computation
- **Progressive Rendering**: Renders tiles incrementally for responsive UI
- **SIMD Optimization**: Compiler auto-vectorization for performance
- **Memory Efficiency**: Careful memory management for deep zoom levels

## Development

### Adding New Features

The codebase is structured for extensibility:

1. **New Fractal Functions**: Modify `MeromorphicCollatz::evaluate_F()`
2. **Color Schemes**: Add functions in `FractalRenderer::create_*_coloring()`
3. **UI Elements**: Extend `Application::handle_*_input()` methods
4. **Mathematical Operations**: Enhance `Complex` class methods

### Debugging

```bash
# Build debug version
./build.sh --debug --verbose

# Run with debugging
gdb ./MeromorphicCollatz
(gdb) run -a 3.0 0.0 -m 2.0 0.0
```

### Contributing

1. Fork the repository
2. Create feature branch: `git checkout -b feature-name`
3. Follow existing code style and add tests
4. Submit pull request with clear description

## License

This project is released under the MIT License. See LICENSE file for details.

## Acknowledgments

- **MPFR Library**: GNU Multiple Precision Floating-Point Reliable Library
- **SFML**: Simple and Fast Multimedia Library for graphics
- **Mathematical Foundation**: Based on research in complex dynamics and meromorphic extensions

## References

- Milnor, J. "Dynamics in One Complex Variable"
- Devaney, R. "An Introduction to Chaotic Dynamical Systems"
- Beardon, A. "Iteration of Rational Functions"
- Shishikura, M. "The Hausdorff dimension of the boundary of the Mandelbrot set and Julia sets"

---

**Version**: 1.0.0  
**Last Updated**: 2024  
**Minimum System Requirements**: C++17, MPFR 4.0+, SFML 2.5+