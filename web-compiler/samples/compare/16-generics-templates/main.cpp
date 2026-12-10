#include <iostream>
#include <optional>
#include <string>
#include <vector>

template <typename T>
struct Stack {
    std::vector<T> items;

    void push(const T& value) { items.push_back(value); }

    std::optional<T> pop() {
        if (items.empty()) return std::nullopt;
        T v = items.back();
        items.pop_back();
        return v;
    }

    std::optional<T> peek() const {
        if (items.empty()) return std::nullopt;
        return items.back();
    }

    bool is_empty() const { return items.empty(); }
};

template <typename T>
T largest(const std::vector<T>& list) {
    T max = list[0];
    for (const auto& v : list) {
        if (v > max) max = v;
    }
    return max;
}

std::string showInt(const std::optional<int>& v) {
    return v ? "Some(" + std::to_string(*v) + ")" : "None";
}

int main() {
    Stack<int> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    std::cout << "peek = " << showInt(stack.peek()) << "\n";
    auto popped = stack.pop();
    std::cout << "pop = " << showInt(popped) << ", empty = " << std::boolalpha << stack.is_empty() << "\n";

    std::vector<int> numbers{3, 1, 4, 1, 5};
    std::cout << "largest number = " << largest(numbers) << "\n";

    std::vector<std::string> words{"banana", "kiwi", "apple"};
    std::cout << "largest word = " << largest(words) << "\n";
}