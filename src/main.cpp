#include "Application.h"
#include "Complex.h"
#include <iostream>
#include <exception>
#include <string>
#include <sstream>

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [options]\n\n";
    std::cout << "Options:\n";
    std::cout << "  -a REAL IMAG     Set parameter 'a' (default: 3.0 0.0)\n";
    std::cout << "  -m REAL IMAG     Set parameter 'm' (default: 2.0 0.0)\n";
    std::cout << "  -c REAL IMAG     Set initial center (default: 0.0 0.0)\n";
    std::cout << "  -z ZOOM          Set initial zoom level (default: 1.0)\n";
    std::cout << "  -i ITERATIONS    Set max iterations (default: 256)\n";
    std::cout << "  -p PRECISION     Set MPFR precision in bits (default: 256)\n";
    std::cout << "  -w WIDTH HEIGHT  Set window size (default: 1200x800)\n";
    std::cout << "  -h, --help       Show this help message\n";
    std::cout << "\nExamples:\n";
    std::cout << "  " << program_name << " -a 3.1 0.2 -m 2.0 0.1\n";
    std::cout << "  " << program_name << " -c -0.5 0.5 -z 10.0 -i 500\n";
    std::cout << "  " << program_name << " -p 512 -w 1920 1080\n";
    std::cout << "\nInteractive Controls:\n";
    std::cout << "  Mouse wheel: Zoom in/out\n";
    std::cout << "  Mouse drag: Pan view\n";
    std::cout << "  A/S/D/F: Adjust parameter 'a' (real ±, imag ±)\n";
    std::cout << "  Q/W/E/R: Adjust parameter 'm' (real ±, imag ±)\n";
    std::cout << "  +/- keys: Zoom in/out\n";
    std::cout << "  Space: Reset to origin\n";
    std::cout << "  C: Cycle color schemes\n";
    std::cout << "  P/O: Increase/decrease precision\n";
    std::cout << "  I: Cycle iteration counts\n";
    std::cout << "  H: Toggle help overlay\n";
    std::cout << "  ESC: Exit\n";
}

struct CommandLineArgs {
    Complex param_a = Complex(3.0, 0.0);
    Complex param_m = Complex(2.0, 0.0);
    Complex center = Complex(0.0, 0.0);
    double zoom = 1.0;
    int max_iterations = 256;
    mpfr_prec_t precision = 256;
    int window_width = 1200;
    int window_height = 800;
    bool show_help = false;
    bool has_error = false;
    std::string error_message;
};

CommandLineArgs parse_command_line(int argc, char* argv[]) {
    CommandLineArgs args;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            args.show_help = true;
            return args;
        } else if (arg == "-a" && i + 2 < argc) {
            try {
                double real = std::stod(argv[++i]);
                double imag = std::stod(argv[++i]);
                args.param_a = Complex(real, imag);
            } catch (const std::exception& e) {
                args.has_error = true;
                args.error_message = "Invalid parameter 'a' values";
                return args;
            }
        } else if (arg == "-m" && i + 2 < argc) {
            try {
                double real = std::stod(argv[++i]);
                double imag = std::stod(argv[++i]);
                args.param_m = Complex(real, imag);
            } catch (const std::exception& e) {
                args.has_error = true;
                args.error_message = "Invalid parameter 'm' values";
                return args;
            }
        } else if (arg == "-c" && i + 2 < argc) {
            try {
                double real = std::stod(argv[++i]);
                double imag = std::stod(argv[++i]);
                args.center = Complex(real, imag);
            } catch (const std::exception& e) {
                args.has_error = true;
                args.error_message = "Invalid center coordinates";
                return args;
            }
        } else if (arg == "-z" && i + 1 < argc) {
            try {
                args.zoom = std::stod(argv[++i]);
                if (args.zoom <= 0) {
                    args.has_error = true;
                    args.error_message = "Zoom level must be positive";
                    return args;
                }
            } catch (const std::exception& e) {
                args.has_error = true;
                args.error_message = "Invalid zoom level";
                return args;
            }
        } else if (arg == "-i" && i + 1 < argc) {
            try {
                args.max_iterations = std::stoi(argv[++i]);
                if (args.max_iterations < 10 || args.max_iterations > 10000) {
                    args.has_error = true;
                    args.error_message = "Iterations must be between 10 and 10000";
                    return args;
                }
            } catch (const std::exception& e) {
                args.has_error = true;
                args.error_message = "Invalid iteration count";
                return args;
            }
        } else if (arg == "-p" && i + 1 < argc) {
            try {
                int prec = std::stoi(argv[++i]);
                if (prec < 53 || prec > 4096) {
                    args.has_error = true;
                    args.error_message = "Precision must be between 53 and 4096 bits";
                    return args;
                }
                args.precision = static_cast<mpfr_prec_t>(prec);
            } catch (const std::exception& e) {
                args.has_error = true;
                args.error_message = "Invalid precision value";
                return args;
            }
        } else if (arg == "-w" && i + 2 < argc) {
            try {
                args.window_width = std::stoi(argv[++i]);
                args.window_height = std::stoi(argv[++i]);
                if (args.window_width < 400 || args.window_height < 300) {
                    args.has_error = true;
                    args.error_message = "Window size must be at least 400x300";
                    return args;
                }
                if (args.window_width > 7680 || args.window_height > 4320) {
                    args.has_error = true;
                    args.error_message = "Window size too large (max 7680x4320)";
                    return args;
                }
            } catch (const std::exception& e) {
                args.has_error = true;
                args.error_message = "Invalid window dimensions";
                return args;
            }
        } else {
            args.has_error = true;
            args.error_message = "Unknown option: " + arg;
            return args;
        }
    }
    
    return args;
}

