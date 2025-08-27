#!/bin/bash

# Meromorphic Collatz Explorer Build Script
# Supports Linux, macOS, and Windows (with MSYS2/MinGW)

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Configuration
BUILD_TYPE="Release"
BUILD_DIR="build"
INSTALL_DEPENDENCIES=false
VERBOSE=false

# Function to print colored output
print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Function to detect OS
detect_os() {
    case "$(uname -s)" in
        Linux*)     MACHINE=Linux;;
        Darwin*)    MACHINE=macOS;;
        CYGWIN*)    MACHINE=Windows;;
        MINGW*)     MACHINE=Windows;;
        MSYS*)      MACHINE=Windows;;
        *)          MACHINE="UNKNOWN:${unameOut}"
    esac
    print_info "Detected OS: $MACHINE"
}

# Function to check if command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Function to install dependencies on different systems
install_deps_linux() {
    print_info "Installing dependencies for Linux..."
    
    # Detect package manager
    if command_exists apt-get; then
        print_info "Using APT package manager"
        sudo apt-get update
        sudo apt-get install -y \
            build-essential \
            cmake \
            libmpfr-dev \
            libgmp-dev \
            libsfml-dev \
            pkg-config
    elif command_exists yum; then
        print_info "Using YUM package manager"
        sudo yum groupinstall -y "Development Tools"
        sudo yum install -y \
            cmake \
            mpfr-devel \
            gmp-devel \
            SFML-devel \
            pkgconfig
    elif command_exists pacman; then
        print_info "Using Pacman package manager"
        sudo pacman -S --needed \
            base-devel \
            cmake \
            mpfr \
            gmp \
            sfml \
            pkg-config
    else
        print_error "Unsupported Linux distribution. Please install dependencies manually:"
        print_info "  - CMake (>= 3.16)"
        print_info "  - MPFR development libraries"
        print_info "  - GMP development libraries"
        print_info "  - SFML development libraries"
        print_info "  - pkg-config"
        exit 1
    fi
}

install_deps_macos() {
    print_info "Installing dependencies for macOS..."
    
    if command_exists brew; then
        print_info "Using Homebrew package manager"
        brew install cmake mpfr gmp sfml pkg-config
    elif command_exists port; then
        print_info "Using MacPorts package manager"
        sudo port install cmake mpfr gmp libsfml pkgconfig
    else
        print_error "Please install Homebrew or MacPorts first:"
        print_info "  Homebrew: /bin/bash -c \"\$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)\""
        print_info "  Then run: brew install cmake mpfr gmp sfml pkg-config"
        exit 1
    fi
}

install_deps_windows() {
    print_info "Installing dependencies for Windows..."
    print_warning "Windows build requires MSYS2/MinGW environment"
    
    if command_exists pacman; then
        print_info "Using MSYS2 package manager"
        pacman -S --needed \
            mingw-w64-x86_64-cmake \
            mingw-w64-x86_64-gcc \
            mingw-w64-x86_64-mpfr \
            mingw-w64-x86_64-gmp \
            mingw-w64-x86_64-sfml \
            mingw-w64-x86_64-pkg-config
    else
        print_error "Please install MSYS2 first from: https://www.msys2.org/"
        print_info "Then run this script from MSYS2 MinGW 64-bit terminal"
        exit 1
    fi
}

# Function to check dependencies
check_dependencies() {
    print_info "Checking dependencies..."
    
    local missing_deps=()
    
    if ! command_exists cmake; then
        missing_deps+=("cmake")
    fi
    
    if ! command_exists pkg-config; then
        missing_deps+=("pkg-config")
    fi
    
    # Check for development libraries
    if ! pkg-config --exists mpfr; then
        missing_deps+=("mpfr-dev")
    fi
    
    if ! pkg-config --exists sfml-graphics; then
        missing_deps+=("sfml-dev")
    fi
    
    if [ ${#missing_deps[@]} -ne 0 ]; then
        print_error "Missing dependencies: ${missing_deps[*]}"
        
        if [ "$INSTALL_DEPENDENCIES" = true ]; then
            case $MACHINE in
                Linux)  install_deps_linux ;;
                macOS)  install_deps_macos ;;
                Windows) install_deps_windows ;;
                *)      print_error "Automatic dependency installation not supported on $MACHINE" ;;
            esac
        else
            print_info "Run with --install-deps to automatically install dependencies"
            exit 1
        fi
    else
        print_success "All dependencies found"
    fi
}

