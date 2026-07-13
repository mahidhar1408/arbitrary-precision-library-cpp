#ifndef SCIENTIFIC_CALCULATOR_H
#define SCIENTIFIC_CALCULATOR_H

#include "BigInteger.h"
#include "BigFloat.h"
#include <string>
#include <vector>
#include <stdexcept>

class ScientificCalculator {
private:
    BigFloat memory;

    static int getPrecedence(const std::string& op);
    static bool isOperator(char c);
    static bool isFunction(const std::string& name);
    static int getArgCount(const std::string& func);
    static std::string applyOperator(const std::string& op, const std::string& a, const std::string& b);
    static std::string applyFunction(const std::string& func, const std::vector<std::string>& args);

public:
    ScientificCalculator();

    // Memory Operations
    void memoryClear();
    BigFloat memoryRecall() const;
    void memoryStore(const BigFloat& val);
    void memoryAdd(const BigFloat& val);
    void memorySubtract(const BigFloat& val);

    // Expression Evaluator
    std::string evaluate(const std::string& expression);

    // BigInteger functions
    static BigInteger abs(const BigInteger& a);
    static BigInteger pow(const BigInteger& base, const BigInteger& exp);
    static BigInteger sqrt(const BigInteger& a);
    static BigInteger factorial(int n);
    static BigInteger gcd(BigInteger a, BigInteger b);
    static BigInteger lcm(const BigInteger& a, const BigInteger& b);
    static BigInteger modPow(BigInteger base, BigInteger exp, const BigInteger& mod);
    static BigInteger modInverse(BigInteger a, BigInteger m);
    static bool isPrime(const BigInteger& n, int k = 5);
    static BigInteger fibonacci(int n);
    static BigInteger nCr(int n, int r);
    static BigInteger nPr(int n, int r);

    // BigFloat functions
    static BigFloat abs(const BigFloat& a);
    static BigFloat pow(const BigFloat& base, int exp);
    static BigFloat sqrt(const BigFloat& a, int precision = 20);
    static BigFloat exp(const BigFloat& x, int precision = 20);
    static BigFloat log(const BigFloat& x, int precision = 20);
    static BigFloat log10(const BigFloat& x, int precision = 20);
    static BigFloat sin(const BigFloat& x, int precision = 20);
    static BigFloat cos(const BigFloat& x, int precision = 20);
    static BigFloat tan(const BigFloat& x, int precision = 20);
    
    // Percentages
    static BigFloat percentage(const BigFloat& value, const BigFloat& percent);
    static BigFloat addPercentage(const BigFloat& value, const BigFloat& percent);
    static BigFloat subPercentage(const BigFloat& value, const BigFloat& percent);
};

#endif // SCIENTIFIC_CALCULATOR_H
