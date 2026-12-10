#include <iostream>
#include <memory>

int main() {
    auto a = std::make_shared<int>(10);
    auto b = a;
    *b += 5;
    std::cout << *a << " " << *b << std::endl;
    return 0;
}
