#include "BigInteger.h"
#include <iostream>
#include <cassert>

void test_addition() {
    BigInteger a("12345678901234567890");
    BigInteger b("98765432109876543210");
    BigInteger c = a + b;
    assert(c.to_string() == "111111111011111111100");
    
    assert((BigInteger("-5") + BigInteger("10")) == BigInteger("5"));
    assert((BigInteger("5") + BigInteger("-10")) == BigInteger("-5"));
}

void test_subtraction() {
    BigInteger a("100000000000000000000");
    BigInteger b("1");
    BigInteger c = a - b;
    assert(c.to_string() == "99999999999999999999");
    
    assert((BigInteger("10") - BigInteger("20")) == BigInteger("-10"));
}

void test_multiplication() {
    BigInteger a("123456789");
    BigInteger b("987654321");
    BigInteger c = a * b;
    assert(c.to_string() == "121932631112635269");
}

void test_division() {
    BigInteger a("121932631112635269");
    BigInteger b("987654321");
    assert((a / b) == BigInteger("123456789"));
    assert((a % b) == BigInteger("0"));
}

int main() {
    test_addition();
    test_subtraction();
    test_multiplication();
    test_division();
    std::cout << "All BigInteger tests passed!" << std::endl;
    return 0;
}
