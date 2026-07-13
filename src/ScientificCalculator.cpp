#include "ScientificCalculator.h"
#include <stdexcept>
#include <algorithm>
#include <cctype>

ScientificCalculator::ScientificCalculator() : memory("0") {}

void ScientificCalculator::memoryClear() { memory = BigFloat("0"); }
BigFloat ScientificCalculator::memoryRecall() const { return memory; }
void ScientificCalculator::memoryStore(const BigFloat& val) { memory = val; }
void ScientificCalculator::memoryAdd(const BigFloat& val) { memory = memory + val; }
void ScientificCalculator::memorySubtract(const BigFloat& val) { memory = memory - val; }

// --- BigInteger Functions ---

BigInteger ScientificCalculator::abs(const BigInteger& a) {
    return a.abs();
}

BigInteger ScientificCalculator::pow(const BigInteger& base, const BigInteger& exp) {
    if (exp < BigInteger(0)) throw std::invalid_argument("Negative exponent for BigInteger pow");
    BigInteger res(1);
    BigInteger b = base;
    BigInteger e = exp;
    while (e > BigInteger(0)) {
        if (e % BigInteger(2) == BigInteger(1)) res *= b;
        b *= b;
        e = e / BigInteger(2);
    }
    return res;
}

BigInteger ScientificCalculator::sqrt(const BigInteger& n) {
    if (n < BigInteger(0)) throw std::invalid_argument("Square root of negative number");
    if (n == BigInteger(0)) return BigInteger(0);
    
    std::string s = n.to_string();
    int len = s.length();
    std::string guess_str = "1" + std::string((len - 1) / 2, '0');
    BigInteger xk(guess_str);
    
    while (true) {
        BigInteger xk1 = (xk + n / xk) / BigInteger(2);
        if (xk1 >= xk) {
            BigInteger diff = xk1 - xk;
            if (diff == BigInteger(0)) return xk;
            if (xk * xk <= n && (xk + BigInteger(1)) * (xk + BigInteger(1)) > n) return xk;
        }
        xk = xk1;
    }
}

BigInteger ScientificCalculator::factorial(int n) {
    if (n < 0) throw std::invalid_argument("Negative factorial");
    BigInteger res(1);
    for (int i = 2; i <= n; ++i) res *= BigInteger(i);
    return res;
}

