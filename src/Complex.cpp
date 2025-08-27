#include "Complex.h"
#include <sstream>
#include <stdexcept>

// Static member initialization
mpfr_prec_t Complex::default_precision_ = 256; // 256 bits precision by default

// Constructors
Complex::Complex(mpfr_prec_t precision) {
    mpfr_prec_t prec = (precision == 0) ? default_precision_ : precision;
    mpfr_init2(real_, prec);
    mpfr_init2(imag_, prec);
    mpfr_set_d(real_, 0.0, MPFR_RNDN);
    mpfr_set_d(imag_, 0.0, MPFR_RNDN);
}

Complex::Complex(double real, double imag, mpfr_prec_t precision) {
    mpfr_prec_t prec = (precision == 0) ? default_precision_ : precision;
    mpfr_init2(real_, prec);
    mpfr_init2(imag_, prec);
    mpfr_set_d(real_, real, MPFR_RNDN);
    mpfr_set_d(imag_, imag, MPFR_RNDN);
}

Complex::Complex(const Complex& other) {
    mpfr_init2(real_, mpfr_get_prec(other.real_));
    mpfr_init2(imag_, mpfr_get_prec(other.imag_));
    mpfr_set(real_, other.real_, MPFR_RNDN);
    mpfr_set(imag_, other.imag_, MPFR_RNDN);
}

Complex::Complex(Complex&& other) noexcept {
    mpfr_init2(real_, mpfr_get_prec(other.real_));
    mpfr_init2(imag_, mpfr_get_prec(other.imag_));
    mpfr_swap(real_, other.real_);
    mpfr_swap(imag_, other.imag_);
}

// Destructor
Complex::~Complex() {
    mpfr_clear(real_);
    mpfr_clear(imag_);
}

// Assignment operators
Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        mpfr_set_prec(real_, mpfr_get_prec(other.real_));
        mpfr_set_prec(imag_, mpfr_get_prec(other.imag_));
        mpfr_set(real_, other.real_, MPFR_RNDN);
        mpfr_set(imag_, other.imag_, MPFR_RNDN);
    }
    return *this;
}

Complex& Complex::operator=(Complex&& other) noexcept {
    if (this != &other) {
        mpfr_clear(real_);
        mpfr_clear(imag_);
        mpfr_init2(real_, mpfr_get_prec(other.real_));
        mpfr_init2(imag_, mpfr_get_prec(other.imag_));
        mpfr_swap(real_, other.real_);
        mpfr_swap(imag_, other.imag_);
    }
    return *this;
}

// Accessors
double Complex::real_as_double() const {
    return mpfr_get_d(real_, MPFR_RNDN);
}

double Complex::imag_as_double() const {
    return mpfr_get_d(imag_, MPFR_RNDN);
}

mpfr_prec_t Complex::precision() const {
    return mpfr_get_prec(real_);
}

// Set values
void Complex::set_real(double val) {
    mpfr_set_d(real_, val, MPFR_RNDN);
}

void Complex::set_imag(double val) {
    mpfr_set_d(imag_, val, MPFR_RNDN);
}

void Complex::set(double real, double imag) {
    mpfr_set_d(real_, real, MPFR_RNDN);
    mpfr_set_d(imag_, imag, MPFR_RNDN);
}

void Complex::set_precision(mpfr_prec_t prec) {
    mpfr_prec_round(real_, prec, MPFR_RNDN);
    mpfr_prec_round(imag_, prec, MPFR_RNDN);
}

// Arithmetic operations
Complex Complex::operator+(const Complex& other) const {
    Complex result(precision());
    mpfr_add(result.real_, real_, other.real_, MPFR_RNDN);
    mpfr_add(result.imag_, imag_, other.imag_, MPFR_RNDN);
    return result;
}

Complex Complex::operator-(const Complex& other) const {
    Complex result(precision());
    mpfr_sub(result.real_, real_, other.real_, MPFR_RNDN);
    mpfr_sub(result.imag_, imag_, other.imag_, MPFR_RNDN);
    return result;
}

Complex Complex::operator*(const Complex& other) const {
    Complex result(precision());
    mpfr_t temp1, temp2;
    mpfr_init2(temp1, precision());
    mpfr_init2(temp2, precision());
    
    // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    mpfr_mul(temp1, real_, other.real_, MPFR_RNDN);  // ac
    mpfr_mul(temp2, imag_, other.imag_, MPFR_RNDN);  // bd
    mpfr_sub(result.real_, temp1, temp2, MPFR_RNDN); // ac - bd
    
    mpfr_mul(temp1, real_, other.imag_, MPFR_RNDN);  // ad
    mpfr_mul(temp2, imag_, other.real_, MPFR_RNDN);  // bc
    mpfr_add(result.imag_, temp1, temp2, MPFR_RNDN); // ad + bc
    
    mpfr_clear(temp1);
    mpfr_clear(temp2);
    return result;
}

