#include <algorithm>
#include <atomic>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
    std::vector<int> results;
    std::mutex mtx;
    std::thread workers[3];
    for (int i = 0; i < 3; ++i) {
        workers[i] = std::thread([&results, &mtx, i] {
            std::lock_guard<std::mutex> lock(mtx);
            results.push_back(i * i);
        });
    }
    for (auto& t : workers) t.join();
    std::sort(results.begin(), results.end());

    std::cout << "results = [";
    for (size_t i = 0; i < results.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << results[i];
    }
    std::cout << "]\n";

    std::atomic<int> counter{0};
    std::thread increasers[5];
    for (auto& t : increasers) {
        t = std::thread([&counter] { counter++; });
    }
    for (auto& t : increasers) t.join();
    std::cout << "counter = " << counter.load() << "\n";
    return 0;
}
