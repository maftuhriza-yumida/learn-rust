#include <iostream>
#include <string>

struct Rect {
    unsigned int width;
    unsigned int height;

    static Rect new_(unsigned int w, unsigned int h) { return Rect{w, h}; }
    static Rect square(unsigned int s) { return Rect{s, s}; }

    unsigned int area() const { return width * height; }

    std::string debug() const {
        return "Rect { width: " + std::to_string(width) + ", height: " + std::to_string(height) + " }";
    }
};

int main() {
    Rect r = Rect::new_(10, 5);
    Rect s = Rect::square(3);
    std::cout << "rect  = " << r.debug() << ", area = " << r.area() << "\n";
    std::cout << "square= " << s.debug() << ", area = " << s.area() << "\n";
}