Complex Complex::operator/(const Complex& other) const {
    Complex result(precision());
    mpfr_t temp1, temp2, denom;
    mpfr_init2(temp1, precision());
    mpfr_init2(temp2, precision());
    mpfr_init2(denom, precision());
    
    // Denominator: c² + d²
    mpfr_mul(temp1, other.real_, other.real_, MPFR_RNDN);
    mpfr_mul(temp2, other.imag_, other.imag_, MPFR_RNDN);
    mpfr_add(denom, temp1, temp2, MPFR_RNDN);
    
    if (mpfr_zero_p(denom)) {
        mpfr_set_inf(result.real_, 1);
        mpfr_set_inf(result.imag_, 1);
    } else {
        // Real part: (ac + bd) / (c² + d²)
        mpfr_mul(temp1, real_, other.real_, MPFR_RNDN);
        mpfr_mul(temp2, imag_, other.imag_, MPFR_RNDN);
        mpfr_add(temp1, temp1, temp2, MPFR_RNDN);
        mpfr_div(result.real_, temp1, denom, MPFR_RNDN);
        
        // Imaginary part: (bc - ad) / (c² + d²)
        mpfr_mul(temp1, imag_, other.real_, MPFR_RNDN);
        mpfr_mul(temp2, real_, other.imag_, MPFR_RNDN);
        mpfr_sub(temp1, temp1, temp2, MPFR_RNDN);
        mpfr_div(result.imag_, temp1, denom, MPFR_RNDN);
    }
    
    mpfr_clear(temp1);
    mpfr_clear(temp2);
    mpfr_clear(denom);
    return result;
}

// In-place arithmetic operations
Complex& Complex::operator+=(const Complex& other) {
    mpfr_add(real_, real_, other.real_, MPFR_RNDN);
    mpfr_add(imag_, imag_, other.imag_, MPFR_RNDN);
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    mpfr_sub(real_, real_, other.real_, MPFR_RNDN);
    mpfr_sub(imag_, imag_, other.imag_, MPFR_RNDN);
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    *this = *this * other;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    *this = *this / other;
    return *this;
}

// Scalar operations
Complex Complex::operator*(double scalar) const {
    Complex result(precision());
    mpfr_mul_d(result.real_, real_, scalar, MPFR_RNDN);
    mpfr_mul_d(result.imag_, imag_, scalar, MPFR_RNDN);
    return result;
}

Complex Complex::operator/(double scalar) const {
    Complex result(precision());
    mpfr_div_d(result.real_, real_, scalar, MPFR_RNDN);
    mpfr_div_d(result.imag_, imag_, scalar, MPFR_RNDN);
    return result;
}

Complex& Complex::operator*=(double scalar) {
    mpfr_mul_d(real_, real_, scalar, MPFR_RNDN);
    mpfr_mul_d(imag_, imag_, scalar, MPFR_RNDN);
    return *this;
}

Complex& Complex::operator/=(double scalar) {
    mpfr_div_d(real_, real_, scalar, MPFR_RNDN);
    mpfr_div_d(imag_, imag_, scalar, MPFR_RNDN);
    return *this;
}

// Mathematical functions
double Complex::magnitude() const {
    mpfr_t temp1, temp2, result;
    mpfr_init2(temp1, precision());
    mpfr_init2(temp2, precision());
    mpfr_init2(result, precision());
    
    mpfr_mul(temp1, real_, real_, MPFR_RNDN);
    mpfr_mul(temp2, imag_, imag_, MPFR_RNDN);
    mpfr_add(temp1, temp1, temp2, MPFR_RNDN);
    mpfr_sqrt(result, temp1, MPFR_RNDN);
    
    double mag = mpfr_get_d(result, MPFR_RNDN);
    
    mpfr_clear(temp1);
    mpfr_clear(temp2);
    mpfr_clear(result);
    return mag;
}

double Complex::magnitude_squared() const {
    mpfr_t temp1, temp2, result;
    mpfr_init2(temp1, precision());
    mpfr_init2(temp2, precision());
    mpfr_init2(result, precision());
    
    mpfr_mul(temp1, real_, real_, MPFR_RNDN);
    mpfr_mul(temp2, imag_, imag_, MPFR_RNDN);
    mpfr_add(result, temp1, temp2, MPFR_RNDN);
    
    double mag_sq = mpfr_get_d(result, MPFR_RNDN);
    
    mpfr_clear(temp1);
    mpfr_clear(temp2);
    mpfr_clear(result);
    return mag_sq;
}