BigInteger ScientificCalculator::gcd(BigInteger a, BigInteger b) {
    a = a.abs(); b = b.abs();
    while (b != BigInteger(0)) {
        BigInteger temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

BigInteger ScientificCalculator::lcm(const BigInteger& a, const BigInteger& b) {
    if (a == BigInteger(0) || b == BigInteger(0)) return BigInteger(0);
    return (a.abs() / gcd(a, b)) * b.abs();
}

BigInteger ScientificCalculator::modPow(BigInteger base, BigInteger exp, const BigInteger& mod) {
    if (mod == BigInteger(0)) throw std::invalid_argument("Modulo by zero");
    BigInteger res(1);
    base = base % mod;
    if (base < BigInteger(0)) base += mod.abs();
    
    while (exp > BigInteger(0)) {
        if (exp % BigInteger(2) == BigInteger(1)) res = (res * base) % mod;
        base = (base * base) % mod;
        exp = exp / BigInteger(2);
    }
    return res;
}

BigInteger ScientificCalculator::modInverse(BigInteger a, BigInteger m) {
    BigInteger m0 = m;
    BigInteger y = 0, x = 1;
    if (m == BigInteger(1)) return BigInteger(0);
    BigInteger t, q;
    while (a > BigInteger(1)) {
        if (m == BigInteger(0)) throw std::invalid_argument("No modular inverse exists");
        q = a / m;
        t = m; m = a % m; a = t;
        t = y; y = x - q * y; x = t;
    }
    if (x < BigInteger(0)) x += m0;
    return x;
}

bool ScientificCalculator::isPrime(const BigInteger& n, int k) {
    if (n <= BigInteger(1)) return false;
    if (n <= BigInteger(3)) return true;
    if (n % BigInteger(2) == BigInteger(0)) return false;
    BigInteger d = n - BigInteger(1);
    while (d % BigInteger(2) == BigInteger(0)) d = d / BigInteger(2);
    std::vector<int> primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41};
    for (int i = 0; i < k && i < primes.size(); ++i) {
        BigInteger a(primes[i]);
        if (a >= n - BigInteger(1)) break;
        BigInteger x = modPow(a, d, n);
        if (x == BigInteger(1) || x == n - BigInteger(1)) continue;
        bool composite = true;
        BigInteger temp_d = d;
        while (temp_d != n - BigInteger(1)) {
            x = (x * x) % n;
            temp_d *= BigInteger(2);
            if (x == BigInteger(1)) return false;
            if (x == n - BigInteger(1)) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

BigInteger ScientificCalculator::fibonacci(int n) {
    if (n < 0) throw std::invalid_argument("Negative fibonacci index");
    if (n == 0) return BigInteger(0);
    if (n == 1) return BigInteger(1);
    BigInteger a(0), b(1), c;
    for (int i = 2; i <= n; ++i) {
        c = a + b; a = b; b = c;
    }
    return b;
}

BigInteger ScientificCalculator::nCr(int n, int r) {
    if (n < 0 || r < 0 || r > n) return BigInteger(0);
    if (r > n / 2) r = n - r;
    BigInteger res(1);
    for (int i = 1; i <= r; ++i) {
        res *= BigInteger(n - i + 1);
        res = res / BigInteger(i);
    }
    return res;
}

BigInteger ScientificCalculator::nPr(int n, int r) {
    if (n < 0 || r < 0 || r > n) return BigInteger(0);
    BigInteger res(1);
    for (int i = 0; i < r; ++i) {
        res *= BigInteger(n - i);
    }
    return res;
}

// --- BigFloat Functions ---

BigFloat ScientificCalculator::abs(const BigFloat& a) {
    if (a < BigFloat(0)) return BigFloat(0) - a;
    return a;
}

BigFloat ScientificCalculator::pow(const BigFloat& base, int exp) {
    if (exp < 0) return BigFloat(1) / pow(base, -exp);
    BigFloat res(1);
    BigFloat b = base;
    while (exp > 0) {
        if (exp % 2 == 1) res = res * b;
        b = b * b;
        exp /= 2;
    }
    return res;
}

BigFloat ScientificCalculator::sqrt(const BigFloat& n, int precision) {
    if (n < BigFloat(0)) throw std::invalid_argument("Square root of negative number");
    if (n == BigFloat(0)) return BigFloat(0);
    
    BigFloat half("0.5");
    std::string s = n.to_string();
    size_t dot = s.find('.');
    BigInteger int_part(dot == std::string::npos ? s : s.substr(0, dot));
    if (int_part == BigInteger(0)) int_part = BigInteger(1);
    
    BigFloat xk(ScientificCalculator::sqrt(int_part));
    if (xk == BigFloat(0)) xk = BigFloat(1);
    
    BigFloat epsilon = BigFloat("1") / BigFloat(BigInteger("1" + std::string(precision, '0')));
    
    for (int i = 0; i < 100; ++i) {
        BigFloat nx = half * (xk + BigFloat::divide(n, xk, precision + 2));
        BigFloat diff = nx - xk;
        if (diff < BigFloat(0)) diff = BigFloat(0) - diff;
        if (diff < epsilon) return nx;
        xk = nx;
    }
    return xk;
}

BigFloat ScientificCalculator::exp(const BigFloat& x, int precision) {
    BigFloat sum("1.0");
    BigFloat term("1.0");
    BigFloat epsilon = BigFloat("1") / BigFloat(BigInteger("1" + std::string(precision, '0')));
    
    for (int i = 1; i < 200; ++i) {
        term = BigFloat::divide(term * x, BigFloat(i), precision + 2);
        sum = sum + term;
        if (abs(term) < epsilon) break;
    }
    return sum;
}

BigFloat ScientificCalculator::log(const BigFloat& x, int precision) {
    if (x <= BigFloat(0)) throw std::invalid_argument("Logarithm of non-positive number");
    std::string s = x.to_string();
    size_t dot = s.find('.');
    int k = 0;
    if (dot != std::string::npos) k = dot - 1;
    else k = s.length() - 1;
    
    BigFloat y(k * 2.302585);
    if (y == BigFloat(0)) {
        if (x < BigFloat(1)) y = BigFloat("-1");
        else y = BigFloat("0.5");
    }
    
    BigFloat epsilon = BigFloat("1") / BigFloat(BigInteger("1" + std::string(precision, '0')));
    
    for (int i = 0; i < 100; ++i) {
        BigFloat ey = ScientificCalculator::exp(y, precision + 2);
        BigFloat diff = BigFloat::divide(x - ey, ey, precision + 2);
        y = y + diff;
        if (abs(diff) < epsilon) break;
    }
    return y;
}

BigFloat ScientificCalculator::log10(const BigFloat& x, int precision) {
    BigFloat ln10 = log(BigFloat(10), precision + 2);
    return BigFloat::divide(log(x, precision + 2), ln10, precision);
}

BigFloat ScientificCalculator::sin(const BigFloat& x, int precision) {
    BigFloat pi("3.14159265358979323846264338327950288419716939937510");
    BigFloat two_pi = pi * BigFloat(2);
    BigFloat q = BigFloat::divide(x, two_pi, 0);
    std::string q_str = q.to_string();
    size_t dot = q_str.find('.');
    if (dot != std::string::npos) q_str = q_str.substr(0, dot);
    if (q_str == "" || q_str == "-") q_str = "0";
    BigFloat q_int(q_str);
    BigFloat x_mod = x - q_int * two_pi;
    
    BigFloat sum = x_mod;
    BigFloat term = x_mod;
    BigFloat x2 = x_mod * x_mod;
    BigFloat epsilon = BigFloat("1") / BigFloat(BigInteger("1" + std::string(precision, '0')));
    int sign = -1;
    
    for (int i = 1; i < 100; ++i) {
        term = term * x2;
        term = BigFloat::divide(term, BigFloat((2 * i) * (2 * i + 1)), precision + 2);
        if (sign == -1) sum = sum - term;
        else sum = sum + term;
        sign = -sign;
        if (term < epsilon) break;
    }
    return sum;
}

BigFloat ScientificCalculator::cos(const BigFloat& x, int precision) {
    BigFloat pi("3.14159265358979323846264338327950288419716939937510");
    BigFloat two_pi = pi * BigFloat(2);
    BigFloat q = BigFloat::divide(x, two_pi, 0);
    std::string q_str = q.to_string();
    size_t dot = q_str.find('.');
    if (dot != std::string::npos) q_str = q_str.substr(0, dot);
    if (q_str == "" || q_str == "-") q_str = "0";
    BigFloat q_int(q_str);
    BigFloat x_mod = x - q_int * two_pi;
    
    BigFloat sum("1.0");
    BigFloat term("1.0");
    BigFloat x2 = x_mod * x_mod;
    BigFloat epsilon = BigFloat("1") / BigFloat(BigInteger("1" + std::string(precision, '0')));
    int sign = -1;
    
    for (int i = 1; i < 100; ++i) {
        term = term * x2;
        term = BigFloat::divide(term, BigFloat((2 * i - 1) * (2 * i)), precision + 2);
        if (sign == -1) sum = sum - term;
        else sum = sum + term;
        sign = -sign;
        if (term < epsilon) break;
    }
    return sum;
}

BigFloat ScientificCalculator::tan(const BigFloat& x, int precision) {
    BigFloat c = cos(x, precision + 2);
    if (c == BigFloat(0)) throw std::invalid_argument("Tangent undefined (cosine is zero)");
    return BigFloat::divide(sin(x, precision + 2), c, precision);
}

BigFloat ScientificCalculator::percentage(const BigFloat& value, const BigFloat& percent) {
    return BigFloat::divide(value * percent, BigFloat(100), 20);
}

BigFloat ScientificCalculator::addPercentage(const BigFloat& value, const BigFloat& percent) {
    return value + percentage(value, percent);
}

BigFloat ScientificCalculator::subPercentage(const BigFloat& value, const BigFloat& percent) {
    return value - percentage(value, percent);
}

// --- Expression Evaluator ---

int ScientificCalculator::getPrecedence(const std::string& op) {
    if (op == "~") return 4;
    if (op == "^") return 3;
    if (op == "*" || op == "/" || op == "%") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

bool ScientificCalculator::isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

bool ScientificCalculator::isFunction(const std::string& name) {
    return getArgCount(name) > 0;
}

int ScientificCalculator::getArgCount(const std::string& func) {
    if (func == "abs" || func == "sqrt" || func == "factorial" || func == "isPrime" || 
        func == "fibonacci" || func == "log" || func == "log10" || func == "exp" || 
        func == "sin" || func == "cos" || func == "tan") return 1;
    if (func == "pow" || func == "gcd" || func == "lcm" || func == "modInverse" || 
        func == "nCr" || func == "nPr") return 2;
    if (func == "modPow") return 3;
    return 0;
}

std::string ScientificCalculator::applyOperator(const std::string& op, const std::string& a, const std::string& b) {
    if (op == "~") {
        return (BigFloat(0) - BigFloat(a)).to_string();
    }
    BigFloat val_a(a);
    BigFloat val_b(b);
    if (op == "+") return (val_a + val_b).to_string();
    if (op == "-") return (val_a - val_b).to_string();
    if (op == "*") return (val_a * val_b).to_string();
    if (op == "/") return BigFloat::divide(val_a, val_b, 20).to_string();
    if (op == "%") {
        std::string sa = a.substr(0, a.find('.'));
        std::string sb = b.substr(0, b.find('.'));
        if (sa.empty()) sa = "0"; if (sb.empty()) sb = "0";
        return (BigInteger(sa) % BigInteger(sb)).to_string();
    }
    if (op == "^") {
        std::string sb = b.substr(0, b.find('.'));
        if (sb.empty()) sb = "0";
        if (sb[0] == '-') {
             // Handle negative exponent with float pow
             return ScientificCalculator::pow(val_a, std::stoi(sb)).to_string();
        }
        return ScientificCalculator::pow(val_a, std::stoi(sb)).to_string();
    }
    return "0";
}

std::string ScientificCalculator::applyFunction(const std::string& func, const std::vector<std::string>& args) {
    auto toBigInt = [](const std::string& s) {
        size_t dot = s.find('.');
        return BigInteger(dot == std::string::npos ? s : s.substr(0, dot));
    };

    if (func == "abs") return abs(BigFloat(args[0])).to_string();
    if (func == "sqrt") {
        if (args[0].find('.') != std::string::npos) return sqrt(BigFloat(args[0])).to_string();
        else return sqrt(toBigInt(args[0])).to_string();
    }
    if (func == "factorial") return factorial(std::stoi(toBigInt(args[0]).to_string())).to_string();
    if (func == "isPrime") return isPrime(toBigInt(args[0])) ? "1" : "0";
    if (func == "fibonacci") return fibonacci(std::stoi(toBigInt(args[0]).to_string())).to_string();
    if (func == "log") return log(BigFloat(args[0])).to_string();
    if (func == "log10") return log10(BigFloat(args[0])).to_string();
    if (func == "exp") return exp(BigFloat(args[0])).to_string();
    if (func == "sin") return sin(BigFloat(args[0])).to_string();
    if (func == "cos") return cos(BigFloat(args[0])).to_string();
    if (func == "tan") return tan(BigFloat(args[0])).to_string();

    if (func == "pow") {
        if (args[0].find('.') != std::string::npos || args[1].find('.') != std::string::npos || toBigInt(args[1]) < BigInteger(0)) {
            return pow(BigFloat(args[0]), std::stoi(toBigInt(args[1]).to_string())).to_string();
        } else {
            return pow(toBigInt(args[0]), toBigInt(args[1])).to_string();
        }
    }
    if (func == "gcd") return gcd(toBigInt(args[0]), toBigInt(args[1])).to_string();
    if (func == "lcm") return lcm(toBigInt(args[0]), toBigInt(args[1])).to_string();
    if (func == "modInverse") return modInverse(toBigInt(args[0]), toBigInt(args[1])).to_string();
    if (func == "nCr") return nCr(std::stoi(toBigInt(args[0]).to_string()), std::stoi(toBigInt(args[1]).to_string())).to_string();
    if (func == "nPr") return nPr(std::stoi(toBigInt(args[0]).to_string()), std::stoi(toBigInt(args[1]).to_string())).to_string();
    if (func == "modPow") return modPow(toBigInt(args[0]), toBigInt(args[1]), toBigInt(args[2])).to_string();

    throw std::invalid_argument("Unknown function");
}

std::string ScientificCalculator::evaluate(const std::string& expr) {
    std::vector<std::string> tokens;
    for (size_t i = 0; i < expr.length(); ++i) {
        if (std::isspace(expr[i])) continue;
        if (std::isalpha(expr[i])) {
            std::string func;
            while (i < expr.length() && std::isalnum(expr[i])) func += expr[i++];
            --i;
            tokens.push_back(func);
        } else if (std::isdigit(expr[i]) || expr[i] == '.') {
            std::string num;
            while (i < expr.length() && (std::isdigit(expr[i]) || expr[i] == '.')) num += expr[i++];
            --i;
            tokens.push_back(num);
        } else if (expr[i] == '-' && (tokens.empty() || tokens.back() == "(" || tokens.back() == "," || isOperator(tokens.back()[0]))) {
            tokens.push_back("~");
        } else {
            tokens.push_back(std::string(1, expr[i]));
        }
    }

    std::vector<std::string> output;
    std::vector<std::string> ops;

    for (const auto& token : tokens) {
        if (std::isdigit(token.back())) {
            output.push_back(token);
        } else if (isFunction(token)) {
            ops.push_back(token);
        } else if (token == ",") {
            while (!ops.empty() && ops.back() != "(") {
                output.push_back(ops.back());
                ops.pop_back();
            }
        } else if (token == "(") {
            ops.push_back(token);
        } else if (token == ")") {
            while (!ops.empty() && ops.back() != "(") {
                output.push_back(ops.back());
                ops.pop_back();
            }
            if (!ops.empty() && ops.back() == "(") ops.pop_back();
            if (!ops.empty() && isFunction(ops.back())) {
                output.push_back(ops.back());
                ops.pop_back();
            }
        } else if (isOperator(token[0]) || token == "~") {
            while (!ops.empty() && ops.back() != "(" && (getPrecedence(ops.back()) >= getPrecedence(token))) {
                if ((token == "~" || token == "^") && getPrecedence(ops.back()) <= getPrecedence(token)) break;
                output.push_back(ops.back());
                ops.pop_back();
            }
            ops.push_back(token);
        }
    }
    while (!ops.empty()) {
        output.push_back(ops.back());
        ops.pop_back();
    }

    std::vector<std::string> stack;
    for (const auto& token : output) {
        if (std::isdigit(token.back())) {
            stack.push_back(token);
        } else if (token == "~") {
            if (stack.empty()) throw std::invalid_argument("Malformed expression");
            std::string a = stack.back(); stack.pop_back();
            stack.push_back(applyOperator("~", a, ""));
        } else if (isOperator(token[0])) {
            if (stack.size() < 2) throw std::invalid_argument("Malformed expression");
            std::string b = stack.back(); stack.pop_back();
            std::string a = stack.back(); stack.pop_back();
            stack.push_back(applyOperator(token, a, b));
        } else if (isFunction(token)) {
            int count = getArgCount(token);
            if (stack.size() < count) throw std::invalid_argument("Malformed expression");
            std::vector<std::string> args;
            for (int i = 0; i < count; ++i) {
                args.insert(args.begin(), stack.back());
                stack.pop_back();
            }
            stack.push_back(applyFunction(token, args));
        }
    }
    if (stack.size() != 1) throw std::invalid_argument("Malformed expression");
    return stack.back();
}
