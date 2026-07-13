cmake_minimum_required(VERSION 3.10)
project(ArbitraryPrecision)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# Main library
add_library(ArbitraryPrecision src/BigInteger.cpp src/BigFloat.cpp src/ScientificCalculator.cpp)

# Tests
enable_testing()

add_executable(test_big_integer tests/test_big_integer.cpp)
target_link_libraries(test_big_integer ArbitraryPrecision)
add_test(NAME test_big_integer COMMAND test_big_integer)

add_executable(test_big_float tests/test_big_float.cpp)
target_link_libraries(test_big_float ArbitraryPrecision)
add_test(NAME test_big_float COMMAND test_big_float)

add_executable(test_scientific tests/test_scientific.cpp)
target_link_libraries(test_scientific ArbitraryPrecision)
add_test(NAME test_scientific COMMAND test_scientific)

# Example Calculator
add_executable(calculator examples/calculator.cpp)
target_link_libraries(calculator ArbitraryPrecision)
