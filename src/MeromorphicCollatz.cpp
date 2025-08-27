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
    
    std::cout << "MeromorphicCollatz created with a=" << param_a_.to_string() 
              << ", m=" << param_m_.to_string() << std::endl;
}

Complex MeromorphicCollatz::evaluate_P(const Complex& z, const Complex& m) const {
    try {
        // P(x) = (1/m) * Σ(j=0 to m-1) ω^(jx) where ω = e^(2πi/m)
        // This is the exact formula from the mathematical theory
        
        const double pi = M_PI;
        const double m_real = m.real_as_double();
        
        // For integer m, we can compute this exactly
        if (std::abs(m.imag_as_double()) < 1e-10 && m_real > 1.0) {
            int m_int = static_cast<int>(std::round(m_real));
            
            // ω = e^(2πi/m)
            Complex omega = Complex(0.0, 2.0 * pi / m_int).exp();
            
            Complex sum = Complex::zero(z.precision());
            Complex omega_power = Complex::one(z.precision());
            
            for (int j = 0; j < m_int; ++j) {
                // ω^(jx) = (ω^j)^x
                Complex omega_j = omega_power;
                Complex omega_jx = (omega_j * z).exp(); // e^(jx * ln(ω)) = e^(jx * 2πi/m)
                sum = sum + omega_jx;
                omega_power = omega_power * omega;
            }
            
            Complex result = sum / m;
            
            if (result.is_nan() || result.is_infinite()) {
                return Complex::zero(z.precision());
            }
            
            return result;
        }
        
        // For non-integer m, use the continuous approximation
        // P(z) ≈ sin(πz)/(m*sin(πz/m)) * exp(iπ(m-1)z/m)
        Complex pi_z = z * pi;
        Complex pi_z_over_m = pi_z / m;
        
        Complex sin_pi_z = pi_z.sin();
        Complex sin_pi_z_over_m = pi_z_over_m.sin();
        
        if (sin_pi_z_over_m.magnitude() < POLE_THRESHOLD) {
            return Complex::zero(z.precision());
        }
        
        Complex ratio = sin_pi_z / (m * sin_pi_z_over_m);
        
        Complex m_minus_1 = m - Complex::one(m.precision());
        Complex i_pi = Complex(0.0, pi);
        Complex exp_arg = i_pi * m_minus_1 * z / m;
        Complex exp_term = exp_arg.exp();
        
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
        // R(t) = (m-1)/2 - Σ(k=1 to m-1) ω^(k(t+1))/(ω^k - 1)
        // This is the exact remainder formula from the mathematical theory
        
        const double pi = M_PI;
        const double m_real = m.real_as_double();
        
        // For integer m, compute exactly
        if (std::abs(m.imag_as_double()) < 1e-10 && m_real > 1.0) {
            int m_int = static_cast<int>(std::round(m_real));
            
            // ω = e^(2πi/m)
            Complex omega = Complex(0.0, 2.0 * pi / m_int).exp();
            
            Complex result = Complex((m_int - 1.0) / 2.0, 0.0);
            Complex z_plus_1 = z + Complex::one(z.precision());
            
            Complex omega_k = omega;
            for (int k = 1; k < m_int; ++k) {
                Complex numerator = (omega_k * z_plus_1).exp(); // ω^(k(z+1))
                Complex denominator = omega_k - Complex::one(omega_k.precision());
                
                if (denominator.magnitude() > TINY_EPSILON) {
                    result = result - numerator / denominator;
                }
                
                omega_k = omega_k * omega;
            }
            
            if (result.is_nan() || result.is_infinite()) {
                // Fallback to modular arithmetic approximation
                return z * 0.5;
            }
            
            return result;
        }
        
        // For non-integer m, use approximation
        return z * 0.5;
        
    } catch (...) {
        return z * 0.5;
    }
}

Complex MeromorphicCollatz::evaluate_B(const Complex& z) const {
    try {
        // B(x) = ax + (m+1)/2 + Σ(k=1 to m-1) ω^(k(ax+1))/(ω^k - 1)
        // This is the exact formula from the mathematical theory
        
        const double pi = M_PI;
        const double m_real = param_m_.real_as_double();
        
        Complex ax = param_a_ * z;
        
        // For integer m, compute exactly
        if (std::abs(param_m_.imag_as_double()) < 1e-10 && m_real > 1.0) {
            int m_int = static_cast<int>(std::round(m_real));
            
            // ω = e^(2πi/m)
            Complex omega = Complex(0.0, 2.0 * pi / m_int).exp();
            
            Complex result = ax + Complex((m_int + 1.0) / 2.0, 0.0);
            Complex ax_plus_1 = ax + Complex::one(z.precision());
            
            Complex omega_k = omega;
            for (int k = 1; k < m_int; ++k) {
                Complex numerator = (omega_k * ax_plus_1).exp(); // ω^(k(ax+1))
                Complex denominator = omega_k - Complex::one(omega_k.precision());
                
                if (denominator.magnitude() > TINY_EPSILON) {
                    result = result + numerator / denominator;
                }
                
                omega_k = omega_k * omega;
            }
            
            if (result.is_nan() || result.is_infinite()) {
                return ax + param_m_; // Fallback
            }
            
            return result;
        }
        
        // For non-integer m, use the original approximation
        Complex rm_az = evaluate_Rm(ax, param_m_);
        Complex result = ax + param_m_ - rm_az;
        
        if (result.is_nan() || result.is_infinite()) {
            return ax + param_m_;
        }
        
        return result;
        
    } catch (...) {
        return param_a_ * z + param_m_;
    }
}

Complex MeromorphicCollatz::evaluate_F(const Complex& z) const {
    try {
        // F(x) = B(x) + P(x)(x/m - B(x))
        // This is the exact branch-free formula from the mathematical theory
        
        Complex B_z = evaluate_B(z);
        Complex P_z = evaluate_P(z, param_m_);
        Complex z_over_m = z / param_m_;
        Complex diff = z_over_m - B_z;
        
        Complex result = B_z + P_z * diff;
        
        if (result.is_nan() || result.is_infinite()) {
            // Fallback to simple linear map
            return param_a_ * z + param_m_;
        }
        
        return result;
        
    } catch (...) {
        return param_a_ * z + param_m_;
    }
}

IterationResult MeromorphicCollatz::iterate(const Complex& z0) const {
    IterationResult result;
    Complex z = z0;
    
    // Add tiny perturbation for numerical stability (matching JavaScript)
    Complex tiny(TINY_EPSILON, 0.0, z0.precision());
    
    for (int n = 1; n <= max_iterations_; ++n) {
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
        
        // Apply the meromorphic function with tiny perturbation
        Complex z_safe = z + tiny;
        Complex z_new = evaluate_F(z_safe);
        
        // Check for numerical issues
        if (z_new.is_nan() || z_new.is_infinite()) {
            result.escaped = true;
            result.iterations = n;
            result.final_value = z;
            result.smooth_value = n;
            return result;
        }
        
        z = z_new;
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