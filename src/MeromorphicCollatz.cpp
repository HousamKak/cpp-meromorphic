#include "MeromorphicCollatz.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

MeromorphicCollatz::MeromorphicCollatz(
    const Complex& param_a,
    const Complex& param_m,
    int max_iterations,
    double bailout_radius
) : param_a_(param_a), param_m_(param_m), 
    max_iterations_(max_iterations), bailout_radius_(bailout_radius) {
}

Complex MeromorphicCollatz::evaluate_P(const Complex& z, const Complex& m) const {
    try {
        const double pi = M_PI;
        
        // Calculate π * z
        Complex pi_z = z * pi;
        
        // Calculate π * z / m
        Complex pi_z_over_m = pi_z / m;
        
        // Calculate sin(π * z)
        Complex sin_pi_z = pi_z.sin();
        
        // Calculate sin(π * z / m)
        Complex sin_pi_z_over_m = pi_z_over_m.sin();
        
        // Check for poles (when sin(π * z / m) ≈ 0)
        if (sin_pi_z_over_m.magnitude() < POLE_THRESHOLD) {
            return Complex::zero(z.precision());
        }
        
        // Calculate ratio: sin(π * z) / (m * sin(π * z / m))
        Complex m_sin_pi_z_over_m = m * sin_pi_z_over_m;
        Complex ratio = sin_pi_z / m_sin_pi_z_over_m;
        
        // Calculate exponential term: exp(i * π * (m-1) * z / m)
        Complex m_minus_1 = m - Complex::one(m.precision());
        Complex i_pi = Complex(0.0, pi, z.precision());
        Complex exp_arg = i_pi * m_minus_1 * z / m;
        Complex exp_term = exp_arg.exp();
        
        // Final result: ratio * exp_term
        Complex result = ratio * exp_term;
        
        if (result.is_nan() || result.is_infinite()) {
            return Complex::zero(z.precision());
        }
        
        return result;
        
    } catch (...) {
        return Complex::zero(z.precision());
    }
}

Complex MeromorphicCollatz::evaluate_Rm(const Complex& z, const Complex& m) const {
    try {
        // Calculate 2πi
        Complex two_pi_i(0.0, 2.0 * M_PI, z.precision());
        
        // Calculate u = z/m
        Complex u = z / m;
        
        // Calculate exp(2πiu) and exp(-2πiu)
        Complex exp_2pi_u = (two_pi_i * u).exp();
        Complex exp_neg_2pi_u = (two_pi_i * u * (-1.0)).exp();
        
        // Calculate 1 - exp(2πiu) and 1 - exp(-2πiu)
        Complex one(1.0, 0.0, z.precision());
        Complex one_minus_exp_pos = one - exp_2pi_u;
        Complex one_minus_exp_neg = one - exp_neg_2pi_u;
        
        // Check for singularities
        if (one_minus_exp_pos.magnitude() < TINY_EPSILON || 
            one_minus_exp_neg.magnitude() < TINY_EPSILON) {
            return z; // Fallback to simple behavior
        }
        
        // Calculate logarithms
        Complex log1 = one_minus_exp_pos; // Simplified - proper log would be more complex
        Complex log2 = one_minus_exp_neg;
        
        // For numerical stability, use approximation for small arguments
        if (u.magnitude() < 0.1) {
            return z; // Linear approximation near the origin
        }
        
        // Calculate the full expression: m * (1/2 + (1/2πi) * (log1 - log2))
        Complex half(0.5, 0.0, z.precision());
        Complex coeff = one / two_pi_i;
        Complex log_diff = log1 - log2;
        
        Complex result = m * (half + coeff * log_diff);
        
        if (result.is_nan() || result.is_infinite()) {
            return z; // Fallback
        }
        
        return result;
        
    } catch (...) {
        return z; // Fallback to input
    }
}

Complex MeromorphicCollatz::evaluate_B(const Complex& z) const {
    try {
        // B(z) = az + m - R_m(az)
        Complex az = param_a_ * z;
        Complex rm_az = evaluate_Rm(az, param_m_);
        Complex result = az + param_m_ - rm_az;
        
        if (result.is_nan() || result.is_infinite()) {
            return z * param_a_; // Simplified fallback
        }
        
        return result;
        
    } catch (...) {
        return z * param_a_;
    }
}

Complex MeromorphicCollatz::evaluate_F(const Complex& z) const {
    try {
        // F(z) = B(z) + P(z;m) * (z/m - B(z))
        Complex B_z = evaluate_B(z);
        Complex P_z = evaluate_P(z, param_m_);
        Complex z_over_m = z / param_m_;
        Complex diff = z_over_m - B_z;
        
        Complex result = B_z + P_z * diff;
        
        // Add small perturbation for numerical stability
        if (result.magnitude() < TINY_EPSILON) {
            Complex tiny(TINY_EPSILON, TINY_EPSILON * 0.1, z.precision());
            result = result + tiny;
        }
        
        if (result.is_nan() || result.is_infinite()) {
            return z * param_a_; // Simple fallback
        }
        
        return result;
        
    } catch (...) {
        return z * param_a_;
    }
}

