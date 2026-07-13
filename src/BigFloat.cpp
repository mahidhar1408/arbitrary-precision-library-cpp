#include "BigFloat.h"

void BigFloat::normalize() {
    if (value == BigInteger(0)) {
        scale = 0;
        return;
    }
    std::string s = value.to_string();
    while (scale > 0 && s.back() == '0') {
        s.pop_back();
        scale--;
    }
    if (s.empty() || s == "-") s += "0";
    value = BigInteger(s);
}

void BigFloat::align_scale(BigFloat& other) {
    if (scale < other.scale) {
        value *= BigInteger(10).pow(other.scale - scale);
        scale = other.scale;
    } else if (other.scale < scale) {
        other.value *= BigInteger(10).pow(scale - other.scale);
        other.scale = scale;
    }
}

BigFloat::BigFloat() : value(0), scale(0) {}

BigFloat::BigFloat(int val) : value((long long)val), scale(0) {}

BigFloat::BigFloat(long long val) : value(val), scale(0) {}

BigFloat::BigFloat(const BigInteger& val) : value(val), scale(0) {}

BigFloat::BigFloat(double val) {
    std::string s = std::to_string(val);
    *this = BigFloat(s);
}

BigFloat::BigFloat(const std::string& str) {
    if (str.empty()) throw std::invalid_argument("Empty string");
    size_t dot_pos = str.find('.');
    if (dot_pos == std::string::npos) {
        value = BigInteger(str);
        scale = 0;
    } else {
        std::string int_part = str.substr(0, dot_pos);
        std::string frac_part = str.substr(dot_pos + 1);
        if (int_part == "" || int_part == "-") int_part += "0";
        value = BigInteger(int_part + frac_part);
        scale = frac_part.length();
    }
    normalize();
}

BigFloat operator+(BigFloat a, BigFloat b) {
    a.align_scale(b);
    BigFloat res;
    res.value = a.value + b.value;
    res.scale = a.scale;
    res.normalize();
    return res;
}

BigFloat operator-(BigFloat a, BigFloat b) {
    a.align_scale(b);
    BigFloat res;
    res.value = a.value - b.value;
    res.scale = a.scale;
    res.normalize();
    return res;
}

BigFloat operator*(const BigFloat& a, const BigFloat& b) {
    BigFloat res;
    res.value = a.value * b.value;
    res.scale = a.scale + b.scale;
    res.normalize();
    return res;
}

BigFloat operator/(const BigFloat& a, const BigFloat& b) {
    return BigFloat::divide(a, b, 20); // Default 20 decimal places
}

BigFloat BigFloat::divide(const BigFloat& a, const BigFloat& b, int precision) {
    if (b.value == BigInteger(0)) throw std::invalid_argument("Division by zero");
    BigFloat res;
    int target_scale = precision;
    int shift = b.scale + target_scale - a.scale;
    
    BigInteger numerator = a.value;
    BigInteger denominator = b.value;
    
    if (shift > 0) {
        numerator *= BigInteger(10).pow(shift);
    } else if (shift < 0) {
        denominator *= BigInteger(10).pow(-shift);
    }
    
    res.value = numerator / denominator;
    res.scale = target_scale;
    res.normalize();
    return res;
}

BigFloat& BigFloat::operator+=(const BigFloat& other) { *this = *this + other; return *this; }
BigFloat& BigFloat::operator-=(const BigFloat& other) { *this = *this - other; return *this; }
BigFloat& BigFloat::operator*=(const BigFloat& other) { *this = *this * other; return *this; }
BigFloat& BigFloat::operator/=(const BigFloat& other) { *this = *this / other; return *this; }

bool operator==(BigFloat a, BigFloat b) {
    a.align_scale(b);
    return a.value == b.value;
}
bool operator!=(BigFloat a, BigFloat b) { return !(a == b); }
bool operator<(BigFloat a, BigFloat b) {
    a.align_scale(b);
    return a.value < b.value;
}
bool operator<=(BigFloat a, BigFloat b) { return a < b || a == b; }
bool operator>(BigFloat a, BigFloat b) { return !(a <= b); }
bool operator>=(BigFloat a, BigFloat b) { return !(a < b); }

std::string BigFloat::to_string() const {
    if (scale == 0) return value.to_string();
    std::string s = value.to_string();
    bool neg = false;
    if (s[0] == '-') {
        neg = true;
        s = s.substr(1);
    }
    
    if ((int)s.length() <= scale) {
        s = std::string(scale - s.length() + 1, '0') + s;
    }
    
    s.insert(s.length() - scale, ".");
    
    if (neg) s = "-" + s;
    return s;
}

std::ostream& operator<<(std::ostream& os, const BigFloat& num) {
    os << num.to_string();
    return os;
}

std::istream& operator>>(std::istream& is, BigFloat& num) {
    std::string s;
    is >> s;
    num = BigFloat(s);
    return is;
}
