#include <iostream>

int main() {
    int x = 10;
    int* p = &x;
    std::cout << *p << std::endl;
    *p = 20;
    std::cout << x << std::endl;
    return 0;
}
