#pragma once

#include <mpfr.h>
#include <string>
#include <cmath>

/**
 * High-precision complex number class using MPFR
 * Supports arbitrary precision arithmetic for deep zoom exploration
 */
class Complex {
private:
    mpfr_t real_, imag_;
    static mpfr_prec_t default_precision_;

public:
    // Constructors
    Complex(mpfr_prec_t precision = 0);
    Complex(double real, double imag = 0.0, mpfr_prec_t precision = 0);
    Complex(const Complex& other);
    Complex(Complex&& other) noexcept;
    
    // Destructor
    ~Complex();
    
    // Assignment operators
    Complex& operator=(const Complex& other);
    Complex& operator=(Complex&& other) noexcept;
    
    // Accessors
    double real_as_double() const;
    double imag_as_double() const;
    mpfr_prec_t precision() const;
    
    // Set values
    void set_real(double val);
    void set_imag(double val);
    void set(double real, double imag);
    void set_precision(mpfr_prec_t prec);
    
    // Arithmetic operations
    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;
    
    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);
    
    // Scalar operations
    Complex operator*(double scalar) const;
    Complex operator/(double scalar) const;
    Complex& operator*=(double scalar);
    Complex& operator/=(double scalar);
    
    // Mathematical functions
    double magnitude() const;
    double magnitude_squared() const;
    Complex conjugate() const;
    Complex exp() const;
    Complex log() const;
    Complex sin() const;
    Complex cos() const;
    Complex pow(const Complex& exponent) const;
    
    // Utility functions
    bool is_nan() const;
    bool is_infinite() const;
    bool is_finite() const;
    std::string to_string(int digits = 10) const;
    
    // Static precision management
    static void set_default_precision(mpfr_prec_t precision);
    static mpfr_prec_t get_default_precision();
    
    // Constants
    static Complex zero(mpfr_prec_t precision = 0);
    static Complex one(mpfr_prec_t precision = 0);
    static Complex i(mpfr_prec_t precision = 0);
};

// Global operators
Complex operator*(double scalar, const Complex& c);