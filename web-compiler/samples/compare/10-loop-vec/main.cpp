#include <iostream>
#include <vector>

int main() {
    std::vector<int> nilai{1, 2, 3, 4, 5};
    int total = 0;
    for (int v : nilai) total += v;
    std::cout << "jumlah = " << total << "\n";
    for (std::size_t i = 0; i < nilai.size(); ++i) {
        std::cout << "[" << i << "] = " << nilai[i] << "\n";
    }
}