void print_startup_info(const CommandLineArgs& args) {
    std::cout << "\n";
    std::cout << "================================================================\n";
    std::cout << "              Meromorphic Collatz Explorer v1.0                \n";
    std::cout << "                High-Precision Fractal Renderer                \n";
    std::cout << "================================================================\n";
    std::cout << "\n";
    std::cout << "Configuration:\n";
    std::cout << "  Parameter a:     " << args.param_a.to_string(6) << "\n";
    std::cout << "  Parameter m:     " << args.param_m.to_string(6) << "\n";
    std::cout << "  Initial center:  " << args.center.to_string(6) << "\n";
    std::cout << "  Initial zoom:    " << std::scientific << args.zoom << "\n";
    std::cout << "  Max iterations:  " << args.max_iterations << "\n";
    std::cout << "  MPFR precision:  " << args.precision << " bits\n";
    std::cout << "  Window size:     " << args.window_width << "x" << args.window_height << "\n";
    std::cout << "\n";
    std::cout << "Mathematical Function:\n";
    std::cout << "  F(z) = B(z) + P(z;m)(z/m - B(z))\n";
    std::cout << "  where B(z) = az + m - R_m(az)\n";
    std::cout << "  and P(z;m) = sin(pi*z)/(m*sin(pi*z/m)) * exp(i*pi*(m-1)*z/m)\n";
    std::cout << "\n";
    std::cout << "Press 'H' in the application for interactive controls.\n";
    std::cout << "Starting application...\n\n";
}

int main(int argc, char* argv[]) {
    try {
        // Parse command line arguments
        CommandLineArgs args = parse_command_line(argc, argv);
        
        if (args.show_help) {
            print_usage(argv[0]);
            return 0;
        }
        
        if (args.has_error) {
            std::cerr << "Error: " << args.error_message << "\n\n";
            print_usage(argv[0]);
            return 1;
        }
        
        // Set MPFR precision globally
        Complex::set_default_precision(args.precision);
        
        // Create and configure application
        Application app;
        
        if (!app.initialize()) {
            std::cerr << "Failed to initialize application\n";
            std::cerr << "This might be due to:\n";
            std::cerr << "  - Graphics driver issues\n";
            std::cerr << "  - Missing OpenGL support\n";
            std::cerr << "  - SFML window creation failure\n";
            std::cerr << "\nTry running with software rendering:\n";
            std::cerr << "  set LIBGL_ALWAYS_SOFTWARE=1\n";
            std::cerr << "  MeromorphicCollatz.exe\n";
            return 1;
        }
        
        // Apply command line configuration
        app.set_window_size(args.window_width, args.window_height);
        app.set_initial_parameters(args.param_a, args.param_m);
        app.set_initial_view(args.center, args.zoom);
        
        // Print startup information
        print_startup_info(args);
        
        // Run the application
        app.run();
        
        // Clean shutdown
        app.shutdown();
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        std::cerr << "\nThis might be due to:\n";
        std::cerr << "  - Missing MPFR library installation\n";
        std::cerr << "  - Missing SFML library installation\n";
        std::cerr << "  - Graphics driver issues\n";
        std::cerr << "  - Insufficient system resources\n";
        std::cerr << "\nPlease check the README.md for installation instructions.\n";
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error occurred\n";
        return 1;
    }
}

// Version information for library checking
extern "C" {
    const char* get_version_info() {
        return "MeromorphicCollatz v1.0.0 - Built with MPFR and SFML";
    }
    
    void print_build_info() {
        std::cout << "Build Information:\n";
        std::cout << "  Compiler: " << 
#ifdef __clang__
            "Clang " << __clang_major__ << "." << __clang_minor__ << "." << __clang_patchlevel__ << "\n";
#elif defined(__GNUC__)
            "GCC " << __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__ << "\n";
#elif defined(_MSC_VER)
            "MSVC " << _MSC_VER << "\n";
#else
            "Unknown\n";
#endif
        
        std::cout << "  C++ Standard: C++" << __cplusplus / 100 % 100 << "\n";
        
#ifdef MPFR_VERSION_STRING
        std::cout << "  MPFR Version: " << MPFR_VERSION_STRING << "\n";
#endif
        
#ifdef SFML_VERSION_MAJOR
        std::cout << "  SFML Version: " << SFML_VERSION_MAJOR << "." 
                  << SFML_VERSION_MINOR << "." << SFML_VERSION_PATCH << "\n";
#endif
        
        std::cout << "  Default Precision: " << Complex::get_default_precision() << " bits\n";
        std::cout << "\n";
    }
}