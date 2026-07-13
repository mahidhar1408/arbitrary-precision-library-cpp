#include "BigInteger.h"
#include "BigFloat.h"
#include "ScientificCalculator.h"
#include <iostream>
#include <string>

void showScientificMenu() {
    std::cout << "\nScientific Calculator Menu\n"
              << "1. abs\n"
              << "2. pow\n"
              << "3. sqrt\n"
              << "4. factorial\n"
              << "5. gcd\n"
              << "6. lcm\n"
              << "7. modPow\n"
              << "8. modInverse\n"
              << "9. isPrime\n"
              << "10. fibonacci\n"
              << "11. nCr\n"
              << "12. nPr\n"
              << "13. log\n"
              << "14. log10\n"
              << "15. exp\n"
              << "16. sin\n"
              << "17. cos\n"
              << "18. tan\n"
              << "19. Percentage\n"
              << "20. Memory Operations\n"
              << "21. Expression Evaluator\n"
              << "22. Exit\n"
              << "Select operation: ";
}

int main() {
    ScientificCalculator calc;
    
    while (true) {
        std::cout << "\nArbitrary Precision Calculator\n";
        std::cout << "1. Integer Calculator\n";
        std::cout << "2. Float Calculator\n";
        std::cout << "3. Scientific Calculator\n";
        std::cout << "4. Exit\n";
        std::cout << "Select mode: ";
        
        int mode;
        if (!(std::cin >> mode) || mode == 4) break;
        
        if (mode == 1 || mode == 2) {
            std::string a_str, op, b_str;
            std::cout << "Enter expression (A + B): ";
            std::cin >> a_str >> op >> b_str;
            try {
                if (mode == 1) {
                    BigInteger a(a_str), b(b_str);
                    if (op == "+") std::cout << a + b << "\n";
                    else if (op == "-") std::cout << a - b << "\n";
                    else if (op == "*") std::cout << a * b << "\n";
                    else if (op == "/") std::cout << a / b << "\n";
                    else if (op == "%") std::cout << a % b << "\n";
                    else std::cout << "Unknown operator\n";
                } else {
                    BigFloat a(a_str), b(b_str);
                    if (op == "+") std::cout << a + b << "\n";
                    else if (op == "-") std::cout << a - b << "\n";
                    else if (op == "*") std::cout << a * b << "\n";
                    else if (op == "/") std::cout << BigFloat::divide(a, b, 20) << "\n";
                    else std::cout << "Unknown operator\n";
                }
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        } else if (mode == 3) {
            while (true) {
                showScientificMenu();
                int op;
                if (!(std::cin >> op) || op == 22) break;
                
                try {
                    if (op == 21) {
                        std::string expr;
                        std::cout << "Enter expression: ";
                        std::cin.ignore();
                        std::getline(std::cin, expr);
                        std::cout << "Result: " << calc.evaluate(expr) << "\n";
                    } else if (op == 19) {
                        std::string val_str, perc_str, oper;
                        std::cout << "Enter value: "; std::cin >> val_str;
                        std::cout << "Enter percent: "; std::cin >> perc_str;
                        std::cout << "Enter operator (of, +, -): "; std::cin >> oper;
                        if (oper == "of") std::cout << calc.percentage(BigFloat(val_str), BigFloat(perc_str)) << "\n";
                        else if (oper == "+") std::cout << calc.addPercentage(BigFloat(val_str), BigFloat(perc_str)) << "\n";
                        else if (oper == "-") std::cout << calc.subPercentage(BigFloat(val_str), BigFloat(perc_str)) << "\n";
                        else std::cout << "Unknown operator\n";
                    } else if (op == 20) {
                        std::string memOp;
                        std::cout << "Operation (MC, MR, MS, M+, M-): "; std::cin >> memOp;
                        if (memOp == "MC") calc.memoryClear();
                        else if (memOp == "MR") std::cout << "Memory: " << calc.memoryRecall() << "\n";
                        else {
                            std::string val_str; std::cout << "Value: "; std::cin >> val_str;
                            if (memOp == "MS") calc.memoryStore(BigFloat(val_str));
                            else if (memOp == "M+") calc.memoryAdd(BigFloat(val_str));
                            else if (memOp == "M-") calc.memorySubtract(BigFloat(val_str));
                            else std::cout << "Unknown operation\n";
                        }
                    } else {
                        std::string a_str, b_str, c_str;
                        if (op == 1 || op == 3 || op == 4 || op == 9 || op == 10 || (op >= 13 && op <= 18)) {
                            std::cout << "Enter value: "; std::cin >> a_str;
                        } else if (op == 7) {
                            std::cout << "Enter base, exp, mod: "; std::cin >> a_str >> b_str >> c_str;
                        } else {
                            std::cout << "Enter two values: "; std::cin >> a_str >> b_str;
                        }
                        
                        if (op == 1) std::cout << calc.abs(BigFloat(a_str)) << "\n";
                        else if (op == 2) std::cout << calc.pow(BigFloat(a_str), std::stoi(b_str)) << "\n";
                        else if (op == 3) std::cout << calc.sqrt(BigFloat(a_str), 20) << "\n";
                        else if (op == 4) std::cout << calc.factorial(std::stoi(a_str)) << "\n";
                        else if (op == 5) std::cout << calc.gcd(BigInteger(a_str), BigInteger(b_str)) << "\n";
                        else if (op == 6) std::cout << calc.lcm(BigInteger(a_str), BigInteger(b_str)) << "\n";
                        else if (op == 7) std::cout << calc.modPow(BigInteger(a_str), BigInteger(b_str), BigInteger(c_str)) << "\n";
                        else if (op == 8) std::cout << calc.modInverse(BigInteger(a_str), BigInteger(b_str)) << "\n";
                        else if (op == 9) std::cout << (calc.isPrime(BigInteger(a_str)) ? "True" : "False") << "\n";
                        else if (op == 10) std::cout << calc.fibonacci(std::stoi(a_str)) << "\n";
                        else if (op == 11) std::cout << calc.nCr(std::stoi(a_str), std::stoi(b_str)) << "\n";
                        else if (op == 12) std::cout << calc.nPr(std::stoi(a_str), std::stoi(b_str)) << "\n";
                        else if (op == 13) std::cout << calc.log(BigFloat(a_str), 20) << "\n";
                        else if (op == 14) std::cout << calc.log10(BigFloat(a_str), 20) << "\n";
                        else if (op == 15) std::cout << calc.exp(BigFloat(a_str), 20) << "\n";
                        else if (op == 16) std::cout << calc.sin(BigFloat(a_str), 20) << "\n";
                        else if (op == 17) std::cout << calc.cos(BigFloat(a_str), 20) << "\n";
                        else if (op == 18) std::cout << calc.tan(BigFloat(a_str), 20) << "\n";
                    }
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
            }
        }
    }
    return 0;
}
