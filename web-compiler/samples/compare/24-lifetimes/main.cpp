#include <iostream>
#include <string>

std::string part(const std::string& text) {
    return text.substr(0, text.empty() ? 0 : 1);
}

std::string longest(const std::string& x, const std::string& y) {
    return x.size() >= y.size() ? x : y;
}

int main() {
    std::string text = "hello rust";
    std::cout << "part = " << part(text) << "\n";
    std::cout << "longest = " << longest(text, "hi") << "\n";
    return 0;
}
