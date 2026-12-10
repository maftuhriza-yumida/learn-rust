#include <algorithm>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main() {
    std::vector<int> nums(10);
    std::iota(nums.begin(), nums.end(), 1);

    std::vector<int> evensSq;
    for (int x : nums) {
        if (x % 2 == 0) evensSq.push_back(x * x);
    }

    int sum = std::accumulate(nums.begin(), nums.end(), 0);
    int max = *std::max_element(nums.begin(), nums.end());

    std::vector<std::string> words{"rust", "is", "fun"};
    std::string joined;
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (i) joined += " ";
        joined += words[i];
    }

    std::vector<std::size_t> lengths;
    for (const auto& w : words) lengths.push_back(w.size());

    std::vector<int> flat{1, 2, 3, 4, 5};

    auto printVec = [](const auto& v) {
        std::cout << "[";
        for (std::size_t i = 0; i < v.size(); ++i) {
            if (i) std::cout << ", ";
            std::cout << v[i];
        }
        std::cout << "]";
    };

    std::cout << "evens_sq = "; printVec(evensSq); std::cout << "\n";
    std::cout << "sum = " << sum << ", max = " << max << "\n";
    std::cout << "joined = " << joined << ", lengths = "; printVec(lengths); std::cout << "\n";
    std::cout << "flat = "; printVec(flat); std::cout << "\n";
}