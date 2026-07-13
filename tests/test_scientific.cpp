#include "ScientificCalculator.h"
#include <iostream>
#include <cassert>

void test_big_integer_functions() {
    ScientificCalculator calc;
    
    // sqrt
    assert(calc.sqrt(BigInteger("16")) == BigInteger("4"));
    assert(calc.sqrt(BigInteger("1000000")) == BigInteger("1000"));
    
    // factorial
    assert(calc.factorial(5) == BigInteger("120"));
    
    // gcd & lcm
    assert(calc.gcd(BigInteger("48"), BigInteger("18")) == BigInteger("6"));
    assert(calc.lcm(BigInteger("48"), BigInteger("18")) == BigInteger("144"));
    
    // modPow & modInverse
    assert(calc.modPow(BigInteger("2"), BigInteger("10"), BigInteger("1000")) == BigInteger("24"));
    assert(calc.modInverse(BigInteger("3"), BigInteger("11")) == BigInteger("4")); // 3*4 = 12 = 1 mod 11
    
    // isPrime
    assert(calc.isPrime(BigInteger("17")) == true);
    assert(calc.isPrime(BigInteger("100")) == false);
    
    // fibonacci
    assert(calc.fibonacci(10) == BigInteger("55"));
    
    // nCr & nPr
    assert(calc.nCr(5, 2) == BigInteger("10"));
    assert(calc.nPr(5, 2) == BigInteger("20"));
}

void test_big_float_functions() {
    ScientificCalculator calc;
    
    // sqrt
    BigFloat s = calc.sqrt(BigFloat("2.0"), 5);
    assert(s.to_string().substr(0, 5) == "1.414");
    
    // exp
    BigFloat e = calc.exp(BigFloat("1.0"), 5);
    assert(e.to_string().substr(0, 5) == "2.718");
    
    // memory
    calc.memoryStore(BigFloat("100.5"));
    calc.memoryAdd(BigFloat("9.5"));
    assert(calc.memoryRecall() == BigFloat("110.0"));
    calc.memoryClear();
    assert(calc.memoryRecall() == BigFloat("0"));
}

void test_expression_evaluator() {
    ScientificCalculator calc;
    
    assert(calc.evaluate("2 + 3 * 4") == "14");
    assert(calc.evaluate("sqrt(16) + pow(2,3)") == "12");
    assert(calc.evaluate("factorial(5)") == "120");
    assert(calc.evaluate("gcd(48, 18)") == "6");
    assert(calc.evaluate("abs(-50)") == "50");
    // Unary minus test
    assert(calc.evaluate("-5 + 10") == "5");
}

int main() {
    test_big_integer_functions();
    test_big_float_functions();
    test_expression_evaluator();
    std::cout << "All ScientificCalculator tests passed!" << std::endl;
    return 0;
}
