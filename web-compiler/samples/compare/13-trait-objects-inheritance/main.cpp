#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Animal {
    virtual std::string name() const = 0;
    virtual std::string speak() const = 0;
    virtual ~Animal() = default;
};

struct Dog : Animal {
    std::string name() const override { return "dog"; }
    std::string speak() const override { return "woof"; }
};

struct Cat : Animal {
    std::string name() const override { return "cat"; }
    std::string speak() const override { return "meow"; }
};

int main() {
    std::vector<std::unique_ptr<Animal>> animals;
    animals.push_back(std::make_unique<Dog>());
    animals.push_back(std::make_unique<Cat>());
    for (const auto& a : animals) {
        std::cout << a->name() << ": " << a->speak() << "\n";
    }
}