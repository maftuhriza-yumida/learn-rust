#include <iostream>
#include <string>

int main() {
    int n = 7;
    std::string label = (n % 2 == 0) ? "genap" : "ganjil";
    std::cout << n << " adalah " << label << "\n";
    return 0;
}
