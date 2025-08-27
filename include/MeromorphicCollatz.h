#pragma once

#include "Complex.h"
#include <vector>

/**
 * Result of a fractal iteration calculation
 */
struct IterationResult {
    bool escaped;           // True if the point escaped to infinity
    int iterations;         // Number of iterations before escape/bailout
    Complex final_value;    // Final z value
    double smooth_value;    // Smoothed iteration count for better coloring
    
    IterationResult() : escaped(false), iterations(0), smooth_value(0.0) {}
};

/**
 * Meromorphic Collatz fractal calculator
 * Implements the meromorphic extension: F_{a,m}(z) = B(z) + P(z;m)(z/m - B(z))
 */
class MeromorphicCollatz {
private:
    Complex param_a_;      // Complex parameter 'a' (default: 3+0i)
    Complex param_m_;      // Complex parameter 'm' (default: 2+0i)
    int max_iterations_;   // Maximum iterations before bailout
    double bailout_radius_; // Escape radius
    
    // Internal calculation helpers
    Complex evaluate_P(const Complex& z, const Complex& m) const;
    Complex evaluate_Rm(const Complex& z, const Complex& m) const;
    Complex evaluate_B(const Complex& z) const;
    Complex evaluate_F(const Complex& z) const;
    
    // Numerical stability helpers
    static constexpr double TINY_EPSILON = 1e-15;
    static constexpr double POLE_THRESHOLD = 1e-12;

public:
    // Constructor
    MeromorphicCollatz(
        const Complex& param_a = Complex(3.0, 0.0),
        const Complex& param_m = Complex(2.0, 0.0),
        int max_iterations = 256,
        double bailout_radius = 1000.0
    );
    
    // Parameter accessors and mutators
    const Complex& param_a() const { return param_a_; }
    const Complex& param_m() const { return param_m_; }
    int max_iterations() const { return max_iterations_; }
    double bailout_radius() const { return bailout_radius_; }
    
    void set_param_a(const Complex& a) { param_a_ = a; }
    void set_param_m(const Complex& m) { param_m_ = m; }
    void set_max_iterations(int max_iter) { max_iterations_ = max_iter; }
    void set_bailout_radius(double radius) { bailout_radius_ = radius; }
    
    // Core iteration function
    IterationResult iterate(const Complex& z0) const;
    
    // Batch calculation for performance
    std::vector<IterationResult> iterate_batch(const std::vector<Complex>& points) const;
    
    // Utility functions
    bool is_likely_in_set(const Complex& z0, int quick_iterations = 50) const;
    Complex find_derivative(const Complex& z, double h = 1e-8) const;
    
    // Debug/analysis functions
    std::string get_parameters_string() const;
    void print_iteration_trace(const Complex& z0, int max_trace_iterations = 10) const;
};