#include <iostream>
#include <string>
#include <vector>
#include <variant>
#include <tuple>
#include <utility>
#include <type_traits>

struct Message {
    using Data = std::variant<std::monostate, std::pair<int, int>, std::string,
                             std::tuple<unsigned int, unsigned int, unsigned int>>;
    Data value;

    static Message Quit() { return { std::monostate{} }; }
    static Message Move(int x, int y) { return { std::pair<int, int>{x, y} }; }
    static Message Write(std::string text) { return { std::move(text) }; }
    static Message Color(unsigned int r, unsigned int g, unsigned int b) {
        return { std::tuple<unsigned int, unsigned int, unsigned int>{r, g, b} };
    }

    std::string describe() const {
        return std::visit([](const auto& v) -> std::string {
            using T = std::decay_t<decltype(v)>;
            if constexpr (std::is_same_v<T, std::monostate>) {
                return "quit";
            } else if constexpr (std::is_same_v<T, std::pair<int, int>>) {
                return "move to (" + std::to_string(v.first) + ", " + std::to_string(v.second) + ")";
            } else if constexpr (std::is_same_v<T, std::string>) {
                return "write: " + v;
            } else {
                return "color (" + std::to_string(std::get<0>(v)) + ", " +
                       std::to_string(std::get<1>(v)) + ", " +
                       std::to_string(std::get<2>(v)) + ")";
            }
        }, value);
    }
};

int main() {
    std::vector<Message> messages{
        Message::Quit(),
        Message::Move(10, 20),
        Message::Write("hello"),
        Message::Color(255, 0, 128),
    };
    for (const auto& m : messages) std::cout << m.describe() << "\n";
}