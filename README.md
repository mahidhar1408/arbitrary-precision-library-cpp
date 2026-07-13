# Arbitrary Precision Arithmetic Library

A professional, standalone C++17 library for arbitrary-precision arithmetic. Built entirely from scratch with no external dependencies (like GMP or Boost).

## Features
- **BigInteger**: Handles arbitrarily large integers.
- **BigFloat**: Handles arbitrary-precision floating-point numbers.
- **Scientific Calculator**: Includes advanced mathematical and scientific functions.
- **Basic Operations**: `+`, `-`, `*`, `/`, `%`, absolute value, and comparisons.
- **Advanced Math**: `pow()`, `sqrt()`, `exp()`, `log()`, `log10()`, `sin()`, `cos()`, `tan()`.
- **Number Theory**: `gcd()`, `lcm()`, `factorial()`, `modPow()`, `modInverse()`, `isPrime()`, `fibonacci()`.
- **Combinatorics**: `nCr()`, `nPr()`.
- **Memory Operations**: Store and recall (`MC`, `MR`, `MS`, `M+`, `M-`).
- **Percentages**: Support for percentage calculations (e.g. `200 + 10%`).
- **Expression Evaluator**: Parses and evaluates complex expressions (e.g., `sqrt(100)+pow(2,50)`).
- **Precision**: Custom precision control for floating-point operations.

## Architecture & Algorithms
- **Data Structure**: `std::vector<int>` using little-endian digit representation for efficient grade-school arithmetic.
- **Addition/Subtraction**: Grade school algorithms (O(N)).
- **Multiplication/Division**: Long multiplication/division algorithms (O(N^2)).
- **Square Root**: Newton's method for both integers and floating points.
- **Exponentiation**: Fast binary exponentiation (O(log exp)).
- **Trigonometry/Logarithm/Exponential**: Taylor Series approximation with dynamic scaling.
- **Primality**: Miller-Rabin deterministic / randomized primality test.
- **GCD/LCM**: Euclidean Algorithm.
- **Modular Inverse**: Extended Euclidean Algorithm.
- **Expression Parsing**: Custom tokenizer and Shunting Yard algorithm implementation for evaluating nested functions and mathematical operators.

## Project Structure
```
ArbitraryPrecision/
├── include/
│     ├── BigInteger.h
│     ├── BigFloat.h
│     └── ScientificCalculator.h
├── src/
│     ├── BigInteger.cpp
│     ├── BigFloat.cpp
│     └── ScientificCalculator.cpp
├── tests/
│     ├── test_big_integer.cpp
│     ├── test_big_float.cpp
│     └── test_scientific.cpp
├── examples/
│     └── calculator.cpp
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## Build Instructions
```bash
mkdir build
cd build
cmake ..
make
```

## Running Tests
After building, run:
```bash
ctest
# or
./test_big_integer
./test_big_float
./test_scientific
```

## Running the Example
```bash
./calculator
```