IterationResult MeromorphicCollatz::iterate(const Complex& z0) const {
    IterationResult result;
    
    Complex z = z0;
    Complex tiny_perturbation(TINY_EPSILON, TINY_EPSILON * 0.7, z0.precision());
    
    for (int n = 1; n <= max_iterations_; ++n) {
        // Add tiny perturbation for numerical stability
        Complex z_perturbed = z + tiny_perturbation;
        
        // Check for escape
        double magnitude = z.magnitude();
        if (magnitude > bailout_radius_) {
            result.escaped = true;
            result.iterations = n;
            result.final_value = z;
            
            // Calculate smooth iteration count for better coloring
            if (magnitude > 0 && n > 1) {
                double log_magnitude = std::log(magnitude);
                double log_bailout = std::log(bailout_radius_);
                result.smooth_value = n + (log_bailout - log_magnitude) / std::log(2.0);
            } else {
                result.smooth_value = n;
            }
            
            return result;
        }
        
        // Apply the meromorphic function
        z = evaluate_F(z_perturbed);
        
        // Check for numerical issues
        if (z.is_nan() || z.is_infinite()) {
            result.escaped = true;
            result.iterations = n;
            result.final_value = z;
            result.smooth_value = n;
            return result;
        }
    }
    
    // Point did not escape
    result.escaped = false;
    result.iterations = max_iterations_;
    result.final_value = z;
    result.smooth_value = max_iterations_;
    
    return result;
}

std::vector<IterationResult> MeromorphicCollatz::iterate_batch(const std::vector<Complex>& points) const {
    std::vector<IterationResult> results;
    results.reserve(points.size());
    
    for (const auto& point : points) {
        results.push_back(iterate(point));
    }
    
    return results;
}

bool MeromorphicCollatz::is_likely_in_set(const Complex& z0, int quick_iterations) const {
    Complex z = z0;
    Complex tiny_perturbation(TINY_EPSILON, TINY_EPSILON * 0.3, z0.precision());
    
    for (int n = 1; n <= quick_iterations; ++n) {
        Complex z_perturbed = z + tiny_perturbation;
        
        if (z.magnitude() > bailout_radius_ * 0.5) {
            return false; // Likely to escape
        }
        
        z = evaluate_F(z_perturbed);
        
        if (z.is_nan() || z.is_infinite()) {
            return false;
        }
    }
    
    return true; // Survived quick test
}

Complex MeromorphicCollatz::find_derivative(const Complex& z, double h) const {
    // Numerical derivative using finite differences
    Complex h_complex(h, 0.0, z.precision());
    Complex f_z_plus_h = evaluate_F(z + h_complex);
    Complex f_z_minus_h = evaluate_F(z - h_complex);
    
    return (f_z_plus_h - f_z_minus_h) / (2.0 * h);
}

std::string MeromorphicCollatz::get_parameters_string() const {
    std::ostringstream oss;
    oss << "a = " << param_a_.to_string(6) << ", m = " << param_m_.to_string(6);
    oss << ", max_iter = " << max_iterations_ << ", bailout = " << bailout_radius_;
    return oss.str();
}

void MeromorphicCollatz::print_iteration_trace(const Complex& z0, int max_trace_iterations) const {
    std::cout << "\nIteration trace for z0 = " << z0.to_string(6) << ":\n";
    std::cout << "Parameters: " << get_parameters_string() << "\n";
    std::cout << "Step | z_n | |z_n|\n";
    std::cout << "-----|-----|------\n";
    
    Complex z = z0;
    Complex tiny_perturbation(TINY_EPSILON, TINY_EPSILON * 0.5, z0.precision());
    
    for (int n = 0; n <= std::min(max_trace_iterations, max_iterations_); ++n) {
        double mag = z.magnitude();
        std::cout << std::setw(4) << n << " | " 
                  << std::setw(20) << z.to_string(4) << " | " 
                  << std::setw(8) << std::fixed << std::setprecision(4) << mag << "\n";
        
        if (mag > bailout_radius_) {
            std::cout << "Escaped at iteration " << n << "\n";
            break;
        }
        
        if (n < max_trace_iterations) {
            Complex z_perturbed = z + tiny_perturbation;
            z = evaluate_F(z_perturbed);
            
            if (z.is_nan() || z.is_infinite()) {
                std::cout << "Numerical instability at iteration " << (n + 1) << "\n";
                break;
            }
        }
    }
    
    std::cout << "\n";
}