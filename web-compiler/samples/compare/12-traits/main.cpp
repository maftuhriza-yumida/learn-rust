#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

struct Shape {
    virtual double area() const = 0;
    virtual std::string name() const { return "shape"; }
    virtual ~Shape() = default;
};

struct Circle : Shape {
    double r;
    explicit Circle(double r) : r(r) {}
    double area() const override { return 3.14159265358979323846 * r * r; }
};

struct Square : Shape {
    double side;
    explicit Square(double side) : side(side) {}
    double area() const override { return side * side; }
    std::string name() const override { return "square"; }
};

double total_area(const std::vector<Shape*>& items) {
    double sum = 0;
    for (const Shape* x : items) sum += x->area();
    return sum;
}

int main() {
    std::vector<Shape*> circles{ new Circle(1.0), new Circle(2.0) };
    std::vector<Shape*> squares{ new Square(2.0), new Square(3.0) };
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "circle area = " << circles[0]->area() << "\n";
    std::cout << "square name = " << squares[1]->name() << "\n";
    std::cout << "total circles = " << total_area(circles) << "\n";
    std::cout << "total squares = " << total_area(squares) << "\n";
    for (Shape* x : circles) delete x;
    for (Shape* x : squares) delete x;
}