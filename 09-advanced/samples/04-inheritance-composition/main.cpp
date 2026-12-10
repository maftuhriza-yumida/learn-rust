#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

constexpr double PI = 3.14159265358979323846;

struct Base {
    unsigned long long id;
    unsigned long long created_at;
};

class Entity {
public:
    virtual ~Entity() = default;
    virtual unsigned long long id() const = 0;
};

class Auditable : public Entity {
public:
    virtual unsigned long long created_at() const = 0;
};

struct User : Auditable {
    Base base;
    std::string name;

    User(unsigned long long id, const std::string& name)
        : base{id, 1700000000ULL}, name(name) {}

    unsigned long long id() const override { return base.id; }
    unsigned long long created_at() const override { return base.created_at; }

    std::string display() const {
        return "#" + std::to_string(id()) + " " + name + " (dibuat " + std::to_string(created_at()) + ")";
    }
};

struct Shape2 {
    enum Kind { CIRCLE, SQUARE } kind;
    double value;
    double area() const {
        return kind == CIRCLE ? PI * value * value : value * value;
    }
};

int main() {
    User user(1, "Sinta");
    std::cout << user.display() << "\n";

    std::vector<Shape2> shapes{ {Shape2::CIRCLE, 1.0}, {Shape2::SQUARE, 2.0} };
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& shape : shapes) std::cout << "area = " << shape.area() << "\n";
    return 0;
}
