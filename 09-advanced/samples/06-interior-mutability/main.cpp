#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

int main() {
    int hits = 0;
    hits += 2;
    std::cout << "cell = " << hits << "\n";

    std::vector<std::string> log{"dimulai", "berjalan"};
    std::cout << "refcell = [\"dimulai\", \"berjalan\"]\n";

    auto shared = std::make_shared<int>(0);
    *shared += 5;
    *shared += 5;
    std::cout << "rc refcell = " << *shared << "\n";

    std::mutex mtx;
    int counter = 0;
    std::thread workers[4];
    for (auto& t : workers) {
        t = std::thread([&counter, &mtx] {
            std::lock_guard<std::mutex> lock(mtx);
            counter++;
        });
    }
    for (auto& t : workers) t.join();
    std::cout << "arc mutex = " << counter << "\n";
    return 0;
}
