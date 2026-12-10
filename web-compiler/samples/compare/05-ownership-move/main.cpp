#include <iostream>
#include <string>
#include <utility>

int main() {
    std::string a = "rust";
    std::string b = a;
    std::cout << a << " " << b << std::endl;
    std::string c = std::move(a);
    std::cout << c << std::endl;
    return 0;
}
