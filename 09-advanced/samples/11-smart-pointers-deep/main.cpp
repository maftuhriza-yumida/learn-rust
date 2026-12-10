#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Wrapper {
    std::unique_ptr<int> p;
    explicit Wrapper(int value) : p(std::make_unique<int>(value)) {}
    int& operator*() { return *p; }
    const int& operator*() const { return *p; }
};

int main() {
    auto boxed = std::make_unique<int>(5);
    std::cout << "box = " << (*boxed + 1) << "\n";

    auto shared = std::make_shared<std::vector<std::string>>(
        std::vector<std::string>{"rust", "wasm"});
    auto first = shared;
    auto second = shared;
    std::cout << "arc strong = " << shared.use_count() << "\n";
    std::cout << "[\"" << (*shared)[0] << "\", \"" << (*shared)[1] << "\"] / [\""
              << first->at(0) << "\", \"" << first->at(1) << "\"]\n";

    std::string owned = "kata panjang";
    std::string upper;
    for (char c : owned) upper += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    std::cout << "cow = " << upper << "\n";

    Wrapper wrapped(42);
    std::cout << "deref = " << (*wrapped + 8) << "\n";
    std::cout << "deref method = " << (*wrapped) + 1 << "\n";
    return 0;
}
