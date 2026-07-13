#include "BigInteger.h"
#include <algorithm>

// Helpers
void BigInteger::remove_leading_zeros() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
    if (digits.size() == 1 && digits[0] == 0) {
        is_negative = false;
    }
}

int BigInteger::compare_absolute(const BigInteger& a, const BigInteger& b) {
    if (a.digits.size() != b.digits.size()) {
        return a.digits.size() < b.digits.size() ? -1 : 1;
    }
    for (int i = a.digits.size() - 1; i >= 0; --i) {
        if (a.digits[i] != b.digits[i]) {
            return a.digits[i] < b.digits[i] ? -1 : 1;
        }
    }
    return 0;
}

BigInteger BigInteger::add_absolute(const BigInteger& a, const BigInteger& b) {
    BigInteger res;
    res.digits.clear();
    int carry = 0;
    size_t n = std::max(a.digits.size(), b.digits.size());
    for (size_t i = 0; i < n || carry; ++i) {
        int sum = carry;
        if (i < a.digits.size()) sum += a.digits[i];
        if (i < b.digits.size()) sum += b.digits[i];
        res.digits.push_back(sum % 10);
        carry = sum / 10;
    }
    return res;
}

BigInteger BigInteger::sub_absolute(const BigInteger& a, const BigInteger& b) {
    BigInteger res;
    res.digits.clear();
    int borrow = 0;
    for (size_t i = 0; i < a.digits.size(); ++i) {
        int diff = a.digits[i] - borrow - (i < b.digits.size() ? b.digits[i] : 0);
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res.digits.push_back(diff);
    }
    res.remove_leading_zeros();
    return res;
}

// Constructors
BigInteger::BigInteger() : is_negative(false) {
    digits.push_back(0);
}

BigInteger::BigInteger(int val) : BigInteger((long long)val) {}

BigInteger::BigInteger(long long val) {
    if (val < 0) {
        is_negative = true;
        val = -val;
    } else {
        is_negative = false;
    }
    if (val == 0) {
        digits.push_back(0);
    } else {
        while (val > 0) {
            digits.push_back(val % 10);
            val /= 10;
        }
    }
}

BigInteger::BigInteger(const std::string& str) {
    if (str.empty()) throw std::invalid_argument("Empty string");
    is_negative = false;
    int start = 0;
    if (str[0] == '-') {
        is_negative = true;
        start = 1;
    } else if (str[0] == '+') {
        start = 1;
    }
    if (start == (int)str.length()) throw std::invalid_argument("Invalid numeric string");
    
    for (int i = str.length() - 1; i >= start; --i) {
        if (!isdigit(str[i])) throw std::invalid_argument("Invalid numeric string");
        digits.push_back(str[i] - '0');
    }
    remove_leading_zeros();
}

// Unary
BigInteger BigInteger::operator-() const {
    BigInteger res = *this;
    if (res != BigInteger(0)) {
        res.is_negative = !is_negative;
    }
    return res;
}

BigInteger BigInteger::abs() const {
    BigInteger res = *this;
    res.is_negative = false;
    return res;
}

// Arithmetic
BigInteger operator+(const BigInteger& a, const BigInteger& b) {
    if (a.is_negative == b.is_negative) {
        BigInteger res = BigInteger::add_absolute(a, b);
        res.is_negative = a.is_negative;
        return res;
    } else {
        if (BigInteger::compare_absolute(a, b) >= 0) {
            BigInteger res = BigInteger::sub_absolute(a, b);
            res.is_negative = a.is_negative;
            return res;
        } else {
            BigInteger res = BigInteger::sub_absolute(b, a);
            res.is_negative = b.is_negative;
            return res;
        }
    }
}

BigInteger operator-(const BigInteger& a, const BigInteger& b) {
    return a + (-b);
}

BigInteger operator*(const BigInteger& a, const BigInteger& b) {
    if (a == BigInteger(0) || b == BigInteger(0)) return BigInteger(0);
    BigInteger res;
    res.digits.assign(a.digits.size() + b.digits.size(), 0);
    for (size_t i = 0; i < a.digits.size(); ++i) {
        long long carry = 0;
        for (size_t j = 0; j < b.digits.size() || carry; ++j) {
            long long cur = res.digits[i + j] + 
                            a.digits[i] * 1LL * (j < b.digits.size() ? b.digits[j] : 0) + carry;
            res.digits[i + j] = cur % 10;
            carry = cur / 10;
        }
    }
    res.is_negative = a.is_negative != b.is_negative;
    res.remove_leading_zeros();
    return res;
}