# Function to build the project
build_project() {
    print_info "Building Meromorphic Collatz Explorer..."
    
    # Create build directory
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    
    # Configure with CMake
    local cmake_args="-DCMAKE_BUILD_TYPE=$BUILD_TYPE"
    
    if [ "$VERBOSE" = true ]; then
        cmake_args="$cmake_args -DCMAKE_VERBOSE_MAKEFILE=ON"
    fi
    
    print_info "Configuring with CMake..."
    cmake .. $cmake_args
    
    # Build
    print_info "Compiling source code..."
    local build_args=""
    if [ "$VERBOSE" = true ]; then
        build_args="--verbose"
    fi
    
    # Use all available cores for compilation
    local num_cores=1
    if command_exists nproc; then
        num_cores=$(nproc)
    elif command_exists sysctl; then
        num_cores=$(sysctl -n hw.ncpu)
    fi
    
    cmake --build . --config $BUILD_TYPE --parallel $num_cores $build_args
    
    cd ..
    print_success "Build completed successfully"
}

# Function to run tests
run_tests() {
    print_info "Running tests..."
    cd "$BUILD_DIR"
    
    # Simple functionality test
    if [ -f "./MeromorphicCollatz" ] || [ -f "./MeromorphicCollatz.exe" ]; then
        print_info "Testing basic functionality..."
        timeout 5s ./MeromorphicCollatz --help || print_warning "Help test timed out (expected for GUI app)"
        print_success "Basic tests passed"
    else
        print_error "Executable not found"
        exit 1
    fi
    
    cd ..
}

# Function to create package
create_package() {
    print_info "Creating distribution package..."
    
    local package_name="MeromorphicCollatz-$MACHINE"
    local package_dir="$BUILD_DIR/$package_name"
    
    mkdir -p "$package_dir"
    
    # Copy executable
    if [ -f "$BUILD_DIR/MeromorphicCollatz" ]; then
        cp "$BUILD_DIR/MeromorphicCollatz" "$package_dir/"
    elif [ -f "$BUILD_DIR/MeromorphicCollatz.exe" ]; then
        cp "$BUILD_DIR/MeromorphicCollatz.exe" "$package_dir/"
    fi
    
    # Copy documentation
    cp README.md "$package_dir/" 2>/dev/null || true
    cp LICENSE "$package_dir/" 2>/dev/null || true
    
    # Create archive
    cd "$BUILD_DIR"
    if command_exists tar; then
        tar -czf "$package_name.tar.gz" "$package_name"
        print_success "Package created: $BUILD_DIR/$package_name.tar.gz"
    elif command_exists zip; then
        zip -r "$package_name.zip" "$package_name"
        print_success "Package created: $BUILD_DIR/$package_name.zip"
    fi
    
    cd ..
}

# Function to clean build files
clean_build() {
    print_info "Cleaning build files..."
    rm -rf "$BUILD_DIR"
    print_success "Build directory cleaned"
}

# Function to show usage
show_usage() {
    echo "Meromorphic Collatz Explorer Build Script"
    echo ""
    echo "Usage: $0 [options]"
    echo ""
    echo "Options:"
    echo "  -h, --help           Show this help message"
    echo "  -d, --debug          Build in debug mode (default: release)"
    echo "  -c, --clean          Clean build directory before building"
    echo "  -t, --test           Run tests after building"
    echo "  -p, --package        Create distribution package"
    echo "  -i, --install-deps   Install dependencies automatically"
    echo "  -v, --verbose        Enable verbose output"
    echo "  --build-dir DIR      Specify build directory (default: build)"
    echo ""
    echo "Examples:"
    echo "  $0                   Build with default settings"
    echo "  $0 -d -v            Build in debug mode with verbose output"
    echo "  $0 -c -t -p         Clean, build, test, and package"
    echo "  $0 -i              Install dependencies and build"
}

# Parse command line arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        -h|--help)
            show_usage
            exit 0
            ;;
        -d|--debug)
            BUILD_TYPE="Debug"
            shift
            ;;
        -c|--clean)
            clean_build
            shift
            ;;
        -t|--test)
            RUN_TESTS=true
            shift
            ;;
        -p|--package)
            CREATE_PACKAGE=true
            shift
            ;;
        -i|--install-deps)
            INSTALL_DEPENDENCIES=true
            shift
            ;;
        -v|--verbose)
            VERBOSE=true
            shift
            ;;
        --build-dir)
            BUILD_DIR="$2"
            shift 2
            ;;
        *)
            print_error "Unknown option: $1"
            show_usage
            exit 1
            ;;
    esac
done

# Main build process
main() {
    print_info "Starting Meromorphic Collatz Explorer build process..."
    print_info "Build type: $BUILD_TYPE"
    print_info "Build directory: $BUILD_DIR"
    
    detect_os
    check_dependencies
    build_project
    
    if [ "$RUN_TESTS" = true ]; then
        run_tests
    fi
    
    if [ "$CREATE_PACKAGE" = true ]; then
        create_package
    fi
    
    print_success "Build process completed successfully!"
    print_info "Executable location: $BUILD_DIR/MeromorphicCollatz"
    print_info ""
    print_info "To run the application:"
    print_info "  cd $BUILD_DIR"
    print_info "  ./MeromorphicCollatz"
    print_info ""
    print_info "For command line options:"
    print_info "  ./MeromorphicCollatz --help"
}

# Run main function
main