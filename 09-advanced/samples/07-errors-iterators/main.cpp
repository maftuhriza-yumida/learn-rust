#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

struct AppError {
    enum Kind { Parse, Negative } kind;
    std::string value;
    int number = 0;
};

using Result = std::variant<int, AppError>;

std::optional<int> parse(const std::string& s) {
    try {
        std::size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) return std::nullopt;
        return v;
    } catch (...) {
        return std::nullopt;
    }
}

Result addPositive(const std::string& left, const std::string& right) {
    auto a = parse(left);
    auto b = parse(right);
    if (!a) return AppError{AppError::Parse, left, 0};
    if (!b) return AppError{AppError::Parse, right, 0};
    if (*a < 0 || *b < 0) {
        int n = *a < *b ? *a : *b;
        return AppError{AppError::Negative, "", n};
    }
    return *a + *b;
}

std::string debug(const Result& r) {
    if (std::holds_alternative<int>(r)) return "Ok(" + std::to_string(std::get<int>(r)) + ")";
    const auto& e = std::get<AppError>(r);
    if (e.kind == AppError::Negative) return "Err(Negative(" + std::to_string(e.number) + "))";
    return "Err(Parse { value: \"" + e.value + "\" })";
}

int main() {
    const char* nums[] = {"1", "2", "3", "4", "5", "6"};
    int sum = 0, total = 0, firstEven = 0;
    bool found = false;
    for (const auto& s : nums) {
        int n = std::stoi(s);
        if (n != 3) sum += n;
        total += n * 2;
        if (!found && n % 2 == 0) { firstEven = n; found = true; }
    }
    std::cout << "sum = " << sum << ", total doubled = " << total
              << ", first even = " << firstEven << "\n";

    std::cout << "add_positive(2,3) = " << debug(addPositive("2", "3")) << "\n";
    std::cout << "add_positive(-1,2) = " << debug(addPositive("-1", "2")) << "\n";
    std::cout << "add_positive(1,x) = " << debug(addPositive("1", "x")) << "\n";
    auto ok = addPositive("1", "2");
    std::cout << "matches! Ok(3): " << (std::holds_alternative<int>(ok) && std::get<int>(ok) == 3 ? "true" : "false") << "\n";
    return 0;
}