BigInteger operator/(const BigInteger& a, const BigInteger& b) {
    if (b == BigInteger(0)) throw std::invalid_argument("Division by zero");
    
    BigInteger abs_a = a.abs();
    BigInteger abs_b = b.abs();
    
    if (abs_a < abs_b) return BigInteger(0);
    
    BigInteger quotient;
    quotient.digits.clear();
    BigInteger remainder;
    remainder.digits.clear();
    
    for (int i = a.digits.size() - 1; i >= 0; --i) {
        remainder.digits.insert(remainder.digits.begin(), a.digits[i]);
        remainder.remove_leading_zeros();
        
        int q = 0;
        while (remainder >= abs_b) {
            remainder = remainder - abs_b;
            q++;
        }
        quotient.digits.push_back(q);
    }
    std::reverse(quotient.digits.begin(), quotient.digits.end());
    quotient.is_negative = a.is_negative != b.is_negative;
    quotient.remove_leading_zeros();
    if (quotient.digits.empty()) return BigInteger(0);
    return quotient;
}

BigInteger operator%(const BigInteger& a, const BigInteger& b) {
    if (b == BigInteger(0)) throw std::invalid_argument("Division by zero");
    
    BigInteger abs_a = a.abs();
    BigInteger abs_b = b.abs();
    
    if (abs_a < abs_b) return a;
    
    BigInteger remainder;
    remainder.digits.clear();
    
    for (int i = a.digits.size() - 1; i >= 0; --i) {
        remainder.digits.insert(remainder.digits.begin(), a.digits[i]);
        remainder.remove_leading_zeros();
        
        while (remainder >= abs_b) {
            remainder = remainder - abs_b;
        }
    }
    remainder.is_negative = a.is_negative;
    remainder.remove_leading_zeros();
    return remainder;
}

// Compound assignment
BigInteger& BigInteger::operator+=(const BigInteger& other) { *this = *this + other; return *this; }
BigInteger& BigInteger::operator-=(const BigInteger& other) { *this = *this - other; return *this; }
BigInteger& BigInteger::operator*=(const BigInteger& other) { *this = *this * other; return *this; }
BigInteger& BigInteger::operator/=(const BigInteger& other) { *this = *this / other; return *this; }
BigInteger& BigInteger::operator%=(const BigInteger& other) { *this = *this % other; return *this; }

// Increment / Decrement
BigInteger& BigInteger::operator++() { *this += BigInteger(1); return *this; }
BigInteger BigInteger::operator++(int) { BigInteger temp = *this; ++(*this); return temp; }
BigInteger& BigInteger::operator--() { *this -= BigInteger(1); return *this; }
BigInteger BigInteger::operator--(int) { BigInteger temp = *this; --(*this); return temp; }

// Comparisons
bool operator==(const BigInteger& a, const BigInteger& b) {
    return a.is_negative == b.is_negative && a.digits == b.digits;
}

bool operator!=(const BigInteger& a, const BigInteger& b) {
    return !(a == b);
}

bool operator<(const BigInteger& a, const BigInteger& b) {
    if (a.is_negative != b.is_negative) return a.is_negative;
    int cmp = BigInteger::compare_absolute(a, b);
    return a.is_negative ? cmp > 0 : cmp < 0;
}

bool operator<=(const BigInteger& a, const BigInteger& b) {
    return (a < b) || (a == b);
}

bool operator>(const BigInteger& a, const BigInteger& b) {
    return !(a <= b);
}

bool operator>=(const BigInteger& a, const BigInteger& b) {
    return !(a < b);
}

// Power
BigInteger BigInteger::pow(int exponent) const {
    if (exponent < 0) throw std::invalid_argument("Negative exponent not supported for integers");
    if (exponent == 0) return BigInteger(1);
    
    BigInteger base = *this;
    BigInteger res(1);
    while (exponent > 0) {
        if (exponent % 2 == 1) res *= base;
        base *= base;
        exponent /= 2;
    }
    return res;
}

// String
std::string BigInteger::to_string() const {
    std::string res;
    if (is_negative && !(digits.size() == 1 && digits[0] == 0)) res += "-";
    for (int i = digits.size() - 1; i >= 0; --i) {
        res += std::to_string(digits[i]);
    }
    return res;
}

// I/O
std::ostream& operator<<(std::ostream& os, const BigInteger& num) {
    os << num.to_string();
    return os;
}

std::istream& operator>>(std::istream& is, BigInteger& num) {
    std::string s;
    is >> s;
    num = BigInteger(s);
    return is;
}
