#include "BigFloat.h"
#include <iostream>
#include <cassert>

void test_addition() {
    BigFloat a("123.456");
    BigFloat b("78.9");
    assert((a + b).to_string() == "202.356");
}

void test_multiplication() {
    BigFloat a("1.5");
    BigFloat b("2.0");
    assert((a * b).to_string() == "3.0");
    
    BigFloat c("0.1");
    assert((c * c).to_string() == "0.01");
}

void test_division() {
    BigFloat a("1");
    BigFloat b("3");
    BigFloat res = BigFloat::divide(a, b, 5);
    assert(res.to_string() == "0.33333");
}

int main() {
    test_addition();
    test_multiplication();
    test_division();
    std::cout << "All BigFloat tests passed!" << std::endl;
    return 0;
}
