#include <iostream>
#include <string>
#include <vector>

int main() {
    int base = 10;
    auto add_base = [base](int x) { return x + base; };
    auto double_ = [](int x) { return x * 2; };

    std::vector<int> values{1, 2, 3};
    for (int& v : values) v = double_(v);
    int total = 0;
    for (int v : values) total += add_base(v);

    std::cout << "values = [";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << values[i];
    }
    std::cout << "], total = " << total << "\n";

    std::string name = "Rust";
    auto greet = [name]() { std::cout << "salamat dari " << name << "\n"; };
    greet();
    return 0;
}
