#include <iostream>
#include <string>

struct AppError {
    enum Kind { Parse, ZeroDivisor } kind;
    std::string value;
};

std::string display(const AppError& e) {
    if (e.kind == AppError::ZeroDivisor) return "bagi dengan nol";
    return "tidak bisa parse '" + e.value + "'";
}

std::string debug_error(const AppError& e) {
    if (e.kind == AppError::ZeroDivisor) return "Err(ZeroDivisor)";
    return "Err(Parse { value: \"" + e.value + "\" })";
}

struct Result {
    bool ok;
    int value;
    AppError error;
};

Result parse_number(const std::string& s) {
    try {
        size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) throw std::invalid_argument("trailing");
        return {true, v, {AppError::Parse, s}};
    } catch (...) {
        return {false, 0, {AppError::Parse, s}};
    }
}

Result divide(int a, int b) {
    if (b == 0) return {false, 0, {AppError::ZeroDivisor, ""}};
    return {true, a / b, {AppError::Parse, ""}};
}

std::string debug_result(const Result& r) {
    if (r.ok) return "Ok(" + std::to_string(r.value) + ")";
    return debug_error(r.error);
}

int main() {
    Result x = parse_number("10");
    Result y = parse_number("0");
    Result z = divide(x.value, y.value);
    if (z.ok) std::cout << z.value << "\n";
    else std::cout << "error: " << display(z.error) << "\n";

    std::cout << "parse '42' = " << debug_result(parse_number("42")) << "\n";
    std::cout << "parse 'abc' = " << debug_result(parse_number("abc")) << "\n";
    return 0;
}
