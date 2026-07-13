#ifndef BIG_FLOAT_H
#define BIG_FLOAT_H

#include "BigInteger.h"

class BigFloat {
private:
    BigInteger value;
    int scale; // value * 10^(-scale)
    
    void normalize();

public:
    BigFloat();
    BigFloat(const std::string& str);
    BigFloat(int val);
    BigFloat(long long val);
    BigFloat(double val);
    BigFloat(const BigInteger& val);
    
    // Copy/Move
    BigFloat(const BigFloat& other) = default;
    BigFloat(BigFloat&& other) noexcept = default;
    BigFloat& operator=(const BigFloat& other) = default;
    BigFloat& operator=(BigFloat&& other) noexcept = default;

    // Precision operations
    void align_scale(BigFloat& other);

    // Arithmetic
    friend BigFloat operator+(BigFloat a, BigFloat b);
    friend BigFloat operator-(BigFloat a, BigFloat b);
    friend BigFloat operator*(const BigFloat& a, const BigFloat& b);
    friend BigFloat operator/(const BigFloat& a, const BigFloat& b);
    static BigFloat divide(const BigFloat& a, const BigFloat& b, int precision);

    BigFloat& operator+=(const BigFloat& other);
    BigFloat& operator-=(const BigFloat& other);
    BigFloat& operator*=(const BigFloat& other);
    BigFloat& operator/=(const BigFloat& other);

    // Comparison
    friend bool operator==(BigFloat a, BigFloat b);
    friend bool operator!=(BigFloat a, BigFloat b);
    friend bool operator<(BigFloat a, BigFloat b);
    friend bool operator<=(BigFloat a, BigFloat b);
    friend bool operator>(BigFloat a, BigFloat b);
    friend bool operator>=(BigFloat a, BigFloat b);

    // I/O
    std::string to_string() const;
    friend std::ostream& operator<<(std::ostream& os, const BigFloat& num);
    friend std::istream& operator>>(std::istream& is, BigFloat& num);
};

#endif // BIG_FLOAT_H
