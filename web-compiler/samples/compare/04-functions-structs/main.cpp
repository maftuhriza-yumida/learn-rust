#include <iostream>

struct Rect {
    int width;
    int height;
    int area() {
        return width * height;
    }
};

int main() {
    Rect r{10, 5};
    std::cout << "area = " << r.area() << std::endl;
    return 0;
}
