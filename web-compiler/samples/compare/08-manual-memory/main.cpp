#include <iostream>
#include <cstdlib>

int main() {
    int* p = (int*)std::malloc(sizeof(int) * 3);
    if (p == nullptr) {
        std::cout << "alloc failed" << std::endl;
        return 1;
    }
    p[0] = 1;
    p[1] = 2;
    p[2] = 3;
    int sum = p[0] + p[1] + p[2];
    std::cout << sum << std::endl;
    std::free(p);
    return 0;
}
