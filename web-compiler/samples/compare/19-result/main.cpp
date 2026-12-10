#include <iostream>
#include <string>
#include <variant>

using Result = std::variant<double, std::string>;

Result bagi(double a, double b) {
    if (b == 0.0) return std::string("bagi dengan nol");
    return a / b;
}

void cetak(const Result& r) {
    if (std::holds_alternative<double>(r)) {
        std::cout << "Ok(" << std::get<double>(r) << ")\n";
    } else {
        std::cout << "Err(\"" << std::get<std::string>(r) << "\")\n";
    }
}

int main() {
    cetak(bagi(10.0, 4.0));
    cetak(bagi(1.0, 0.0));
    return 0;
}
