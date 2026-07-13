#ifndef BIG_INTEGER_H
#define BIG_INTEGER_H

#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>

class BigInteger {
private:
    std::vector<int> digits; // Stores digits in reverse order (little-endian)
    bool is_negative;

    void remove_leading_zeros();
    static int compare_absolute(const BigInteger& a, const BigInteger& b);
    static BigInteger add_absolute(const BigInteger& a, const BigInteger& b);
    static BigInteger sub_absolute(const BigInteger& a, const BigInteger& b); // Assumes a >= b

public:
    // Constructors
    BigInteger();
    BigInteger(const std::string& str);
    BigInteger(int val);
    BigInteger(long long val);

    // Copy and Move semantics
    BigInteger(const BigInteger& other) = default;
    BigInteger(BigInteger&& other) noexcept = default;
    BigInteger& operator=(const BigInteger& other) = default;
    BigInteger& operator=(BigInteger&& other) noexcept = default;

    // Unary operators
    BigInteger operator-() const;
    BigInteger abs() const;

    // Arithmetic operators
    friend BigInteger operator+(const BigInteger& a, const BigInteger& b);
    friend BigInteger operator-(const BigInteger& a, const BigInteger& b);
    friend BigInteger operator*(const BigInteger& a, const BigInteger& b);
    friend BigInteger operator/(const BigInteger& a, const BigInteger& b);
    friend BigInteger operator%(const BigInteger& a, const BigInteger& b);

    // Compound assignment operators
    BigInteger& operator+=(const BigInteger& other);
    BigInteger& operator-=(const BigInteger& other);
    BigInteger& operator*=(const BigInteger& other);
    BigInteger& operator/=(const BigInteger& other);
    BigInteger& operator%=(const BigInteger& other);

    // Increment and decrement
    BigInteger& operator++();    // Prefix
    BigInteger operator++(int);  // Postfix
    BigInteger& operator--();    // Prefix
    BigInteger operator--(int);  // Postfix

    // Comparison operators
    friend bool operator==(const BigInteger& a, const BigInteger& b);
    friend bool operator!=(const BigInteger& a, const BigInteger& b);
    friend bool operator<(const BigInteger& a, const BigInteger& b);
    friend bool operator<=(const BigInteger& a, const BigInteger& b);
    friend bool operator>(const BigInteger& a, const BigInteger& b);
    friend bool operator>=(const BigInteger& a, const BigInteger& b);

    // Utility methods
    BigInteger pow(int exponent) const;
    std::string to_string() const;

    // I/O streams
    friend std::ostream& operator<<(std::ostream& os, const BigInteger& num);
    friend std::istream& operator>>(std::istream& is, BigInteger& num);
};

#endif // BIG_INTEGER_H
