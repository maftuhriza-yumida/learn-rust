#include <cstdlib>
#include <iostream>
#include <vector>

#define REPORT(name, value) std::cout << #name << ": " << value << "\n"
#define MAKE_VEC(...) std::vector<int>{__VA_ARGS__}
#define ASSERT_NOT_EMPTY(value) \
    do { \
        if ((value).empty()) { \
            std::cerr << "value kosong: " #value << "\n"; \
            std::abort(); \
        } \
    } while (0)

#define COUNT_AND_PRINT(...)                                             \
    do {                                                                 \
        std::vector<int> items = MAKE_VEC(__VA_ARGS__);                   \
        std::cout << "count = " << items.size() << ", values = [";        \
        for (std::size_t i = 0; i < items.size(); ++i) {                   \
            if (i > 0) std::cout << ", ";                                  \
            std::cout << items[i];                                         \
        }                                                                 \
        std::cout << "]\n";                                               \
    } while (0)

int main() {
    REPORT(jumlah, 42);

    auto values = MAKE_VEC(1, 2, 3);
    ASSERT_NOT_EMPTY(values);
    std::cout << "[1, 2, 3]\n";

    COUNT_AND_PRINT(10, 20, 30);
    COUNT_AND_PRINT();
    return 0;
}