Complex Complex::conjugate() const {
    Complex result(precision());
    mpfr_set(result.real_, real_, MPFR_RNDN);
    mpfr_neg(result.imag_, imag_, MPFR_RNDN);
    return result;
}

Complex Complex::exp() const {
    Complex result(precision());
    mpfr_t exp_real, cos_imag, sin_imag;
    mpfr_init2(exp_real, precision());
    mpfr_init2(cos_imag, precision());
    mpfr_init2(sin_imag, precision());
    
    mpfr_exp(exp_real, real_, MPFR_RNDN);
    mpfr_cos(cos_imag, imag_, MPFR_RNDN);
    mpfr_sin(sin_imag, imag_, MPFR_RNDN);
    
    mpfr_mul(result.real_, exp_real, cos_imag, MPFR_RNDN);
    mpfr_mul(result.imag_, exp_real, sin_imag, MPFR_RNDN);
    
    mpfr_clear(exp_real);
    mpfr_clear(cos_imag);
    mpfr_clear(sin_imag);
    return result;
}

Complex Complex::sin() const {
    Complex result(precision());
    mpfr_t sinh_imag, cosh_imag;
    mpfr_init2(sinh_imag, precision());
    mpfr_init2(cosh_imag, precision());
    
    mpfr_sinh(sinh_imag, imag_, MPFR_RNDN);
    mpfr_cosh(cosh_imag, imag_, MPFR_RNDN);
    
    mpfr_sin(result.real_, real_, MPFR_RNDN);
    mpfr_mul(result.real_, result.real_, cosh_imag, MPFR_RNDN);
    
    mpfr_cos(result.imag_, real_, MPFR_RNDN);
    mpfr_mul(result.imag_, result.imag_, sinh_imag, MPFR_RNDN);
    
    mpfr_clear(sinh_imag);
    mpfr_clear(cosh_imag);
    return result;
}

Complex Complex::cos() const {
    Complex result(precision());
    mpfr_t sinh_imag, cosh_imag;
    mpfr_init2(sinh_imag, precision());
    mpfr_init2(cosh_imag, precision());
    
    mpfr_sinh(sinh_imag, imag_, MPFR_RNDN);
    mpfr_cosh(cosh_imag, imag_, MPFR_RNDN);
    
    mpfr_cos(result.real_, real_, MPFR_RNDN);
    mpfr_mul(result.real_, result.real_, cosh_imag, MPFR_RNDN);
    
    mpfr_sin(result.imag_, real_, MPFR_RNDN);
    mpfr_mul(result.imag_, result.imag_, sinh_imag, MPFR_RNDN);
    mpfr_neg(result.imag_, result.imag_, MPFR_RNDN);
    
    mpfr_clear(sinh_imag);
    mpfr_clear(cosh_imag);
    return result;
}

// Utility functions
bool Complex::is_nan() const {
    return mpfr_nan_p(real_) || mpfr_nan_p(imag_);
}

bool Complex::is_infinite() const {
    return mpfr_inf_p(real_) || mpfr_inf_p(imag_);
}

bool Complex::is_finite() const {
    return mpfr_number_p(real_) && mpfr_number_p(imag_);
}

std::string Complex::to_string(int digits) const {
    mpfr_exp_t exp_real, exp_imag;
    char* real_str = mpfr_get_str(nullptr, &exp_real, 10, digits, real_, MPFR_RNDN);
    char* imag_str = mpfr_get_str(nullptr, &exp_imag, 10, digits, imag_, MPFR_RNDN);
    
    std::ostringstream oss;
    oss << real_str;
    
    double imag_val = mpfr_get_d(imag_, MPFR_RNDN);
    if (imag_val >= 0) {
        oss << " + " << imag_str << "i";
    } else {
        oss << " - " << (imag_str + 1) << "i"; // Skip the '-' sign
    }
    
    mpfr_free_str(real_str);
    mpfr_free_str(imag_str);
    
    return oss.str();
}

// Static functions
void Complex::set_default_precision(mpfr_prec_t precision) {
    default_precision_ = precision;
}

mpfr_prec_t Complex::get_default_precision() {
    return default_precision_;
}

Complex Complex::zero(mpfr_prec_t precision) {
    return Complex(0.0, 0.0, precision);
}

Complex Complex::one(mpfr_prec_t precision) {
    return Complex(1.0, 0.0, precision);
}

Complex Complex::i(mpfr_prec_t precision) {
    return Complex(0.0, 1.0, precision);
}

// Global operators
Complex operator*(double scalar, const Complex& c) {
    return c * scalar;
}